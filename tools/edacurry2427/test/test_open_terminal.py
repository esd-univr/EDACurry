"""An open disconnects only its own terminal (Rule 3.1a), also when another terminal of the element is on the same node:
the drain open of a diode-connected MOSFET leaves the gate on its node, and the source open of a MOSFET whose bulk is
tied to the source leaves the bulk connected. Every open and short record names the terminals it is applied to
(Rule 3.1g(4)), and the new node of an open is never an existing node of the cell.

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_open_terminal.py
or directly with python."""
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine
import edacurry

NETLIST = """* opens move one terminal
.model NMOD NMOS (LEVEL=1)
.model QN NPN (IS=1e-16 BF=100)
.SUBCKT CELL vb vss out sub
M1 vb vb vss vss NMOD W=1u L=0.4u
Q1 vb vb vss sub QN
R1 out vb R=10k
R2 out_open vss R=1k
D1 vss out DMOD
.ENDS
XDUT vb 0 out sub CELL
.end
"""


def build(tmp: Path):
    src = tmp / "tb_open_terminal.hsp"
    src.write_text(NETLIST)
    manifest = {"dut": "CELL", "perform_optimization": {"merge": False, "collapse": True}, "include_bulk_opens": True,
                "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                                    "parameters": [{"name": None, "exclusion_reason": None}]}}
    circuit = edacurry.parse_eldo(str(src))
    Optimizer(circuit, str(src), manifest).optimize_merge()
    engine = DefectEngine(circuit, str(src), manifest)
    universe = engine.generate_defect_universe()
    records = [r for v in engine.get_universe_details().values() for r in v if isinstance(r, dict)]
    models = {d.get_info()["defect_record"]["id"]: d for d in universe}
    return src, records, models


def record(records, element, kind, name, terminals):
    found = [r for r in records if r["defect_instance"] == f"CELL.{element}" and str(r.get("defect_type")) == kind
             and r["name"] == name and r["terminals"] == terminals]
    assert len(found) == 1, (element, kind, name, terminals, found)
    return found[0]


def injected(src, models, rec):
    """Lines of the cell in the ngspice netlist with the defect, by element name."""
    text = edacurry.write_ngspice(models[rec["defect_id"]].inject(str(src)))[0]
    lines = {}
    for line in text.splitlines():
        tokens = line.split()
        if tokens:
            lines[tokens[0]] = tokens
    return lines


def test_records_name_their_terminals():
    with tempfile.TemporaryDirectory() as d:
        _, records, _ = build(Path(d))
    opens = lambda e: [(r["name"], r["terminals"], r["terminal_index"]) for r in records
                       if r["defect_instance"] == f"CELL.{e}" and str(r.get("defect_type")) == "open"]
    shorts = lambda e: [r["terminals"] for r in records
                        if r["defect_instance"] == f"CELL.{e}" and str(r.get("defect_type")) == "short"]
    assert opens("M1") == [("open_model", ["D"], 0), ("open_model", ["G"], 1), ("open_gate_model", ["G"], 1),
                           ("open_model", ["S"], 2), ("open_model", ["B"], 3)]
    assert shorts("M1") == [["D", "G"], ["D", "S"], ["D", "B"], ["G", "S"], ["G", "B"], ["S", "B"]]
    assert opens("Q1") == [("open_model", ["C"], 0), ("open_model", ["B"], 1), ("open_model", ["E"], 2),
                           ("open_model", ["S"], 3)]
    assert shorts("Q1") == [["C", "B"], ["C", "E"], ["C", "S"], ["B", "E"], ["B", "S"], ["E", "S"]]
    assert opens("R1") == [("open_model", ["P"], 0), ("open_model", ["N"], 1)] and shorts("R1") == [["P", "N"]]
    assert opens("D1") == [("open_model", ["A"], 0), ("open_model", ["C"], 1)] and shorts("D1") == [["A", "C"]]


def test_drain_open_of_a_diode_connected_mosfet_leaves_the_gate():
    with tempfile.TemporaryDirectory() as d:
        src, records, models = build(Path(d))
        rec = record(records, "M1", "open", "open_model", ["D"])
        lines = injected(src, models, rec)
        # drain on the new node through open_model, gate still on vb
        assert lines["M1"][1:5] == ["vb_open", "vb", "vss", "vss"], lines["M1"]
        assert lines[f"X{rec['defect_id']}"] == [f"X{rec['defect_id']}", "vb_open", "vb", "open_model"]
        assert models[rec["defect_id"]].get_info()["terminals"] == ["D"]


def test_gate_opens_move_the_gate_only():
    with tempfile.TemporaryDirectory() as d:
        src, records, models = build(Path(d))
        rec = record(records, "M1", "open", "open_model", ["G"])
        lines = injected(src, models, rec)
        assert lines["M1"][1:5] == ["vb", "vb_open", "vss", "vss"], lines["M1"]
        assert lines[f"X{rec['defect_id']}"][1:] == ["vb_open", "vb", "open_model"]
        rec = record(records, "M1", "open", "open_gate_model", ["G"])
        lines = injected(src, models, rec)
        assert lines["M1"][1:5] == ["vb", "vb_open", "vss", "vss"], lines["M1"]
        # the second gate model sits between the drain, the floating gate and the source of the transistor
        assert lines[f"X{rec['defect_id']}"][1:] == ["vb", "vb_open", "vss", "open_gate_model"]


def test_source_and_bulk_opens_are_two_defects():
    with tempfile.TemporaryDirectory() as d:
        src, records, models = build(Path(d))
        lines = injected(src, models, record(records, "M1", "open", "open_model", ["S"]))
        assert lines["M1"][1:5] == ["vb", "vb", "vss_open", "vss"], lines["M1"]
        lines = injected(src, models, record(records, "M1", "open", "open_model", ["B"]))
        assert lines["M1"][1:5] == ["vb", "vb", "vss", "vss_open"], lines["M1"]


def test_bjt_with_collector_on_the_base_node():
    with tempfile.TemporaryDirectory() as d:
        src, records, models = build(Path(d))
        lines = injected(src, models, record(records, "Q1", "open", "open_model", ["C"]))
        assert lines["Q1"][1:5] == ["vb_open", "vb", "vss", "sub"], lines["Q1"]
        lines = injected(src, models, record(records, "Q1", "open", "open_model", ["B"]))
        assert lines["Q1"][1:5] == ["vb", "vb_open", "vss", "sub"], lines["Q1"]


def test_new_node_is_not_an_existing_node():
    with tempfile.TemporaryDirectory() as d:
        src, records, models = build(Path(d))
        # R2 is on a node called out_open: the open of R1 on 'out' must not connect to it
        rec = record(records, "R1", "open", "open_model", ["P"])
        lines = injected(src, models, rec)
        assert lines["R1"][1:3] == ["out_open_", "vb"], lines["R1"]
        assert lines[f"X{rec['defect_id']}"][1:] == ["out_open_", "out", "open_model"]
        assert lines["R2"][1:3] == ["out_open", "vss"]


if __name__ == "__main__":
    test_records_name_their_terminals()
    test_drain_open_of_a_diode_connected_mosfet_leaves_the_gate()
    test_gate_opens_move_the_gate_only()
    test_source_and_bulk_opens_are_two_defects()
    test_bjt_with_collector_on_the_base_node()
    test_new_node_is_not_an_existing_node()
    print("test_open_terminal: OK")
