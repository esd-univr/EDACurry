"""Diodes and BJTs: the weights of their shorts and opens follow their area, with the diode weights of the Annex E
example, and a diode without an area stays in the defect universe. The two terminal opens of a diode share its open
weight, so that their collapsed open gets the Annex E value.

The area is an absolute area in m² (e.g. a level-3 diode) or a dimensionless area factor (the SPICE default), given as
'area=' or as the first value after the model. Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_area_weights.py
or directly with python."""
import math
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine
import edacurry

NETLIST = """* area-based weights of diodes and BJTs
.model DMOD D (IS=1e-14)
.model QMOD PNP (IS=1e-16 BF=100)
.SUBCKT CELL a k c b e
D1 a k DMOD area=2e-12
D2 a k DMOD area=4
D3 a k DMOD
D4 a k DMOD 9e-12
D5 a k DMOD AREA=2p M=3
D6 a k DMOD area=4
D7 a k DMOD area=1e-12
D8 a k DMOD area=3e-12
D9 a k DMOD area=1e-12
Q1 c b e QMOD area=2
Q2 c b e QMOD 4
Q3 c b e QMOD
.ENDS
XDUT a k c b e CELL
.end
"""

EXCLUSION = "Test exclusion of D8"


def build(tmp: Path):
    src = tmp / "tb_area_weights.hsp"
    src.write_text(NETLIST)
    manifest = {"dut": "CELL", "perform_optimization": {"merge": True, "collapse": True}, "include_bulk_opens": True,
                "excluded_target": {"contents": [], "components": [{"name": "D8", "exclusion_reason": EXCLUSION}],
                                    "parameters": [{"name": None, "exclusion_reason": None}]}}
    circuit = edacurry.parse_eldo(str(src))
    optimizer = Optimizer(circuit, str(src), manifest)
    optimizer.optimize_merge()
    # optimize_merge saves the merged netlist next to the tool sources: remove this test's copy
    merged = Path(__file__).resolve().parent.parent / "optimized netlists" / f"optimized_{src.name}"
    merged.unlink(missing_ok=True)
    engine = DefectEngine(circuit, str(src), manifest)
    return [r for v in engine.get_universe_details().values() for r in v if isinstance(r, dict)]


def records_of(records, element, kind):
    return [r for r in records if r["defect_instance"] == f"CELL.{element}" and str(r.get("defect_type")).endswith(kind)]


def weights(records, element, kind, scope=None):
    return sorted(float(r["weight"]) for r in records_of(records, element, kind)
                  if scope is None or r.get("open_scope") == scope)


def close(a, b):
    return len(a) == len(b) and all(math.isclose(x, y, rel_tol=1e-12) for x, y in zip(a, b))


def test_area_weights_helper():
    assert close(DefectEngine._area_weights(("area", 2e-12), "x"), (math.sqrt(2), 0.5))      # m², reference 1 µm²
    assert close(DefectEngine._area_weights(("area", 4.0), "x"), (2.0, 0.25))                # area factor
    for unusable in (None, ("area", "par1"), ("area", None), ("area", 0.0), ("area", -1e-12)):
        assert DefectEngine._area_weights(unusable, "x") == (1.0, 1.0), unusable


def test_positional_area():
    name = Optimizer._name_positional_area
    assert name("Q1", [("QMOD", None), (None, 8.0)]) == [("QMOD", None), ("area", 8.0)]
    assert name("D1", [("DMOD", None), (None, 2e-12), (None, 8e-6)]) == [("DMOD", None), ("area", 2e-12), (None, 8e-6)]
    unchanged = (("Q1", [(None, 5.0), ("QMOD", None)]),                 # a value before the model is not the area
                 ("D1", [("DMOD", None), ("area", 1e-12), (None, 8e-6)]),  # 'area=' wins
                 ("R1", [(None, 1000.0)]),                              # not a diode or a BJT
                 ("XD1", [("pdk_diode", None), (None, 2.0)]))           # a subcircuit instance
    for comp, params in unchanged:
        assert name(comp, params) == params, comp


def test_diode_weights_follow_the_area():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d))
    assert close(weights(records, "D1", "short"), [math.sqrt(2)])          # 2 µm²: collapsed open 1/2
    assert close(weights(records, "D1", "open"), [0.25, 0.25])
    assert close(weights(records, "D4", "short"), [3.0])                   # 9 µm², first value after the model
    assert close(weights(records, "D4", "open"), [1 / 18, 1 / 18])
    assert close(weights(records, "D5", "short"), [3 * math.sqrt(2)])      # 2 µm² ("2p"), M=3
    # M parallel devices: the open in one of the M devices keeps the area weight times M; the open of the whole
    # instance (one connection) is a second defect with the default weight 1 per terminal (Table E.1, Permission 3.2s)
    assert close(weights(records, "D5", "open", "one_of_m"), [0.75, 0.75])
    assert close(weights(records, "D5", "open", "instance"), [1.0, 1.0])
    assert len(records_of(records, "D5", "open")) == 4
    assert {r["merged"] for r in records_of(records, "D5", "open")} == {None}      # M=3 is written in the netlist
    # D2 and D6 have the same area: merged into D2 with M=2. Diodes with different areas are not merged.
    assert records_of(records, "D6", "short") == []
    assert [r["multiplier"] for r in records_of(records, "D2", "short")] == ["2"]
    assert close(weights(records, "D2", "short"), [4.0])                   # area factor 4, M=2
    assert close(weights(records, "D2", "open", "one_of_m"), [0.25, 0.25])
    assert close(weights(records, "D2", "open", "instance"), [1.0, 1.0])
    assert {r["merged"] for r in records_of(records, "D2", "open")} == {2}         # two diodes merged by the tool
    # Annex E example (Table E.1, D13-D14): two parallel 1 µm² diodes weigh 2 for the short and 2 for the collapsed open
    assert records_of(records, "D9", "short") == []
    assert [r["multiplier"] for r in records_of(records, "D7", "short")] == ["2"]
    assert close(weights(records, "D7", "short"), [2.0])
    assert close(weights(records, "D7", "open", "one_of_m"), [1.0, 1.0])
    # A diode without an area stays in the defect universe, weighted as an area factor 1: short 1, collapsed open 1
    assert close(weights(records, "D3", "short"), [1.0])
    assert close(weights(records, "D3", "open"), [0.5, 0.5])


def test_bjt_weights_follow_the_area():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d))
    assert close(weights(records, "Q1", "short"), [math.sqrt(2)] * 3)      # area factor 2
    assert close(weights(records, "Q1", "open"), [0.5] * 3)
    assert close(weights(records, "Q2", "short"), [2.0] * 3)               # area factor 4, first value after the model
    assert close(weights(records, "Q2", "open"), [0.25] * 3)
    assert close(weights(records, "Q3", "short"), [1.0] * 3)               # no area
    assert close(weights(records, "Q3", "open"), [1.0] * 3)


def test_area_gets_no_parametric_defect_and_exclusion_keeps_its_reason():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d))
    assert not [r for r in records if str(r.get("parameter_name", "")).lower() == "area"]
    excluded = [r for r in records if r["defect_instance"] == "CELL.D8"]
    assert len(excluded) == 1 and excluded[0]["No_2427_defect"] is True and excluded[0]["z_w_j"] == EXCLUSION


if __name__ == "__main__":
    test_area_weights_helper()
    test_positional_area()
    test_diode_weights_follow_the_area()
    test_bjt_weights_follow_the_area()
    test_area_gets_no_parametric_defect_and_exclusion_keeps_its_reason()
    print("test_area_weights: OK")
