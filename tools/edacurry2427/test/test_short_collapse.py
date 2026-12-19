"""One short per pair of nodes of an element (Rule 3.1b, Recommendation 3.2p): two pairs of terminals of an element on
the same pair of nodes, e.g. D-S and G-S of a diode-connected MOSFET, are one short, whose weight is the sum of the
weights (Rule 3.5a) and which lists what it stands for. Shorts with weight 0 (terminals on one node, or excluded on
purpose: Rule 3.1m) keep their own record and justification and are not summed. In a hierarchical DUT the nodes are
those of the design: two ports that the parent ties together are one node.

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_short_collapse.py
or directly with python."""
import math
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine, HierarchyUniquifier
import edacurry

NETLIST = """* shorts on the same pair of nodes
.model NMOD NMOS (LEVEL=1)
.model QN NPN (IS=1e-16 BF=100)
.SUBCKT CELL vb vss out sub
M1 vb vb vss vss NMOD W=70u L=0.35u
M2 out vb vss vss NMOD W=1u L=3u
M3 vb vb vss vss NMOD W=1u L=3u
Q1 vb vb vss sub QN
.ENDS
XDUT vb 0 out sub CELL
.end
"""

HIERARCHICAL = """* hierarchical DUT
.SUBCKT INV A Z vdd vss bn bp
MN Z A vss bn NANA W=0.5u L=0.4u
.ENDS
.SUBCKT TOP in out vdd vss vbn
XI1 in mid vdd vss vss vdd INV
XI2 mid out vdd vss vbn vdd INV
.ENDS
XDUT in out vdd 0 vbn TOP
.end
"""


def manifest(collapse: bool, **more):
    return {"dut": "CELL", "perform_optimization": {"merge": False, "collapse": collapse}, "include_bulk_opens": True,
            "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                                "parameters": [{"name": None, "exclusion_reason": None}]}, **more}


def build(tmp: Path, collapse: bool = True):
    src = tmp / "tb_short_collapse.hsp"
    src.write_text(NETLIST)
    man = manifest(collapse)
    circuit = edacurry.parse_eldo(str(src))
    Optimizer(circuit, str(src), man).optimize_merge()
    engine = DefectEngine(circuit, str(src), man)
    universe = engine.generate_defect_universe()
    records = [r for v in engine.get_universe_details().values() for r in v if isinstance(r, dict)]
    return records, {d.get_info()["defect_record"]["id"]: d for d in universe}


def shorts(records, instance):
    return {"".join(r["terminals"]): r for r in records
            if r["defect_instance"] == instance and str(r.get("defect_type")) == "short"}


def test_diode_connected_mosfet():
    with tempfile.TemporaryDirectory() as d:
        records, models = build(Path(d))
    s = shorts(records, "CELL.M1")
    # D = G and S = B: the four shorts between vb and vss are one defect; 70 µm / 0.35 µm x 0.35 = 70 for D-S,
    # 70 (width in µm) for G-S, 1 for each short to bulk. (Row D17 of Table E.1 sums D-S and D-B only: 71.)
    assert math.isclose(s["DS"]["weight"], 142) and s["DS"]["collapsed"] == 4
    assert [(c["terminals"], round(c["weight"], 9)) for c in s["DS"]["collapsed_from"]] == [
        (["D", "S"], 70), (["D", "B"], 1), (["G", "S"], 70), (["G", "B"], 1)]
    assert [c["defect_id"] for c in s["DS"]["collapsed_from"]] == [s[k]["defect_id"] for k in ("DS", "DB", "GS", "GB")]
    for k in ("DB", "GS", "GB"):
        assert s[k]["weight"] == 0 and s[k]["collapsed_into"] == s["DS"]["defect_id"]
        assert s[k]["z_w_j"].startswith(f"Defect has been collapsed into {s['DS']['defect_id']}")
    # Terminals on one node: not a short site, their own record and justification
    for k in ("DG", "SB"):
        assert s[k]["weight"] == 0 and "same node" in s[k]["z_w_j"] and "collapsed_into" not in s[k]
    # Only the defect that stands for the group is simulated, and it says what it stands for
    assert s["DS"]["defect_id"] in models and not any(s[k]["defect_id"] in models for k in ("DB", "GS", "GB", "DG", "SB"))
    assert len(models[s["DS"]["defect_id"]].get_info()["collapsed_from"]) == 4
    assert models[s["DS"]["defect_id"]].get_info()["terminals"] == ["D", "S"]


def test_excluded_short_is_not_summed():
    with tempfile.TemporaryDirectory() as d:
        records, _ = build(Path(d))
    s = shorts(records, "CELL.M3")
    # Gate longer than 2 µm: the D-S short is excluded on purpose (Rule 3.1m) and keeps its justification
    assert s["DS"]["weight"] == 0 and "longer than 2" in s["DS"]["z_w_j"] and "collapsed_into" not in s["DS"]
    # D-B, G-S and G-B are between vb and vss: 1 + 1 (width in µm) + 1
    assert math.isclose(s["DB"]["weight"], 3) and s["DB"]["collapsed"] == 3
    assert s["GS"]["weight"] == 0 and s["GB"]["weight"] == 0
    s = shorts(records, "CELL.M2")
    assert math.isclose(s["DG"]["weight"], 1) and s["DG"]["collapsed"] is None and "collapsed_from" not in s["DG"]
    assert math.isclose(s["DB"]["weight"], 1) and s["DB"]["collapsed"] is None
    assert math.isclose(s["GS"]["weight"], 2) and s["GS"]["collapsed"] == 2 and s["GB"]["weight"] == 0


def test_bjt():
    with tempfile.TemporaryDirectory() as d:
        records, _ = build(Path(d))
    s = shorts(records, "CELL.Q1")
    assert s["CB"]["weight"] == 0 and "collapsed_into" not in s["CB"]
    assert math.isclose(s["CE"]["weight"], 2) and s["BE"]["collapsed_into"] == s["CE"]["defect_id"]
    assert math.isclose(s["CS"]["weight"], 2) and s["BS"]["collapsed_into"] == s["CS"]["defect_id"]
    assert math.isclose(s["ES"]["weight"], 1) and s["ES"]["collapsed"] is None


def test_weight_is_conserved_and_the_switch_is_respected():
    with tempfile.TemporaryDirectory() as d:
        collapsed, _ = build(Path(d), collapse=True)
        separate, models = build(Path(d), collapse=False)
    total = lambda records: sum(float(r["weight"]) for r in records if str(r.get("defect_type")) == "short")
    assert math.isclose(total(collapsed), total(separate))                                         # Rule 3.5a
    assert not any("collapsed_from" in r or "collapsed_into" in r for r in separate)
    s = shorts(separate, "CELL.M1")
    assert [round(s[k]["weight"], 9) for k in ("DS", "DB", "GS", "GB")] == [70, 1, 70, 1]
    assert all(s[k]["defect_id"] in models for k in ("DS", "DB", "GS", "GB"))


def test_hierarchical_nodes():
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "tb.hsp"
        src.write_text(HIERARCHICAL)
        uniq = Path(d) / "uniquified_tb.hsp"
        names, paths = HierarchyUniquifier(src, "XDUT").uniquify(uniq)
        man = manifest(True, dut="TOP", dut_instance="XDUT", dut_subckts=names, dut_instance_paths=paths)
        circuit = edacurry.parse_eldo(str(uniq))
        Optimizer(circuit, str(uniq), man).optimize_merge()
        engine = DefectEngine(circuit, str(uniq), man)
        engine.generate_defect_universe()
        records = [r for v in engine.get_universe_details().values() for r in v if isinstance(r, dict)]
    # XI1 ties the bulk port to the ground port: D-S and D-B are between the same two nodes of the design, as are
    # G-S and G-B, although the local names of the source and bulk nodes differ
    tied = shorts(records, "INV__XDUT_XI1.MN")
    assert math.isclose(tied["DS"]["weight"], 0.5e-6 / 0.4e-6 * 0.35 + 1) and tied["DB"]["collapsed_into"] == tied["DS"]["defect_id"]
    assert math.isclose(tied["GS"]["weight"], 0.5 + 1) and tied["GB"]["collapsed_into"] == tied["GS"]["defect_id"]
    assert tied["SB"]["weight"] == 0 and "through the ports" in tied["SB"]["z_w_j"]
    # XI2 connects the bulk to another node of the DUT: six separate shorts
    separate = shorts(records, "INV__XDUT_XI2.MN")
    assert all(r["weight"] > 0 and r["collapsed"] is None for r in separate.values())


if __name__ == "__main__":
    test_diode_connected_mosfet()
    test_excluded_short_is_not_summed()
    test_bjt()
    test_weight_is_conserved_and_the_switch_is_respected()
    test_hierarchical_nodes()
    print("test_short_collapse: OK")
