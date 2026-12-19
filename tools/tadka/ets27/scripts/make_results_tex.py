#!/usr/bin/env python3
"""Generate data/results.tex (LaTeX macros \\Res*) from a finished bandgap campaign of the tool.

Reads, in the workspace folder of the campaign (tools/<tool>/workspace/bandgap):
  output/defect_coverage_details.json              status, weight and label of every defect
  output/coverage_report.txt                       the Defect Coverage Summary, to check the numbers computed here
  simulation_results/golden_report.json            measurements and duration of the defect-free simulation
  simulation_results/campaign/campaign_meta.json   runs of the campaign (time-out, processes, start and end)

The metrics are those of the Summary:
  * defects with weight <= 0 (collapsed / excluded) are not in the Coverage Details;
  * DC  = detected weight / total weight                  (Rule 3.3a)
  * DDC = detected weight / weight of detectable defects  (Rule 3.4c; labeled defects excluded)
  * unknown % = unknown weight / total weight             (Rule 3.3b)
The script stops if a percentage differs from the table of the Summary.

Macros of the bandgap paragraphs of Sec. V (\\ResBgPar*): gate opens with the two models, the undetected opens of the
two resistor chains with the shift of the output, parametric defects by element type, the drain-source short of M78.
With --relative <workspace> also the DC of the same simulations analysed with the criterion of the tool's original
example (manifest without test limits, golden value +/- tolerance on v_bg_val): \\ResBgRel*.

Usage: python3 -I scripts/make_results_tex.py <workspace/bandgap> <out.tex> [--relative <workspace/bandgap>]
           [--host "..."] [--llm-n 57] [--llm-time "25 min"] [--llm-agree "80\\%"]
The three LLM macros (\\ResLLM*) are written only when a value is given: the paper's campaigns ran with the triage off.
"""
import argparse, collections, json, re
from collections import defaultdict
from datetime import datetime
from pathlib import Path

HOST = r"an Intel Core i7-9700 (8 cores, 3.0\,GHz, 64\,GB of RAM) under WSL2"


def metrics(records):
    tot = det = unk = dtot = ddet = 0.0
    n = nd = nu = 0
    for r in records:
        w = float(r.get("weight") or 0.0)
        if w <= 0:
            continue
        status = str(r.get("detection_status") or "unsimulated").lower()
        reason = str(r.get("undetectability_reason") or "").lower()
        n += 1
        tot += w
        if status == "detected":
            det += w
            nd += 1
        elif status == "unknown":
            unk += w
            nu += 1
        if reason not in ("structurally_undetectable", "potentially_undetectable"):
            dtot += w
            if status == "detected":
                ddet += w
    pct = lambda a, b: 100.0 * a / b if b > 0 else 0.0
    return {"n": n, "det": nd, "unk": nu, "dc": pct(det, tot), "ddc": pct(ddet, dtot), "unkp": pct(unk, tot)}


def summary_table(text):
    """{row label: [shorts, opens, hard, parametric]} of the percentage rows of the Summary."""
    rows = {}
    for label in ("Defect Coverage", "Detectable Coverage", "Unknown Status"):
        m = re.search(rf"\|\s*{label}\s*\|" + r"\s*([\d.]+)%\s*\|" * 4, text)
        rows[label] = [float(x) for x in m.groups()]
    return rows


def measure(log, name):
    m = re.search(rf"{re.escape(name)}\s*=\s*([+-]?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)", log)
    return float(m.group(1))


def si(value, unit, digits=0):
    """Value with an SI prefix for the text, e.g. -3.99e-6 V -> $-4$\\,\\textmu V."""
    for factor, prefix in ((1.0, ""), (1e-3, "m"), (1e-6, r"\textmu "), (1e-9, "n"), (1e-12, "p")):
        if abs(value) >= factor:
            break
    s = f"{value / factor:.{digits}f}"
    s = f"${s}$" if s.startswith("-") else s
    return rf"{s}\,{prefix}{unit}"


CHAINS = [{f"bandgap.R{i}" for i in range(234, 246)}, {f"bandgap.R{i}" for i in range(256, 268)}]


def paragraph_macros(ws, details, m, golden_log):
    """Numbers of the bandgap paragraphs of Sec. V that are not in the table."""
    recs = list(details.values())
    st = lambda r: str(r["detection_status"])
    cmd = lambda name, value: f"\\newcommand{{\\ResBgPar{name}}}{{{value}}}"
    pct = lambda x, y: f"{100 * x / y:.0f}"
    opens = [r for r in recs if r["type"] == "open"]
    open_w = sum(float(r["weight"]) for r in opens)
    # gate opens: every MOS gate has the open with open_model and the one with open_gate_model (Rule 3.2h), for each
    # scope of the open (terminal; one of M and whole instance when M > 1)
    gate = [r for r in opens if r["component_category"] == "mosfet" and r["terminals"] == ["G"]]
    by_model = lambda name: [r for r in gate if r["model_name"] == name]
    om, ogm = by_model("open_model"), by_model("open_gate_model")
    assert len(om) == len(ogm) and len(om) + len(ogm) == len(gate)
    # opens of resistors: one for each resistor (the two terminal opens collapsed)
    r_open = [r for r in opens if r["component_category"] == "resistor"]
    r_und = [r for r in r_open if st(r) == "undetected"]
    chain = [r for r in r_und if any(r["instance_name"] in c for c in CHAINS)]
    assert {r["instance_name"] for r in chain} == CHAINS[0] | CHAINS[1], "the text says: every open of the two chains of twelve escapes"
    v_gold = measure(golden_log, "v_bg50")
    shift = {}
    for r in chain:
        res = json.load(open(ws / "simulation_results" / f"{r['id']}.json"))
        shift[r["instance_name"]] = 1e3 * (measure(res["simulation_result"], "v_bg50") - v_gold)
    per_chain = [sorted(shift[n] for n in c) for c in CHAINS]
    # each chain moves the output to one side; the text gives the largest shift of each
    assert all(min(v) > 0 or max(v) < 0 for v in per_chain), per_chain
    extreme = sorted((max(v, key=abs) for v in per_chain), reverse=True)
    # M78 is the protection transistor between the rails: its drain-source short (collapsed with gate-source) escapes
    m78 = [r for r in recs if r["type"] == "short" and r["instance_name"] == "bandgap.M78" and r["terminals"] == ["D", "S"]]
    assert len(m78) == 1 and st(m78[0]) == "undetected" and not m78[0].get("undetectability_reason"), m78
    # shorts of different elements on one pair of nodes, which the tool keeps as separate defects: the count of the
    # note on Recommendation 3.2p in section 6 of the Summary
    summary = " ".join((ws / "output/coverage_report.txt").read_text().split())
    dup = re.search(r"(\d+) of the (\d+) shorts of the universe join two nodes that the short of another element also joins", summary)
    assert dup and int(dup.group(2)) == m["Short"]["n"], "note on 3.2p not found in the Summary"
    par = [r for r in recs if r["type"] == "parametric"]
    par_by = lambda cat: [r for r in par if r["component_category"] == cat]
    det = lambda rs: sum(1 for r in rs if st(r) == "detected")
    return [cmd("GateN", len(om)), cmd("GateDetOM", det(om)), cmd("GateDetOGM", det(ogm)),
            cmd("ROpenW", pct(sum(float(r["weight"]) for r in r_open), open_w)),
            cmd("ROpenUndN", len(r_und)), cmd("ChainN", len(chain)),
            cmd("ChainW", pct(sum(float(r["weight"]) for r in chain), open_w)),
            cmd("ChainShiftUp", f"{extreme[0]:+.1f}".replace("+", "$+$").replace("-", "$-$")),
            cmd("ChainShiftDown", f"{extreme[1]:+.1f}".replace("+", "$+$").replace("-", "$-$")),
            cmd("DupShorts", dup.group(1)),
            cmd("RParN", len(par_by("resistor"))), cmd("RParDet", det(par_by("resistor"))),
            cmd("MosParN", len(par_by("mosfet"))), cmd("MosParDet", det(par_by("mosfet"))),
            f"%% paragraph checks: undetected resistor opens outside the chains: "
            f"{sorted(r['instance_name'] for r in r_und if r not in chain)}; chain shifts (mV): "
            + "; ".join(f"{v[0]:+.2f}..{v[-1]:+.2f}" for v in per_chain)
            + f"; gate opens by scope: {sorted(collections.Counter(str(r['open_scope']) for r in om).items())}"]


def relative_macros(ws, details):
    """DC of the same simulations with the criterion of the tool's original example."""
    rel = json.load(open(ws / "output/defect_coverage_details.json"))
    assert set(rel) == set(details) and all(rel[k]["weight"] == details[k]["weight"] for k in rel)
    manifest = json.load(open(next(ws.glob("manifest_*relative*.json"))))
    assert "test_limits" not in manifest and manifest["cmp_vars"] == ["v_bg_val"], manifest
    by = defaultdict(list)
    for r in rel.values():
        by[str(r["type"]).lower()].append(r)
    table = summary_table((ws / "output/coverage_report.txt").read_text())
    out = [f"%% relative criterion: {manifest['cmp_vars'][0]} inside golden value +/- {manifest['tolerance_limit']}%"]
    for col, (k, t) in enumerate((("Short", "short"), ("Open", "open"))):
        v = metrics(by[t])
        assert abs(table["Defect Coverage"][col] - v["dc"]) < 0.006
        out.append(f"\\newcommand{{\\ResBgRelDC{k}}}{{{v['dc']:.1f}}}")
    v = metrics(by["parametric"])
    assert abs(table["Defect Coverage"][3] - v["dc"]) < 0.006
    out.append(f"\\newcommand{{\\ResBgRelDCParam}}{{{v['dc']:.1f}}}")
    return out


def seconds(session):
    t = lambda x: datetime.strptime(x, "%Y-%m-%dT%H:%M:%S%z")
    return (t(session["ended"]) - t(session["started"])).total_seconds()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("workspace"); ap.add_argument("out_tex")
    ap.add_argument("--host", default=HOST)
    ap.add_argument("--relative", help="workspace of the same campaign analysed with the relative criterion")
    ap.add_argument("--llm-n"); ap.add_argument("--llm-time"); ap.add_argument("--llm-agree")
    a = ap.parse_args()
    ws = Path(a.workspace)
    details = json.load(open(ws / "output/defect_coverage_details.json"))
    records = list(details.values())
    statuses = {str(r["detection_status"]) for r in records}
    assert statuses <= {"detected", "undetected", "unknown"}, f"campaign not complete? statuses: {statuses}"
    assert all(r.get("simulation_pass") == 1 for r in records), "this script is for a campaign without a second pass"
    by = defaultdict(list)
    for r in records:
        by[str(r["type"]).lower()].append(r)
    m = {"Short": metrics(by["short"]), "Open": metrics(by["open"]),
         "Hard": metrics(by["short"] + by["open"]), "Param": metrics(by["parametric"])}
    assert sum(m[k]["n"] for k in ("Short", "Open", "Param")) == len(records)

    # the same percentages as the table of the Summary
    table = summary_table((ws / "output/coverage_report.txt").read_text())
    for row, key in (("Defect Coverage", "dc"), ("Detectable Coverage", "ddc"), ("Unknown Status", "unkp")):
        for col, k in enumerate(("Short", "Open", "Hard", "Param")):
            assert abs(table[row][col] - m[k][key]) < 0.006, (row, k, table[row][col], m[k][key])

    # runs of the campaign that simulated something: the first one simulates every defect, a later one with a longer
    # time-out simulates again the defects that timed out
    meta = json.load(open(ws / "simulation_results/campaign/campaign_meta.json"))
    runs = [s for s in meta["sessions"] if s.get("simulated")]
    first, later = runs[0], runs[1:]
    assert first["to_simulate"] == len(records) and all(s["rerun_timeouts"] == s["simulated"] for s in later), runs
    assert len(later) <= 1, "more than one run with a longer time-out: decide what the text says"
    golden = json.load(open(ws / "simulation_results/golden_report.json"))
    log = golden["simulation_result"]
    labeled = [r for r in records if r.get("undetectability_reason")]
    assert all(r["label_source"] == "engineer" and r["reason_code"] == "SHORT_SAME_VOLTAGE_NODES" and r["type"] == "short"
               for r in labeled), "labels: only the engineer labels of scripts/label_tied_shorts.py are expected"
    unknown = [r for r in records if r["detection_status"] == "unknown"]
    causes = sorted({str(r.get("unknown_cause")) for r in unknown})

    def opt(v, default):
        return v if v else f"\\TBD{{{default}}}"

    out = [f"%% AUTO-GENERATED by scripts/make_results_tex.py from {ws.name}/output/defect_coverage_details.json".replace("_", "\\_"),
           f"%% (campaign of {len(records)} defects with the command line of the tool, checker-equivalent test,",
           f"%% {len(labeled)} engineer labels of scripts/label_tied_shorts.py -> DDC; percentages checked against the Summary)",
           f"%% runs: " + "; ".join(f"{s['started']} -> {s['ended']}, time-out {s['timeout_s']} s, {s['workers']} processes, "
                                    f"{s['simulated']} simulated" for s in runs),
           f"%% unknown defects: {len(unknown)}, causes {causes}; tool sources sha256 {first.get('tool_sources_sha256', '')[:12]} (campaign), "
           f"{meta['sessions'][-1].get('tool_sources_sha256', '')[:12]} (analysis)",
           f"\\newcommand{{\\ResHost}}{{{a.host}}}",
           f"\\newcommand{{\\ResWorkers}}{{{first['workers']}}}",
           f"\\newcommand{{\\ResTimeout}}{{{first['timeout_s']}\\,s}}",
           f"\\newcommand{{\\ResGoldenTime}}{{{golden['duration_s']:.0f}\\,s}}",
           f"\\newcommand{{\\ResCampaignTime}}{{{sum(seconds(s) for s in runs) / 3600:.1f}\\,h}}",   # reruns included
           f"\\newcommand{{\\ResNumTotal}}{{{len(records)}}}",
           f"\\newcommand{{\\ResTiedN}}{{{len(labeled)}}}"]
    if later:
        s = later[0]
        done = s["simulated"] - sum(1 for r in unknown if r.get("unknown_cause") == "computer")
        out += [f"\\newcommand{{\\ResRerunTimeout}}{{{s['timeout_s']}\\,s}}",
                f"\\newcommand{{\\ResRerunN}}{{{s['simulated']}}}",
                f"\\newcommand{{\\ResRerunCompleted}}{{{done}}}",
                f"\\newcommand{{\\ResRerunTime}}{{{seconds(s) / 60:.0f}\\,min}}"]
    out += [f"\\newcommand{{\\ResGoldenVbg}}{{{measure(log, 'v_bg50'):.4f}\\,V}}",
            f"\\newcommand{{\\ResGoldenIdle}}{{{si(measure(log, 'v_idle'), 'V')}}}",
            f"\\newcommand{{\\ResGoldenDrift}}{{{si(measure(log, 'v_drift'), 'V')}}}"]
    out += paragraph_macros(ws, details, m, log)
    if a.relative:
        out += relative_macros(Path(a.relative), details)
    for k, v in m.items():
        out += [f"\\newcommand{{\\ResN{k}}}{{{v['n']}}}",
                f"\\newcommand{{\\ResDet{k}}}{{{v['det']}}}",
                f"\\newcommand{{\\ResUnkN{k}}}{{{v['unk']}}}",
                f"\\newcommand{{\\ResDC{k}}}{{{v['dc']:.1f}}}",
                f"\\newcommand{{\\ResDDC{k}}}{{{v['ddc']:.1f}}}",
                f"\\newcommand{{\\ResUnk{k}}}{{{v['unkp']:.1f}}}"]
    if a.llm_n or a.llm_time or a.llm_agree:
        out += [f"\\newcommand{{\\ResLLMNumTriaged}}{{{opt(a.llm_n, 'N')}}}",
                f"\\newcommand{{\\ResLLMTime}}{{{opt(a.llm_time, 'T\\,min')}}}",
                f"\\newcommand{{\\ResLLMAgree}}{{{opt(a.llm_agree, 'xx\\%')}}}"]
    Path(a.out_tex).write_text("\n".join(out) + "\n")
    print("\n".join(out))


if __name__ == "__main__":
    main()
