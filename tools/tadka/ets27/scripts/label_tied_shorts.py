#!/usr/bin/env python3
"""Write engineer labels (triage@<id>.json) for the undetected shorts whose two nodes the test bench ties together.

In the adsbenchmark bandgap test bench, the `supplies` block connects each rail to the bulk node of the same well
through 1 mOhm (R0: inh_lSup-inh_bulkn, R2: inh_hsupanalog-inh_bulkpanalog). A 100 Ohm short between two such nodes
cannot change any voltage, so no test applied through this test bench can detect it. The label is structurally
undetectable with the reason code SHORT_SAME_VOLTAGE_NODES of the tool (Rule 3.4e of IEEE Std 2427-2025) and the
explanation that the DCS prints. Each label names its defect (element, type, terminals), so the tool reports it as
stale if the defect universe changes and the id passes to another defect. The tool applies a label written by an
engineer as it is and DDC (Rule 3.4c) excludes the labeled defects. DC is unchanged.

Usage: python3 -I scripts/label_tied_shorts.py <defect_coverage_details.json> <labels_out_dir>
Then run the tool again on the same workspace with --no-llm: it reuses every stored result and applies the labels.
"""
import sys, json
from pathlib import Path

TIED = {frozenset({"inh_lSup", "inh_bulkn"}): "R0 (1 mOhm) ties inh_bulkn to inh_lSup",
        frozenset({"inh_hsupanalog", "inh_bulkpanalog"}): "R2 (1 mOhm) ties inh_bulkpanalog to inh_hsupanalog"}

details = json.load(open(sys.argv[1]))
out = Path(sys.argv[2]); out.mkdir(parents=True, exist_ok=True)
n = 0
for r in details.values():
    if str(r["type"]) != "short" or float(r["weight"] or 0) <= 0:
        continue
    pair = frozenset(r.get("node_terminals") or [])
    if pair not in TIED:
        continue
    if str(r["detection_status"]) != "undetected":
        print(f"WARNING: {r['id']} is {r['detection_status']}, not labeled")
        continue
    a, b = sorted(pair)
    label = {
        "defect_id": r["id"],
        "instance_name": r["instance_name"],
        "defect_type": "short",
        "terminals": r["terminals"],
        "category": "structurally_undetectable",
        "reason_code": "SHORT_SAME_VOLTAGE_NODES",
        "technical_reason": (f"Nodes {a} and {b} are the rail and the bulk node of the same well; in the test bench "
                             f"{TIED[pair]}, so the two nodes cannot have different voltages and the 100 Ohm short "
                             "cannot change any voltage or current at the ports."),
        "suggested_remediation": "None with this test bench; a pin-to-pin leakage test would require separate rail and well pins.",
        "source": "engineer",
    }
    (out / f"triage@{r['id']}.json").write_text(json.dumps(label, indent=4))
    n += 1
print(f"{n} labels written to {out}")
