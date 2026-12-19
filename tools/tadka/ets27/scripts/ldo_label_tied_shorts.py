#!/usr/bin/env python3
"""Engineer labels (triage@<id>.json) for the undetected LDO shorts between two nodes that the test bench ties together,
with the rule already used for the bandgap (scripts/label_tied_shorts.py).

In the LDO test bench the DUT instance XI83 of cell_ldo has its ports inh_bulkpanalog and inh_hsupanalog both on
VDDa_pulsed, and its ports inh_bulkn and inh_lSup on VSSb! and VSS!, which the supplies block ties together with
R0 = 1 mOhm. A 100 Ohm short between two of these nodes changes no voltage and no current at the ports: no test applied
with this test bench can detect it. The label is structurally undetectable with the reason code
SHORT_SAME_VOLTAGE_NODES of the tool (Rule 3.4e of IEEE Std 2427-2025).

The nodes of the terminals are resolved up to the nodes of the DUT with hierarchy.dut_node_map of the tool. Shorts
between two ports of a cell copy that the parent cell connects to the SAME node of the DUT already have weight 0 and are
not in the Coverage Details. Labels are written only for shorts with weight > 0 that are undetected (a warning for the
others). Each label names its defect (element, type, terminals), so the tool reports it as stale if the defect universe
changes. DDC (Rule 3.4c) excludes the labeled defects; DC is unchanged.

Usage: python3 -I scripts/ldo_label_tied_shorts.py <tool dir> <workspace/ldo> [<labels dir>]
  <tool dir>: tools/<tool> of the repository (for src/hierarchy.py); labels dir: default <workspace/ldo>/output/llm_triage
Then run the tool again on the same workspace with --no-llm: it reuses every stored result and applies the labels.
"""
import collections, importlib.util, json, sys
from pathlib import Path

tool, ws = Path(sys.argv[1]), Path(sys.argv[2])
out = Path(sys.argv[3]) if len(sys.argv) > 3 else ws / "output/llm_triage"
spec = importlib.util.spec_from_file_location("hierarchy", tool / "src/hierarchy.py")
hierarchy = importlib.util.module_from_spec(spec)
spec.loader.exec_module(hierarchy)

copies = json.load(open(ws / "output/hierarchy_map.json"))["copies"]
paths = {name: m["path"] for name, m in copies.items()}
nodes_of = hierarchy.dut_node_map(ws / "output/uniquified_tb_ldo.hsp", paths)

# connections of the test bench, checked on the line of the DUT instance
tb = (ws / "tb_ldo.hsp").read_text(encoding="latin-1")
assert "XI83 clk disable ibias overvoltage undervoltage vout ref VSSb! VDDa_pulsed VDDa_pulsed VSS! cell_ldo" in tb
assert "XI68 VSSb! VDDba! VDDbc! VDDa! VDDc! VSS! supplies" in tb and "R0 inh_lSup inh_bulkn R='1m'" in tb
TIED = {frozenset({"XI83.inh_hsupanalog", "XI83.inh_bulkpanalog"}):
            "the test bench connects both ports of the DUT instance XI83 to VDDa_pulsed",
        frozenset({"XI83.inh_lSup", "XI83.inh_bulkn"}):
            "the test bench connects them to VSS! and VSSb!, which R0 (1 mOhm) of the supplies block ties together"}

details = json.load(open(ws / "output/defect_coverage_details.json"))
out.mkdir(parents=True, exist_ok=True)
n, skipped = 0, collections.Counter()
for k, r in details.items():
    if str(r.get("type")).lower() != "short" or float(r.get("weight") or 0) <= 0:
        continue
    nodes = r["node_terminals"]
    cell = str(r["instance_name"]).split(".")[0]
    pair = frozenset(nodes_of.get(cell, {}).get(x, f"{cell}.{x}") for x in nodes[:2])
    if pair not in TIED:
        continue
    status = str(r.get("detection_status")).lower()
    if status != "undetected":
        skipped[status] += 1
        print(f"WARNING: {k} ({r['instance_path']}) is {status}, not labeled")
        continue
    a, b = sorted(nodes[:2])
    label = {
        "defect_id": k,
        "instance_name": r["instance_name"],
        "defect_type": "short",
        "terminals": r["terminals"],
        "category": "structurally_undetectable",
        "reason_code": "SHORT_SAME_VOLTAGE_NODES",
        "technical_reason": (f"Terminal nodes {a} and {b} of {r['instance_path']} resolve to the DUT ports "
                             f"{' and '.join(sorted(pair))}; {TIED[pair]}, so the two nodes cannot have different voltages "
                             "and the 100 Ohm short cannot change any voltage or current at the ports."),
        "suggested_remediation": "None with this test bench; a pin-to-pin leakage test would require separate rail and well pins.",
        "source": "engineer",
    }
    (out / f"triage@{k}.json").write_text(json.dumps(label, indent=4))
    n += 1
print(f"{n} labels written to {out}; tied shorts not labeled, by status: {dict(skipped)}")
