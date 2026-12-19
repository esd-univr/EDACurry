"""Instances with M >= 2 parallel devices (Rule 3.1a, Recommendation 3.1u, Permission 3.2s): each terminal has the
open in one of the M devices, weighted M times the open of one device and injected in a copy of the instance with one
device, and the open of the whole instance, weighted as one connection, as in Table E.1 (rows D1-D2 and D21-D45).
Bulk and substrate keep one open per instance. 'merged' is the number of elements that the tool merged, not M.

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_parallel_devices.py
or directly with python."""
import math
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine, Injector
import edacurry

NETLIST = """* parallel devices
.model NMOD NMOS (LEVEL=1)
.model QN NPN (IS=1e-16 BF=100)
.SUBCKT CELL in out vdd vss vb sub
M1 vb vb vss vss NMOD W=70u L=0.35u
M2 out vdd n1 vss NMOD W=35u L=0.35u M=2
M3 n1 in vss vss NMOD W=35u L=0.35u M=10
M4 out in vss vss NMOD W=1u L=1u M=2.5
Rref1 vdd vb R=40k
Rref2 vdd vb R=40k
Rout vdd out R=2k
Q1 vb in vss sub QN M=4
.ENDS
XDUT in out vdd 0 vb sub CELL
.end
"""


def build(tmp: Path):
    src = tmp / "tb_parallel_devices.hsp"
    src.write_text(NETLIST)
    manifest = {"dut": "CELL", "perform_optimization": {"merge": True, "collapse": True}, "include_bulk_opens": True,
                "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                                    "parameters": [{"name": None, "exclusion_reason": None}]}}
    circuit = edacurry.parse_eldo(str(src))
    Optimizer(circuit, str(src), manifest).optimize_merge()
    engine = DefectEngine(circuit, str(src), manifest)
    universe = engine.generate_defect_universe()
    records = [r for v in engine.get_universe_details().values() for r in v if isinstance(r, dict)]
    return src, manifest, engine, records, {d.get_info()["defect_record"]["id"]: d for d in universe}


def opens(records, element):
    """{(terminal, model, scope): record} of the opens of an element that are not collapsed into another one."""
    return {(r["terminals"][0], r["name"], r["open_scope"]): r for r in records
            if r["defect_instance"] == f"CELL.{element}" and str(r.get("defect_type")) == "open" and "collapsed_into" not in r}


def weights(found):
    return {key: round(float(r["weight"]), 9) for key, r in found.items()}


def injected(tmp, src, models, rec):
    """Lines of the ngspice netlist with the defect, by element name; the netlist is written by the Injector."""
    text = Injector(str(src), tmp).inject_defect(models[rec["defect_id"]])[0]
    return {line.split()[0]: line.split() for line in text.splitlines() if line.split()}


def cleanup(manifest):
    # optimize_merge saves the merged netlist next to the tool sources: remove this test's copy
    Path(manifest["merged_netlist"]).unlink(missing_ok=True)


def test_mosfet_with_two_and_ten_devices():
    with tempfile.TemporaryDirectory() as d:
        _, manifest, _, records, _ = build(Path(d))
        cleanup(manifest)
    # Table E.1, rows D21-D24, D27, D29, D30, D34 (M=2). The table has one gate open in one of the M devices; the tool
    # has one for each gate model (Rule 3.2h), each with the weight of the table's row.
    assert weights(opens(records, "M2")) == {
        ("D", "open_model", "one_of_m"): 2, ("D", "open_model", "instance"): 1,
        ("G", "open_model", "one_of_m"): 1, ("G", "open_gate_model", "one_of_m"): 1,
        ("G", "open_model", "instance"): 0.5, ("G", "open_gate_model", "instance"): 0.5,
        ("S", "open_model", "one_of_m"): 2, ("S", "open_model", "instance"): 1,
        ("B", "open_model", "instance"): 0.2}
    # Rows D35-D38, D40, D42, D43, D45 (M=10)
    assert weights(opens(records, "M3")) == {
        ("D", "open_model", "one_of_m"): 10, ("D", "open_model", "instance"): 1,
        ("G", "open_model", "one_of_m"): 5, ("G", "open_gate_model", "one_of_m"): 5,
        ("G", "open_model", "instance"): 0.5, ("G", "open_gate_model", "instance"): 0.5,
        ("S", "open_model", "one_of_m"): 10, ("S", "open_model", "instance"): 1,
        ("B", "open_model", "instance"): 0.2}
    # The open in one of M devices stands for M opens (Recommendation 3.1u); M is written in the netlist: no 'merged'
    for key, r in opens(records, "M3").items():
        assert r["collapsed"] == (10 if key[2] == "one_of_m" else None) and r["multiplier"] == "10" and r["merged"] is None
    # One device: one open per terminal, as before (rows D15, D16, D18-D20)
    assert weights(opens(records, "M1")) == {
        ("D", "open_model", "terminal"): 1, ("G", "open_model", "terminal"): 0.5,
        ("G", "open_gate_model", "terminal"): 0.5, ("S", "open_model", "terminal"): 1, ("B", "open_model", "terminal"): 0.2}


def test_merged_resistor_and_two_terminal_collapse():
    with tempfile.TemporaryDirectory() as d:
        _, manifest, _, records, _ = build(Path(d))
        cleanup(manifest)
    assert not [r for r in records if r["defect_instance"] == "CELL.Rref2"]          # merged into Rref1
    found = opens(records, "Rref1")
    # Rows D1 and D2 of Table E.1: 40 kohm / 800 ohm x 2 parallel resistors = 100 for the open in one of them, 2 for
    # the open of the merged resistor (1 per terminal). The first stands for 2 devices x 2 terminals.
    assert weights(found) == {("P", "open_model", "one_of_m"): 100, ("P", "open_model", "instance"): 2}
    assert found[("P", "open_model", "one_of_m")]["collapsed"] == 4 and found[("P", "open_model", "instance")]["collapsed"] == 2
    # Rule 3.1l: the tool merged two elements
    rref1 = [r for r in records if r["defect_instance"] == "CELL.Rref1"]
    assert rref1 and all(r["merged"] == 2 and r["multiplier"] == "2" for r in rref1)
    short = [r for r in rref1 if str(r["defect_type"]) == "short"]
    assert len(short) == 1 and math.isclose(short[0]["weight"], 0.04)                  # row D3
    # A single resistor: one collapsed open, 2 kohm / 800 ohm (row D8), and no 'merged'
    assert weights(opens(records, "Rout")) == {("P", "open_model", "terminal"): 2.5}
    assert all(r["merged"] is None for r in records if r["defect_instance"] == "CELL.Rout")


def test_bjt_keeps_one_substrate_open():
    with tempfile.TemporaryDirectory() as d:
        _, manifest, _, records, _ = build(Path(d))
        cleanup(manifest)
    expected = {("S", "open_model", "instance"): 0.2}
    for terminal in ("C", "B", "E"):
        expected[(terminal, "open_model", "one_of_m")] = 4
        expected[(terminal, "open_model", "instance")] = 1
    assert weights(opens(records, "Q1")) == expected


def test_multiplier_that_is_not_a_number_of_devices():
    with tempfile.TemporaryDirectory() as d:
        _, manifest, engine, records, _ = build(Path(d))
        cleanup(manifest)
    # M=2.5 cannot be split into devices: previous behaviour (whole-instance opens weighted with the integer part), and a note
    assert weights(opens(records, "M4")) == {
        ("D", "open_model", "terminal"): 2, ("G", "open_model", "terminal"): 1, ("G", "open_gate_model", "terminal"): 1,
        ("S", "open_model", "terminal"): 2, ("B", "open_model", "terminal"): 0.2}
    m4 = [r for r in records if r["defect_instance"] == "CELL.M4" and str(r["defect_type"]) != "parametric"]
    assert m4 and all("2.5" in r["note"] for r in m4)
    assert not [r for r in records if r["defect_instance"] != "CELL.M4" and "note" in r]
    assert engine.get_unresolved_multipliers() == ["CELL.M4"]


def test_injection_of_the_open_in_one_device():
    with tempfile.TemporaryDirectory() as d:
        src, manifest, _, records, models = build(Path(d))
        try:
            # Drain of one of the two devices of M2: the instance keeps one device, the copy takes the open
            rec = opens(records, "M2")[("D", "open_model", "one_of_m")]
            lines = injected(Path(d), src, models, rec)
            assert lines["M2"][1:6] == ["out", "vdd", "n1", "vss", "NMOD"] and lines["M2"][-1] == "M=1", lines["M2"]
            assert lines["M2_1ofM"][1:6] == ["out_open", "vdd", "n1", "vss", "NMOD"], lines["M2_1ofM"]
            assert lines["M2_1ofM"][6:] == lines["M2"][6:] and lines["M2_1ofM"][-1] == "M=1"      # same parameters
            assert lines[f"X{rec['defect_id']}"][1:] == ["out_open", "out", "open_model"]
            assert models[rec["defect_id"]].get_info()["open_scope"] == "one_of_m"
            # Gate of one of the ten devices of M3, second gate model: nine devices keep their gate
            rec = opens(records, "M3")[("G", "open_gate_model", "one_of_m")]
            lines = injected(Path(d), src, models, rec)
            assert lines["M3"][1:5] == ["n1", "in", "vss", "vss"] and lines["M3"][-1] == "M=9", lines["M3"]
            assert lines["M3_1ofM"][1:5] == ["n1", "in_open", "vss", "vss"] and lines["M3_1ofM"][-1] == "M=1"
            assert lines[f"X{rec['defect_id']}"][1:] == ["n1", "in_open", "vss", "open_gate_model"]
            # The open of the whole instance moves the terminal of the instance and leaves M
            rec = opens(records, "M2")[("D", "open_model", "instance")]
            lines = injected(Path(d), src, models, rec)
            assert lines["M2"][1:5] == ["out_open", "vdd", "n1", "vss"] and lines["M2"][-1] == "M=2" and "M2_1ofM" not in lines
            # A resistor merged by the tool: the defect is injected into the merged netlist (one Rref1 with M=2)
            rec = opens(records, "Rref1")[("P", "open_model", "one_of_m")]
            lines = injected(Path(d), src, models, rec)
            assert "Rref2" not in lines and lines["Rref1"][1:] == ["vdd", "vb", "40000", "M=1"], lines["Rref1"]
            assert lines["Rref1_1ofM"][1:] == ["vdd_open", "vb", "40000", "M=1"], lines["Rref1_1ofM"]
            assert lines[f"X{rec['defect_id']}"][1:] == ["vdd_open", "vdd", "open_model"]
        finally:
            cleanup(manifest)


if __name__ == "__main__":
    test_mosfet_with_two_and_ten_devices()
    test_merged_resistor_and_two_terminal_collapse()
    test_bjt_keeps_one_substrate_open()
    test_multiplier_that_is_not_a_number_of_devices()
    test_injection_of_the_open_in_one_device()
    print("test_parallel_devices: OK")
