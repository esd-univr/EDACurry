#!/usr/bin/env python3
"""Generate data/results_ldo.tex (LaTeX macros \\ResLdo*) from a finished LDO campaign of the tool, second pass included.

Reads, in the workspace folder of the campaign (tools/<tool>/workspace/ldo):
  output/defect_coverage_details.json    status, weight, label and pass of every defect (simulation_pass,
                                         second_pass_reason, first_pass_status)
  output/defect_universe_details.json    to pair the two models of each gate open (Rule 3.2h)
  output/coverage_report.txt             the Defect Coverage Summary, to check the numbers computed here
  simulation_results/                    results, defect-free simulation and campaign_meta.json of the first pass
  simulation_results_second_pass/        the same for the second pass (manifest key second_pass)
  manifest_ldo.json                      compared variables

The metrics are those of the Summary (and of scripts/make_results_tex.py): DC = detected weight / total weight
(Rule 3.3a); DDC = detected weight / weight of the detectable defects, without the labeled ones (Rule 3.4c);
unknown % = unknown weight / total weight (Rule 3.3b). The script stops if a percentage differs from the Summary.

Second pass (\\ResLdoSecond*): the tool simulates again, with the second entry point, the defects that the manifest
selects (gate opens with open_gate_model, and the defects left unknown by the solver or by the time-out); the record of
each of them carries the status of the first pass.
Campaign time (\\ResLdoCampaignTime): sum of the runs of campaign_meta.json that simulated something (a campaign
resumed after an interruption has several), first and second pass together, as the bandgap time includes its reruns.
Macros of the LDO paragraph (\\ResLdoPar*): weight share of the heaviest elements, defects of the divider XI32 and of the
substrate diodes with the largest shift of the analog measurements of the undetected ones (an upper bound, so rounded
up), how many of them stay unknown, the diode shorts without a label, the two gate-open models.

Usage: python3 -I scripts/ldo_results_tex.py <workspace/ldo> <out.tex> [--partial]
--partial (tests only, on an unfinished campaign) skips the completeness checks and the checks on what the text says.
"""
import argparse, collections, json, math, re
from datetime import datetime
from pathlib import Path

ap = argparse.ArgumentParser()
ap.add_argument("workspace"); ap.add_argument("out_tex")
ap.add_argument("--partial", action="store_true", help="tests only: no completeness checks")
a = ap.parse_args()
ws = Path(a.workspace)
FIRST, SECOND = ws / "simulation_results", ws / "simulation_results_second_pass"
status = lambda r: str(r.get("detection_status") or "unsimulated").lower()
kind = lambda r: str(r.get("type", "")).lower()
weight = lambda r: float(r.get("weight") or 0.0)
f = lambda n: f"{n:,}".replace(",", "{,}")


def metrics(records):
    tot = det = unk = dtot = ddet = 0.0
    n = nd = nu = 0
    for r in records:
        w = weight(r)
        if w <= 0:
            continue
        s = status(r)
        reason = str(r.get("undetectability_reason") or "").lower()
        n += 1
        tot += w
        if s == "detected":
            det += w
            nd += 1
        elif s == "unknown":
            unk += w
            nu += 1
        if reason not in ("structurally_undetectable", "potentially_undetectable"):
            dtot += w
            if s == "detected":
                ddet += w
    pct = lambda x, y: 100.0 * x / y if y > 0 else 0.0
    return {"n": n, "det": nd, "unk": nu, "dc": pct(det, tot), "ddc": pct(ddet, dtot), "unkp": pct(unk, tot)}


def summary_table(text):
    rows = {}
    for label in ("Defect Coverage", "Detectable Coverage", "Unknown Status"):
        m = re.search(rf"\|\s*{label}\s*\|" + r"\s*([\d.]+)%\s*\|" * 4, text)
        rows[label] = [float(x) for x in m.groups()]
    return rows


def seconds(session):
    t = lambda x: datetime.strptime(x, "%Y-%m-%dT%H:%M:%S%z")
    if a.partial and not session.get("ended"):
        return 0.0
    return (t(session["ended"]) - t(session["started"])).total_seconds()


records = json.load(open(ws / "output/defect_coverage_details.json"))
assert all(weight(r) > 0 for r in records.values())
if not a.partial:
    statuses = {status(r) for r in records.values()}
    assert statuses <= {"detected", "undetected", "unknown"}, f"campaign not complete? statuses: {statuses}"
by = collections.defaultdict(list)
for r in records.values():
    by[kind(r)].append(r)
m = {"Short": metrics(by["short"]), "Open": metrics(by["open"]),
     "Hard": metrics(by["short"] + by["open"]), "Param": metrics(by["parametric"])}
assert sum(m[k]["n"] for k in ("Short", "Open", "Param")) == len(records)
table = summary_table((ws / "output/coverage_report.txt").read_text())
for row, key in (("Defect Coverage", "dc"), ("Detectable Coverage", "ddc"), ("Unknown Status", "unkp")):
    for col, k in enumerate(("Short", "Open", "Hard", "Param")):
        assert abs(table[row][col] - m[k][key]) < 0.006, (row, k, table[row][col], m[k][key])

# --- campaign: runs, time-outs, defect-free simulations
meta = json.load(open(FIRST / "campaign/campaign_meta.json"))
runs = [s for s in meta["sessions"] if s.get("simulated")]
if a.partial and not runs:
    runs = meta["sessions"][-1:]
if not a.partial:
    assert sum(s["simulated"] for s in runs) == len(records), "a defect simulated twice in the first pass: check the runs"
assert len({(s["timeout_s"], s["workers"]) for s in runs}) == 1, f"runs with different time-outs or processes: {runs}"
hours = sum(seconds(s) for s in runs) / 3600

# --- second pass
sel = {k: r for k, r in records.items() if r.get("simulation_pass") == 2}
first = lambda r: str(r["first_pass_status"]).split(" ")[0]          # "unknown (simulator)" -> "unknown"
second_lines = []
hours2 = 0.0
if sel:
    meta2 = json.load(open(SECOND / "campaign/campaign_meta.json"))
    runs2 = [s for s in meta2["sessions"] if s.get("simulated")]
    hours2 = sum(seconds(s) for s in runs2) / 3600
    by_model = [k for k, r in sel.items() if str(r["second_pass_reason"]).startswith("model:")]
    assert all(records[k]["model_name"] == "open_gate_model" for k in by_model)
    assert all(str(sel[k]["second_pass_reason"]).startswith("unknown:") for k in sel if k not in by_model)
    assert all(first(sel[k]) == "unknown" for k in sel if k not in by_model)
    flow = collections.Counter((first(r), status(r)) for r in sel.values())
    unk_first_only = sum(1 for r in records.values() if r.get("simulation_pass") == 1 and status(r) == "unknown")
    unk_before = unk_first_only + sum(n for (b, _), n in flow.items() if b == "unknown")
    unk_after = sum(1 for r in records.values() if status(r) == "unknown")
    if not a.partial:
        # the text says that every unknown of the first pass is simulated again
        assert unk_first_only == 0, f"{unk_first_only} unknown defects of the first pass are not in the second pass"
        assert len({s["timeout_s"] for s in runs2}) == 1, runs2
    second_lines = [r"\newcommand{\ResLdoSecondN}{" + f(len(sel)) + "}",
                    r"\newcommand{\ResLdoSecondGate}{" + f(len(by_model)) + "}",
                    r"\newcommand{\ResLdoSecondOther}{" + f(len(sel) - len(by_model)) + "}",
                    r"\newcommand{\ResLdoSecondGateUnk}{" + f(sum(1 for k in by_model if first(sel[k]) == "unknown")) + "}",
                    r"\newcommand{\ResLdoSecondTimeout}{" + f(runs2[0]["timeout_s"]) + r"\,s}",
                    r"\newcommand{\ResLdoSecondGoldenTime}{" + f"{meta2['golden']['duration_s']:.0f}" + r"\,s}",
                    r"\newcommand{\ResLdoSecondTime}{" + f"{sum(seconds(s) for s in runs2) / 3600:.1f}" + r"\,h}",
                    r"\newcommand{\ResLdoSecondUnkBefore}{" + f(unk_before) + "}",
                    r"\newcommand{\ResLdoSecondUnkAfter}{" + f(unk_after) + "}",
                    # status changes of defects that the first pass had classified
                    r"\newcommand{\ResLdoSecondNewUnk}{" + f(sum(n for (b, c), n in flow.items() if b != "unknown" and c == "unknown")) + "}",
                    r"\newcommand{\ResLdoSecondFlip}{" + f(sum(n for (b, c), n in flow.items() if {b, c} == {"detected", "undetected"})) + "}",
                    "%% second pass, status first -> second: " + ", ".join(f"{b}->{c} {n}" for (b, c), n in sorted(flow.items())),
                    "%% second pass, first-pass status with its cause: "
                    + ", ".join(f"{k} {n}" for k, n in sorted(collections.Counter(str(r["first_pass_status"]) for r in sel.values()).items())),
                    "%% unknown at the end, by cause: "
                    + ", ".join(f"{k} {n}" for k, n in sorted(collections.Counter(str(r.get("unknown_cause")) for r in records.values() if status(r) == "unknown").items()))]

# --- macros of the LDO paragraph
MAN = json.load(open(ws / "manifest_ldo.json"))
ANALOG = [v for v in MAN["cmp_vars"] if v.endswith("_vo") or v.endswith("_dvo")]


def value(text, var):  # as Analyzer._extract_metric_value
    mt = re.search(rf"{re.escape(var)}\s*(?:=|\s)\s*([+-]?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)", text)
    return float(mt.group(1)) if mt else None


def analog(path):
    t = json.load(open(path)).get("simulation_result", "")
    t = t if isinstance(t, str) else json.dumps(t)
    return {v: value(t, v) for v in ANALOG}


folder = lambda r: SECOND if r.get("simulation_pass") == 2 else FIRST
gold = {d: analog(d / "golden_report.json") for d in ({FIRST, SECOND} if sel else {FIRST})}


def shift_mv(k):
    """Largest shift (mV) of the analog measurements from the defect-free simulation of the pass the result comes from."""
    d = folder(records[k])
    v, g = analog(d / f"{k}.json"), gold[d]
    s = [abs(v[x] - g[x]) for x in ANALOG if v.get(x) is not None and g.get(x) is not None]
    return 1e3 * max(s) if s else None


inst = lambda r: str(r.get("instance_path") or "")
wsum = lambda t: sum(weight(r) for r in by[t])
und = lambda keys: [k for k in keys if status(records[k]) == "undetected"]
max_shift = lambda keys: max((s for s in (shift_mv(k) for k in und(keys)) if s is not None), default=float("nan"))
ceil_to = lambda x, nd: math.ceil(x * 10 ** nd - 1e-9) / 10 ** nd      # the text gives the shifts as upper bounds
unk = lambda keys: [k for k in keys if status(records[k]) == "unknown"]
pass_shorts = [r for r in by["short"] if inst(r) == "XI83.XI9.M0"]
pass_w = sum(weight(r) for r in pass_shorts)
pass_det = sum(weight(r) for r in pass_shorts if status(r) == "detected")
# resistors: weight of the open of each element (Annex E: (R / 800 Ohm) / 2 for each terminal, the two collapsed, so
# R = 800 Ohm x weight)
r_opens = [r for r in by["open"] if r.get("component_category") == "resistor"]
ropen = collections.Counter()
for r in r_opens:
    ropen[inst(r)] += weight(r)
assert all(r.get("collapsed") for r in r_opens), "resistor opens are expected collapsed, one for each resistor"
r_det = all(status(r) == "detected" for r in r_opens)
is_diode = lambda r: str(r.get("instance_name")).startswith("sub_diode__")
div = [k for k, r in records.items() if inst(r).startswith("XI83.XI32.") and not is_diode(r)]
div_det = sum(status(records[k]) == "detected" for k in div)
dio = [k for k, r in records.items() if is_diode(r)]
dio_n = len({str(records[k]["instance_name"]).split(".")[0] for k in dio})
dio_det = sum(status(records[k]) == "detected" for k in dio)
dio_s = sum(kind(records[k]) == "short" for k in dio)
# gate open with the two models (Rule 3.2h): open_gate_model paired with open_model on the gate of the same element,
# same scope of the open (terminal, one of M, whole instance)
dud = json.load(open(ws / "output/defect_universe_details.json"))
gate = collections.defaultdict(dict)
for recs in dud.values():
    for r in recs:
        if isinstance(r, dict) and r.get("defect_type") == "open" and r.get("terminals") == ["G"] and float(r.get("weight") or 0) > 0:
            assert r["name"] not in gate[(r["defect_instance"], r.get("open_scope"))]
            gate[(r["defect_instance"], r.get("open_scope"))][r["name"]] = str(r["defect_id"])
pairs = [(g["open_model"], g["open_gate_model"]) for g in gate.values() if len(g) == 2]
assert len(pairs) == len(gate), "a gate open without its second model"
gx = collections.Counter((status(records[o]), status(records[g])) for o, g in pairs)
hard = [k for k, r in records.items() if kind(r) in ("short", "open")]
und_w = sum(weight(records[k]) for k in und(hard))
esc_w = sum(weight(records[k]) for k in und(hard) if k in set(div) | set(dio))
# opens of one of the M devices of the output PMOS that escape (the text gives their share of the undetected weight)
pass_1ofm = [k for k, r in records.items() if kind(r) == "open" and inst(r) == "XI83.XI9.M0" and r.get("open_scope") == "one_of_m"]
pass_m = {int(float(records[k]["multiplier"])) for k in pass_1ofm}
pass_open_esc_w = sum(weight(records[k]) for k in und(pass_1ofm))
labeled = [k for k, r in records.items()
           if str(r.get("undetectability_reason") or "").lower() in ("structurally_undetectable", "potentially_undetectable")]
assert all(kind(records[k]) == "short" and status(records[k]) == "undetected" and records[k]["label_source"] == "engineer"
           and records[k]["reason_code"] == "SHORT_SAME_VOLTAGE_NODES" for k in labeled), "labels: only those of scripts/ldo_label_tied_shorts.py"
# diode shorts without a label: the text says that they connect the rails (the labeled ones join two tied nodes)
dio_rail = [k for k in dio if kind(records[k]) == "short" and k not in set(labeled)]
pctw = lambda x, y: f"{100 * x / y:.0f}" if y else r"\TBD{x}"
par = [r"\newcommand{\ResLdoParTiedN}{" + str(len(labeled)) + "}",
       r"\newcommand{\ResLdoParPassShortW}{" + pctw(pass_w, wsum("short")) + "}",
       r"\newcommand{\ResLdoParPassDet}{" + pctw(pass_det, pass_w) + "}",
       r"\newcommand{\ResLdoParShortCountPct}{" + pctw(m["Short"]["det"], m["Short"]["n"]) + "}",
       r"\newcommand{\ResLdoParOpenCountPct}{" + pctw(m["Open"]["det"], m["Open"]["n"]) + "}",
       r"\newcommand{\ResLdoParEscW}{" + pctw(esc_w, und_w) + "}",
       r"\newcommand{\ResLdoParPassOpenEscW}{" + pctw(pass_open_esc_w, und_w) + "}",
       r"\newcommand{\ResLdoParRN}{" + str(len(ropen)) + "}",
       r"\newcommand{\ResLdoParROpenW}{" + pctw(sum(ropen.values()), wsum("open")) + "}",
       r"\newcommand{\ResLdoParRMin}{" + f"{min(ropen.values()) * 800 / 1e6:.2f}" + "}",
       r"\newcommand{\ResLdoParRMax}{" + f"{max(ropen.values()) * 800 / 1e6:.1f}" + "}",
       r"\newcommand{\ResLdoParDivN}{" + str(len(div)) + "}",
       r"\newcommand{\ResLdoParDivUnk}{" + str(len(unk(div))) + "}",
       r"\newcommand{\ResLdoParDivShift}{" + f"{ceil_to(max_shift(div), 1):.1f}" + "}",
       r"\newcommand{\ResLdoParDiodeN}{" + str(dio_n) + "}",
       r"\newcommand{\ResLdoParDiodeDefects}{" + str(len(dio)) + "}",
       r"\newcommand{\ResLdoParDiodeShorts}{" + str(dio_s) + "}",
       r"\newcommand{\ResLdoParDiodeUnk}{" + str(len(unk(dio))) + "}",
       r"\newcommand{\ResLdoParDiodeRailShorts}{" + str(len(dio_rail)) + "}",
       r"\newcommand{\ResLdoParDiodeShift}{" + f"{ceil_to(max_shift(dio), 2):.2f}" + "}",
       r"\newcommand{\ResLdoParGatePairs}{" + str(len(pairs)) + "}",
       r"\newcommand{\ResLdoParGateDetOGM}{" + str(sum(n for (o, g), n in gx.items() if g == "detected")) + "}",
       r"\newcommand{\ResLdoParGateDetOM}{" + str(sum(n for (o, g), n in gx.items() if o == "detected")) + "}",
       r"\newcommand{\ResLdoParGateOnlyOGM}{" + str(gx[("undetected", "detected")]) + "}",
       r"\newcommand{\ResLdoParGateOnlyOM}{" + str(gx[("detected", "undetected")]) + "}",
       f"%% paragraph checks: resistors {sorted(ropen)} all detected={r_det}; divider XI32 detected {div_det}/{len(div)}, "
       f"undetected {len(und(div))}, unknown {len(unk(div))}, largest shift {max_shift(div):.3f} mV; "
       f"substrate diodes detected {dio_det}/{len(dio)}, undetected {len(und(dio))}, unknown {len(unk(dio))}, "
       f"largest shift {max_shift(dio):.3f} mV; diode shorts {dio_s}, labeled {dio_s - len(dio_rail)}; output PMOS, opens of "
       f"one of {sorted(pass_m)} devices: {len(pass_1ofm)}, undetected {len(und(pass_1ofm))} with weight {pass_open_esc_w:g} of "
       f"{und_w:g} undetected hard weight; gate-model cross table (open_model, open_gate_model) "
       + ", ".join(f"{o}/{g} {n}" for (o, g), n in sorted(gx.items()))]
if not a.partial:
    assert pass_m == {150} and und(pass_1ofm), "the text says: undetected opens in one of the 150 devices of the output PMOS"
    assert div_det == 0 and dio_det == 0 and r_det, "the text says: nothing detected in XI32 and in the diodes, every resistor open detected"

L = [f"%% AUTO-GENERATED by scripts/ldo_results_tex.py from the LDO campaign in {ws.name}/ (command line of the tool, both passes)"
     + (" -- PARTIAL, TEST ONLY" if a.partial else ""),
     "%% (Intel Core i7-9700, WSL2; engineer labels of scripts/ldo_label_tied_shorts.py; percentages checked against the Summary)",
     "%% first pass: " + "; ".join(f"{s['started']} -> {s.get('ended')}, {s.get('simulated')} simulated" for s in runs)
     + f"; tool sources sha256 {runs[0].get('tool_sources_sha256', '')[:12]} (campaign), {meta['sessions'][-1].get('tool_sources_sha256', '')[:12]} (analysis)",
     r"\newcommand{\ResLdoWorkers}{" + str(runs[0]["workers"]) + "}",
     r"\newcommand{\ResLdoTimeout}{" + f(runs[0]["timeout_s"]) + r"\,s}",
     r"\newcommand{\ResLdoGoldenTime}{" + f"{meta['golden']['duration_s']:.0f}" + r"\,s}",
     f"%% campaign time: first pass {hours:.2f} h + second pass {hours2:.2f} h",
     r"\newcommand{\ResLdoCampaignTime}{" + f"{hours + hours2:.0f}" + r"\,h}",
     r"\newcommand{\ResLdoNumTotal}{" + f(len(records)) + "}"] + second_lines
for k, v in m.items():
    L += [rf"\newcommand{{\ResLdoN{k}}}{{{f(v['n'])}}}",
          rf"\newcommand{{\ResLdoDet{k}}}{{{f(v['det'])}}}",
          rf"\newcommand{{\ResLdoUnkN{k}}}{{{f(v['unk'])}}}",
          rf"\newcommand{{\ResLdoDC{k}}}{{{v['dc']:.1f}}}",
          rf"\newcommand{{\ResLdoDDC{k}}}{{{v['ddc']:.1f}}}",
          rf"\newcommand{{\ResLdoUnk{k}}}{{{v['unkp']:.1f}}}"]
L += par
Path(a.out_tex).write_text("\n".join(L) + "\n")
print("\n".join(L))
