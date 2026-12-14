"""Hierarchical DUT: a short between two terminals whose cell ports the parent cell connects to the same node is not a
short site (Rule 3.1b) and gets a zero weight with a justification (Rule 3.1m), as in the flattened netlist.

Two copies of the same inverter: XI1 ties the NMOS bulk port to the ground port (one node), XI2 connects it to a separate
DUT port (two nodes). Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_hierarchy.py
or directly with python."""
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine, HierarchyUniquifier
from src.hierarchy import dut_node_map
import edacurry

NETLIST = """* hierarchical DUT test
.GLOBAL VSS!
.SUBCKT INV A Z vdd vss bn bp
MP Z A vdd bp PANA W=1u L=0.4u
MN Z A vss bn NANA W=0.5u L=0.4u
.ENDS
.SUBCKT TOP in out vdd vss vbn
XI1 in mid vdd vss vss vdd INV
XI2 mid out vdd vss vbn vdd INV
.ENDS
XDUT in out vdd 0 vbn TOP
.end
"""


def build(tmp: Path):
    src = tmp / "tb.hsp"
    src.write_text(NETLIST)
    uniq = tmp / "uniquified_tb.hsp"
    names, paths = HierarchyUniquifier(src, "XDUT").uniquify(uniq)
    manifest = {"dut": "TOP", "dut_instance": "XDUT", "dut_subckts": names, "dut_instance_paths": paths,
                "perform_optimization": {"merge": True, "collapse": True}, "include_bulk_opens": True,
                "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                                    "parameters": [{"name": None, "exclusion_reason": None}]}}
    circuit = edacurry.parse_eldo(str(uniq))
    Optimizer(circuit, str(uniq), manifest).optimize_merge()
    engine = DefectEngine(circuit, str(uniq), manifest)
    records = [r for v in engine.get_universe_details().values() for r in v if isinstance(r, dict)]
    return uniq, paths, records


def short(records, instance, n1, n2):
    found = [r for r in records if str(r["defect_type"]).endswith("short") and r["defect_instance"] == instance
             and {r["n1"], r["n2"]} == {n1, n2}]
    assert len(found) == 1, (instance, n1, n2, found)
    return found[0]


def test_dut_node_map_stops_at_dut_ports():
    with tempfile.TemporaryDirectory() as d:
        uniq, paths, _ = build(Path(d))
        nodes = dut_node_map(uniq, paths)
        assert nodes["INV__XDUT_XI1"]["vss"] == nodes["INV__XDUT_XI1"]["bn"] == "XDUT.vss"
        assert nodes["INV__XDUT_XI2"]["bn"] == "XDUT.vbn"           # a separate DUT port stays a separate node
        assert nodes["INV__XDUT_XI1"]["Z"] == nodes["INV__XDUT_XI2"]["A"] == "XDUT.mid"


def test_short_on_ports_tied_by_the_parent_has_zero_weight():
    with tempfile.TemporaryDirectory() as d:
        _, _, records = build(Path(d))
        tied = short(records, "INV__XDUT_XI1.MN", "vss", "bn")
        assert float(tied["weight"]) == 0
        assert "through the ports" in tied["z_w_j"] and "XDUT.vss" in tied["z_w_j"]
        separate = short(records, "INV__XDUT_XI2.MN", "vss", "bn")
        assert float(separate["weight"]) > 0 and separate["z_w_j"] is None
        # bulk and source ports of both PMOS are tied to vdd by the parent
        for inst in ("INV__XDUT_XI1.MP", "INV__XDUT_XI2.MP"):
            assert float(short(records, inst, "vdd", "bp")["weight"]) == 0


if __name__ == "__main__":
    test_dut_node_map_stops_at_dut_ports()
    test_short_on_ports_tied_by_the_parent_has_zero_weight()
    print("test_hierarchy: OK")
