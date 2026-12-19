"""Defects are injected into the circuit that the defect universe describes: when the tool has merged parallel elements
(Permission 3.1x), every defect repeats the merges on the netlist before its injection, so that the defective netlist is
the netlist of the golden simulation plus the defect. A defect of a merged element then changes the merged element, not
one of the original parallel instances.

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_merged_injection.py
or directly with python."""
import math
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine, HierarchyUniquifier, Injector
from src.utility import apply_merge_plan
import edacurry

NETLIST = """* merged elements
.SUBCKT CELL in out vdd vss
R1 vdd out R='40k'
R2 vdd out R='40k'
M1 out in vss vss NMOD W='2u' L='500n' M='1'
M2 out in vss vss NMOD W='2u' L='500n' M='1'
M3 out in vss vss NMOD W='2u' L='500n' M='1'
C1 out vss C='1p'
.ENDS
XDUT in out vdd 0 CELL
.end
"""

HIERARCHICAL = """* merged elements in one copy of a cell
.SUBCKT STAGE a z vdd vss
MN1 z a vss vss NMOD W=1u L=0.4u
MN2 z a vss vss NMOD W=1u L=0.4u
.ENDS
.SUBCKT TOP in out vdd vss
XI1 in mid vdd vss STAGE
XI2 mid out vdd vss STAGE
.ENDS
XDUT in out vdd 0 TOP
.end
"""


def manifest(merge: bool, **more):
    return {"dut": "CELL", "perform_optimization": {"merge": merge, "collapse": True}, "include_bulk_opens": True,
            "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                                "parameters": [{"name": None, "exclusion_reason": None}]}, **more}


def build(netlist: Path, man: dict):
    circuit = edacurry.parse_eldo(str(netlist))
    Optimizer(circuit, str(netlist), man).optimize_merge()
    if man.get("merged_netlist"):
        # optimize_merge saves the merged netlist next to the tool sources: remove this test's copy (it is not used)
        Path(man["merged_netlist"]).unlink(missing_ok=True)
    engine = DefectEngine(circuit, str(netlist), man)
    universe = engine.generate_defect_universe()
    records = [r for v in engine.get_universe_details().values() for r in v if isinstance(r, dict)]
    return circuit, records, {d.get_info()["defect_record"]["id"]: d for d in universe}


def lines_of(text: str):
    return {l.split()[0]: l.split() for l in text.splitlines() if l.split()}


def values(tokens):
    return {t.split("=")[0]: t.split("=")[1] for t in tokens if "=" in t}


def one(records, instance, kind, name, scope=None):
    found = [r for r in records if r["defect_instance"] == instance and str(r.get("defect_type")) == kind and r["name"] == name
             and r["weight"] and (scope is None or r.get("open_scope") == scope)]
    assert found, (instance, kind, name, scope)
    return found[0]


def test_optimizer_reports_the_merges():
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "tb_merged.hsp"
        src.write_text(NETLIST)
        man = manifest(True)
        build(src, man)
    assert man["merged_elements"] == {"CELL.R1": 2, "CELL.M1": 3}
    plan = {g["element"]: g["removed"] for g in man["merge_plan"]["CELL"]}
    assert plan == {"R1": ["R2"], "M1": ["M2", "M3"]}


def test_only_identical_elements_are_merged():
    netlist = """* parallel elements that are not the same element
.SUBCKT CELL a b
R1 a b 10k
R2 a b 20k
R3 a b 10k
C1 a b 10k
M1 a b a b NMOD W=1u L=1u AD=1p
M2 a b a b NMOD W=1u L=1u AD=2p
M3 a b a b NMOD W=1u L=1u AD=1p
.ENDS
XDUT a b CELL
.end
"""
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "tb_merged.hsp"
        src.write_text(netlist)
        man = manifest(True)
        circuit, _, _ = build(src, man)
        lines = lines_of(edacurry.write_ngspice(circuit)[0])
    # Another value, another kind of element or another parameter that is not a principal one: not the same element
    assert man["merged_elements"] == {"CELL.R1": 2, "CELL.M1": 2}
    assert {g["element"]: g["removed"] for g in man["merge_plan"]["CELL"]} == {"R1": ["R3"], "M1": ["M3"]}
    assert set(lines) >= {"R1", "R2", "C1", "M1", "M2"} and not {"R3", "M3"} & set(lines)


def test_defective_netlist_is_the_golden_netlist_plus_the_defect():
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "tb_merged.hsp"
        src.write_text(NETLIST)
        circuit, records, models = build(src, manifest(True))
        golden = lines_of(edacurry.write_ngspice(circuit)[0])
        assert "R2" not in golden and values(golden["R1"])["M"] == "2" and values(golden["M1"])["M"] == "3"
        assert len(models) > 20
        for defect_id, model in models.items():
            # through the Injector, as the campaign does
            defective = lines_of(Injector(str(src), Path(d)).inject_defect(model)[0])
            element = model.get_info()["defect_record"]["instance_name"].split(".", 1)[1]
            assert not {"R2", "M2", "M3"} & set(defective), defect_id
            for name, tokens in golden.items():
                # every element line of the golden netlist is there unchanged, except the line of the defective element
                assert name[0] in ".*" or name == element or defective.get(name) == tokens, (defect_id, name, defective.get(name))


def test_defects_of_a_merged_element_change_the_merged_element():
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "tb_merged.hsp"
        src.write_text(NETLIST)
        _, records, models = build(src, manifest(True))
        inject = lambda rec: lines_of(edacurry.write_ngspice(models[rec["defect_id"]].inject(str(src)))[0])
        # Parametric: the resistance of the merged resistor (two in parallel), the W of the three merged transistors
        r1 = inject(one(records, "CELL.R1", "parametric", "MAX"))["R1"]
        assert math.isclose(float(r1[3]), 60000) and r1[4] == "M=2", r1
        m1 = inject(one(records, "CELL.M1", "parametric", "MIN"))["M1"]
        assert math.isclose(float(values(m1)["W"]), 0.9e-6) and values(m1)["L"] == "500n" and values(m1)["M"] == "3", m1
        # Open in one of the three merged transistors: two stay, the copy is written like the instance
        rec = one(records, "CELL.M1", "open", "open_model", "one_of_m")
        lines = inject(rec)
        assert values(lines["M1"]) == {"W": "2u", "L": "500n", "M": "2"}, lines["M1"]
        assert values(lines["M1_1ofM"]) == {"W": "2u", "L": "500n", "M": "1"}, lines["M1_1ofM"]
        assert lines["M1_1ofM"][1:6] == ["out_open", "in", "vss", "vss", "NMOD"]
        # Open of the merged transistor
        lines = inject(one(records, "CELL.M1", "open", "open_model", "instance"))
        assert lines["M1"][1:5] == ["out_open", "in", "vss", "vss"] and values(lines["M1"])["M"] == "3"


def test_without_merging_the_netlist_is_injected_as_it_is():
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "tb_merged.hsp"
        src.write_text(NETLIST)
        man = manifest(False)
        _, records, models = build(src, man)
        assert "merge_plan" not in man and "merged_elements" not in man
        lines = lines_of(edacurry.write_ngspice(models[one(records, "CELL.R1", "parametric", "MAX")["defect_id"]].inject(str(src)))[0])
        assert math.isclose(float(lines["R1"][3]), 60000) and lines["R2"][3] == "40k" and len(lines["R1"]) == 4
        assert all(r["merged"] is None for r in records)


def test_hierarchical_dut():
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "tb.hsp"
        src.write_text(HIERARCHICAL)
        uniq = Path(d) / "uniquified_tb.hsp"
        names, paths = HierarchyUniquifier(src, "XDUT").uniquify(uniq)
        man = manifest(True, dut="TOP", dut_instance="XDUT", dut_subckts=names, dut_instance_paths=paths)
        circuit, records, models = build(uniq, man)
        assert man["merged_elements"] == {"STAGE__XDUT_XI1.MN1": 2, "STAGE__XDUT_XI2.MN1": 2}
        golden = edacurry.write_ngspice(circuit)[0]
        rec = one(records, "STAGE__XDUT_XI2.MN1", "parametric", "MAX")
        defective = edacurry.write_ngspice(models[rec["defect_id"]].inject(str(uniq)))[0]
        # one line differs from the golden netlist: MN1 of the copy of XI2; the copy of XI1 keeps its merged MN1
        changed = [(a, b) for a, b in zip(golden.splitlines(), defective.splitlines()) if a != b]
        assert len(golden.splitlines()) == len(defective.splitlines()) and len(changed) == 1, changed
        assert changed[0][0].split()[0] == "MN1" and math.isclose(float(values(changed[0][1].split())["W"]), 1.55e-6)
        assert "MN2" not in defective


def test_a_plan_that_does_not_match_the_netlist_is_an_error():
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "tb_merged.hsp"
        src.write_text(NETLIST)
        circuit = edacurry.parse_eldo(str(src))
        try:
            apply_merge_plan(circuit, {"CELL": [{"element": "R1", "removed": ["R9"]}]})
        except ValueError as e:
            assert "R1" in str(e)
        else:
            raise AssertionError("a missing element was accepted")


if __name__ == "__main__":
    test_optimizer_reports_the_merges()
    test_only_identical_elements_are_merged()
    test_defective_netlist_is_the_golden_netlist_plus_the_defect()
    test_defects_of_a_merged_element_change_the_merged_element()
    test_without_merging_the_netlist_is_injected_as_it_is()
    test_hierarchical_dut()
    test_a_plan_that_does_not_match_the_netlist_is_an_error()
    print("test_merged_injection: OK")
