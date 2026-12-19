"""BJTs with a substrate node get the substrate shorts and the substrate open (issue #12), and the model of a BJT takes
part in the merge signature.

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_bjt_substrate.py
or directly with python."""
import math
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine
import edacurry

NETLIST = """* BJT substrate and model in the merge signature
.model QP PNP (IS=1e-16 BF=50)
.model QN NPN (IS=1e-16 BF=100)
.model QP2 PNP (IS=2e-16 BF=50)
.SUBCKT CELL c b e s
Q1 c b e s QP
Q2 c b e QN
Q3 c c e s QP M=8
Q4 c b e s QP 8
Q5 b c e s QP
Q6 b c e s QP2
Q7 b c e s QP
.ENDS
XDUT c b e s CELL
.end
"""


def build(tmp: Path, include_bulk_opens: bool = True):
    src = tmp / "tb_bjt_substrate.hsp"
    src.write_text(NETLIST)
    manifest = {"dut": "CELL", "perform_optimization": {"merge": True, "collapse": True},
                "include_bulk_opens": include_bulk_opens,
                "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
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


def by_nodes(records, element, kind):
    return {(r["n1"], r["n2"]): float(r["weight"]) for r in records_of(records, element, kind)}


def close(a, b):
    return a.keys() == b.keys() and all(math.isclose(a[k], b[k], rel_tol=1e-12) for k in a)


def test_substrate_shorts_and_open():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d))
    # Four terminals: six shorts and four opens; the substrate open weighs 0.2 and is not multiplied by M
    assert close(by_nodes(records, "Q1", "short"), {("c", "b"): 1, ("c", "e"): 1, ("c", "s"): 1, ("b", "e"): 1,
                                                     ("b", "s"): 1, ("e", "s"): 1})
    assert close(by_nodes(records, "Q1", "open"), {("c", "c"): 1, ("b", "b"): 1, ("e", "e"): 1, ("s", "s"): 0.2})
    # Three terminals: no substrate defect
    assert close(by_nodes(records, "Q2", "short"), {("c", "b"): 1, ("c", "e"): 1, ("b", "e"): 1})
    assert len(records_of(records, "Q2", "open")) == 3


def test_substrate_with_multiplier_and_area():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d))
    # Diode-connected (C = B), M=8: the C-B short has weight 0, the others weigh 8, the substrate open 0.2
    shorts = sorted(float(r["weight"]) for r in records_of(records, "Q3", "short"))
    assert shorts == [0, 8, 8, 8, 8, 8]
    # With M=8 each of collector, base and emitter has the open in one of the 8 devices (weight 8) and the open of the
    # whole instance (weight 1, Table E.1 and Permission 3.2s); the substrate keeps its one open
    assert sorted(float(r["weight"]) for r in records_of(records, "Q3", "open")) == [0.2, 1, 1, 1, 8, 8, 8]
    assert sorted(r["open_scope"] for r in records_of(records, "Q3", "open")) == ["instance"] * 4 + ["one_of_m"] * 3
    # Positional area factor 8: sqrt(8) and 1/8 on collector, base and emitter; substrate short 1, substrate open 0.2
    assert close(by_nodes(records, "Q4", "short"), {("c", "b"): math.sqrt(8), ("c", "e"): math.sqrt(8),
                                                     ("c", "s"): 1, ("b", "e"): math.sqrt(8), ("b", "s"): 1,
                                                     ("e", "s"): 1})
    assert close(by_nodes(records, "Q4", "open"), {("c", "c"): 1 / 8, ("b", "b"): 1 / 8, ("e", "e"): 1 / 8,
                                                    ("s", "s"): 0.2})


def test_substrate_open_excluded_by_the_manifest():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d), include_bulk_opens=False)
    substrate_open = [r for r in records_of(records, "Q1", "open") if r["n1"] == "s"]
    assert len(substrate_open) == 1 and float(substrate_open[0]["weight"]) == 0
    assert "substrate" in substrate_open[0]["z_w_j"]


def test_model_in_merge_signature():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d))
    # Q5 and Q7 are equal and merge into Q5 with M=2; Q6 has the same nodes but another model and stays apart
    assert records_of(records, "Q7", "short") == []
    assert {r["multiplier"] for r in records_of(records, "Q5", "short")} == {"2"}
    assert {r["multiplier"] for r in records_of(records, "Q6", "short")} == {"1"}


if __name__ == "__main__":
    test_substrate_shorts_and_open()
    test_substrate_with_multiplier_and_area()
    test_substrate_open_excluded_by_the_manifest()
    test_model_in_merge_signature()
    print("test_bjt_substrate: OK")
