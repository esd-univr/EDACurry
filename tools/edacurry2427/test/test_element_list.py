"""Element list of the Defect Universe Details (Rule 3.1f): every circuit element of the DUT subcircuits is listed
with its hierarchical instance name, type, model, node on each terminal and multiplier, and with No_2427_defect and the
reason when it has no defects. An element that the tool cannot handle (an unsupported type, a MOSFET without W or L, an
instance of a subcircuit outside the DUT) does not vanish: it is listed and counted. A defect without a positive weight
and without a justification (Rule 3.1m) stops the generation.

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_element_list.py
or directly with python."""
import json
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine, HierarchyUniquifier
import edacurry

NETLIST = """* element list
.SUBCKT WRAP a b
R1 a b R=1k
.ENDS
.SUBCKT CELL in out vdd vss ctl
M1 out in vss vss NMOD W=1u L=0.4u
M2 out in vss vss NMOD NF=2
R1 vdd out R=10k M=2
RX vdd out R=5k
D1 vss out DMOD
V1 vdd n1 DC 0
E1 n2 vss out vss 2
S1 out vss ctl vss SMOD
XW out vss WRAP
.ENDS
XDUT in out vdd 0 ctl CELL
.end
"""

HIERARCHICAL = """* hierarchical DUT
.SUBCKT INV A Z vdd vss
MN Z A vss vss NANA W=0.5u L=0.4u
.ENDS
.SUBCKT TOP in out vdd vss
XI1 in mid vdd vss INV
R1 mid out R=1k
.ENDS
XDUT in out vdd 0 TOP
.end
"""

EXCLUSION = "Test exclusion of RX"


def manifest(**more):
    return {"dut": "CELL", "perform_optimization": {"merge": True, "collapse": True}, "include_bulk_opens": True,
            "excluded_target": {"contents": [], "components": [{"name": "RX", "exclusion_reason": EXCLUSION}],
                                "parameters": [{"name": None, "exclusion_reason": None}]}, **more}


def build(tmp: Path, text: str = NETLIST):
    src = tmp / "tb_elements.hsp"
    src.write_text(text)
    man = manifest()
    circuit = edacurry.parse_eldo(str(src))
    Optimizer(circuit, str(src), man).optimize_merge()
    engine = DefectEngine(circuit, str(src), man)
    engine.generate_defect_universe()
    return engine


def test_every_element_is_listed():
    with tempfile.TemporaryDirectory() as d:
        engine = build(Path(d))
    details = engine.get_element_details()
    json.dumps(details)                                              # written next to the Defect Universe Details
    rows = {r["instance_name"]: r for r in details["CELL"]}
    assert list(rows) == [f"CELL.{n}" for n in ("M1", "M2", "R1", "RX", "D1", "V1", "E1", "S1", "XW")]
    m1 = rows["CELL.M1"]
    assert (m1["element_type"], m1["model"], m1["multiplier"]) == ("mosfet", "NMOD", 1)
    assert m1["terminals"] == {"D": "out", "G": "in", "S": "vss", "B": "vss"}
    assert m1["No_2427_defect"] is False and m1["exclusion_reason"] is None and m1["supported"] is True
    universe = [r for v in engine.get_universe_details().values() for r in v]
    assert m1["defects"] == len([r for r in universe if r["defect_instance"] == "CELL.M1"]) > 10
    assert rows["CELL.R1"]["terminals"] == {"P": "vdd", "N": "out"} and rows["CELL.R1"]["multiplier"] == 2
    assert rows["CELL.D1"]["terminals"] == {"A": "vss", "C": "out"} and rows["CELL.D1"]["model"] == "DMOD"


def test_elements_without_defects_say_why():
    with tempfile.TemporaryDirectory() as d:
        engine = build(Path(d))
    rows = {r["instance_name"]: r for r in engine.get_element_details()["CELL"]}
    universe = [r for v in engine.get_universe_details().values() for r in v]
    # Excluded by the manifest or by nature: No_2427_defect with the reason, and the tool does handle them
    assert rows["CELL.RX"]["No_2427_defect"] is True and rows["CELL.RX"]["exclusion_reason"] == EXCLUSION
    assert rows["CELL.V1"]["No_2427_defect"] is True and "independent source" in rows["CELL.V1"]["exclusion_reason"]
    assert rows["CELL.E1"]["No_2427_defect"] is True and "controlled source" in rows["CELL.E1"]["exclusion_reason"]
    assert all(rows[f"CELL.{n}"]["supported"] and rows[f"CELL.{n}"]["defects"] == 0 for n in ("RX", "V1", "E1"))
    # Not handled by the tool: listed, with No_2427_defect and a reason that says so, in both files
    assert "MOSFET without" in rows["CELL.M2"]["exclusion_reason"]
    assert "does not support elements of type voltage_switch" in rows["CELL.S1"]["exclusion_reason"]
    assert rows["CELL.XW"]["element_type"] == "subcircuit_instance" and rows["CELL.XW"]["terminals"] == {"a": "out", "b": "vss"}
    assert "not one of the DUT subcircuits" in rows["CELL.XW"]["exclusion_reason"]
    for name in ("M2", "S1", "XW"):
        row = rows[f"CELL.{name}"]
        assert row["No_2427_defect"] is True and row["supported"] is False and row["defects"] == 0
        record = [r for r in universe if r["defect_instance"] == f"CELL.{name}"]
        assert len(record) == 1 and record[0]["No_2427_defect"] is True and record[0]["z_w_j"] == row["exclusion_reason"]
    # The count for the Defect Coverage Summary
    assert engine.get_unsupported_elements() == ["CELL.M2", "CELL.S1", "CELL.XW"]


def test_hierarchical_dut():
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "tb.hsp"
        src.write_text(HIERARCHICAL)
        uniq = Path(d) / "uniquified_tb.hsp"
        names, paths = HierarchyUniquifier(src, "XDUT").uniquify(uniq)
        man = manifest(dut="TOP", dut_instance="XDUT", dut_subckts=names, dut_instance_paths=paths)
        circuit = edacurry.parse_eldo(str(uniq))
        Optimizer(circuit, str(uniq), man).optimize_merge()
        engine = DefectEngine(circuit, str(uniq), man)
    details = engine.get_element_details()
    top = {r["instance_name"]: r for r in details["TOP"]}
    # The instance of a cell below the DUT is listed where it is; its elements are listed under its own copy
    xi1 = top["TOP.XI1"]
    assert xi1["element_type"] == "subcircuit_instance" and xi1["expanded_in"] == "INV__XDUT_XI1"
    assert xi1["terminals"] == {"A": "in", "Z": "mid", "vdd": "vdd", "vss": "vss"}
    assert xi1["No_2427_defect"] is False and xi1["supported"] is True and xi1["instance_path"] == "XDUT.XI1"
    assert top["TOP.R1"]["instance_path"] == "XDUT.R1"
    mn = details["INV__XDUT_XI1"][0]
    assert mn["instance_name"] == "INV__XDUT_XI1.MN" and mn["instance_path"] == "XDUT.XI1.MN" and mn["defects"] > 10
    assert engine.get_unsupported_elements() == []


def test_zero_weight_without_justification_stops_the_generation():
    record = {"No_2427_defect": False, "defect_type": "short", "defect_id": "D7", "defect_instance": "CELL.R1",
              "name": "short_model", "weight": 0, "z_w_j": None}
    for weight, justification, accepted in ((0, None, False), (0, "", False), (float("nan"), None, False), (-1, None, False),
                                            (0, "Terminals on one node", True), (0.5, None, True)):
        try:
            DefectEngine._check_zero_weights({"CELL": [dict(record, weight=weight, z_w_j=justification)]})
        except ValueError as e:
            assert not accepted and "D7" in str(e) and "3.1m" in str(e), (weight, justification)
        else:
            assert accepted, (weight, justification)
    # In a real universe: a MOSFET with a zero width gives its gate shorts a weight of 0 without a reason
    with tempfile.TemporaryDirectory() as d:
        try:
            build(Path(d), NETLIST.replace("D1 vss out DMOD", "M3 out in vdd vss NMOD W=0 L=0.4u"))
        except Exception as e:
            assert "no justification" in str(e) and "CELL.M3" in str(e), e
        else:
            raise AssertionError("a zero weight without justification was accepted")


if __name__ == "__main__":
    test_every_element_is_listed()
    test_elements_without_defects_say_why()
    test_hierarchical_dut()
    test_zero_weight_without_justification_stops_the_generation()
    print("test_element_list: OK")
