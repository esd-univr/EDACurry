"""Generates top.hsp and manifest_ldo.json for the LDO of Infineon adsbenchmark (v4.0) under ngspice.

The Verilog-A module ldo_stim (src/checker/ldo_checker.va upstream) is both the stimulus and the checker of the
benchmark, and ngspice cannot run it. Its state machine is driven by timers with fixed durations, so it is reproduced
exactly here: the stimuli become sources with the same values and 1 ns transitions, and every check of the checker
becomes .measure statements at the same instants, with the same limits (given as test_limits in the manifest).

The same file with other simulator options is the entry point of the second pass of the campaign (top_second_pass.hsp,
manifest key second_pass): the open gate defects, and the defects whose first simulation gave no result, take their
status from it.

Usage: python3 make_top.py            (writes top.hsp, top_second_pass.hsp and manifest_ldo.json next to this script)
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent

# State sequence of ldo_checker.va: (state, time to the next state, outputs set by the state, check done by the state)
# outputs: dis = vdisable, ibp = bias current (A), vdda = supply offset (V), vref = reference offset (V), iout = load (A)
# checks: A = LDO on, AD = LDO on + settled (|Vout - Vout of the previous check| < maxdiff), AH/AL = LDO on with the
# reference raised/lowered by 50 mV (D: settled), OV/UV = over/undervoltage flagged and LDO off, IDLE = LDO off
STATES = [
    ("INITIAL_STATE",              10e-9, dict(dis=1, ibp=0,    vdda=0,    vref=0,     iout=0),     None),
    ("RAMP_UP_START",              50e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     None),
    ("RAMP_UP_CHECK",              10e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "A"),
    ("RAMP_UP_CHECK_SETT",         10e-9, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AD"),
    ("OVERVOLTAGE_STATE",           5e-6, dict(dis=0, ibp=1e-6, vdda=0.3,  vref=0,     iout=0),     None),
    ("OVERVOLTAGE_CHECK",          10e-9, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "OV"),
    ("UNDERVOLTAGE_STATE",          5e-6, dict(dis=0, ibp=1e-6, vdda=-0.3, vref=0,     iout=0),     None),
    ("UNDERVOLTAGE_CHECK",         50e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "UV"),
    ("AFTER_PULSE_CHECK",          10e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "A"),
    ("AFTER_PULSE_CHECK_SETT",     10e-9, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AD"),
    ("OK_OVERVOLTAGE_STATE",       30e-6, dict(dis=0, ibp=1e-6, vdda=0.2,  vref=0,     iout=0),     None),
    ("OK_OVERVOLTAGE_CHECK",       10e-6, dict(dis=0, ibp=1e-6, vdda=0.2,  vref=0,     iout=0),     "A"),
    ("OK_OVERVOLTAGE_CHECK_SETT",  10e-9, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AD"),
    ("OK_UNDERVOLTAGE_STATE",      30e-6, dict(dis=0, ibp=1e-6, vdda=-0.2, vref=0,     iout=0),     None),
    ("OK_UNDERVOLTAGE_CHECK",      10e-6, dict(dis=0, ibp=1e-6, vdda=-0.2, vref=0,     iout=0),     "A"),
    ("OK_UNDERVOLTAGE_CHECK_SETT", 30e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AD"),
    ("OK_AFTER_PULSE_CHECK",       10e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "A"),
    ("OK_AFTER_PULSE_CHECK_SETT",  10e-9, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AD"),
    ("DISABLE_STATE",               3e-6, dict(dis=1, ibp=1e-6, vdda=0,    vref=0,     iout=0),     None),
    ("DISABLE_CHECK",              10e-9, dict(dis=1, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "IDLE"),
    ("ENABLE_STATE",               30e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     None),
    ("ENABLE_CHECK",               20e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "A"),
    ("ENABLE_CHECK_SETT",          10e-9, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AD"),
    ("VREF_HIGH_STATE",            30e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0.05,  iout=0),     None),
    ("VREF_HIGH_CHECK",            10e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0.05,  iout=0),     "AH"),
    ("VREF_HIGH_CHECK_SETT",       10e-9, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AHD"),
    ("VREF_LOW_STATE",             30e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=-0.05, iout=0),     None),
    ("VREF_LOW_CHECK",             10e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=-0.05, iout=0),     "AL"),
    ("VREF_LOW_CHECK_SETT",        30e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "ALD"),
    ("VREF_NOM_CHECK",             10e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "A"),
    ("VREF_NOM_CHECK_SETT",        10e-9, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AD"),
    ("ILOAD_HIGH_STATE",           30e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=5e-3),  None),
    ("ILOAD_HIGH_CHECK",           10e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=5e-3),  "A"),
    ("ILOAD_HIGH_CHECK_SETT",      10e-9, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AD"),
    ("ILOAD_LOW_STATE",            30e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=-5e-3), None),
    ("ILOAD_LOW_CHECK",            10e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=-5e-3), "A"),
    ("ILOAD_LOW_CHECK_SETT",        5e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AD"),
    ("ILOAD_NOM_CHECK",            10e-6, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "A"),
    ("ILOAD_NOM_CHECK_SETT",       10e-9, dict(dis=0, ibp=1e-6, vdda=0,    vref=0,     iout=0),     "AD"),
]
T0 = 500.5e-9        # V(test_en) crosses V(vdda_ao)/2 = 1.25 V on its 500 ns -> 501 ns ramp (0 -> 2.5 V): sequence start
TR = 1e-9            # transition(..., 0, 1n, 1n)
FCLK = 400e3         # parameter fclk of XI1
VTOL, VNOM, MAXDIFF, MAXIDLE = 5e-3, 1.5, 7e-3, 10e-3
DV_VREF = 1.5 / 1.2 * 50e-3

times, t = [], T0 + 1e-12
for _, duration, _, _ in STATES:
    times.append(t)
    t += duration
T_END = t            # END_STATE: $finish_current_analysis


def pwl(key, scale=1.0):
    """PWL source equivalent to transition(): each change starts at the instant of the state and lasts 1 ns."""
    current = STATES[0][2][key] * scale
    points = [(0.0, current)]
    for (_, _, outputs, _), t_state in zip(STATES, times):
        value = outputs[key] * scale
        if value != current:
            points += [(t_state, current), (t_state + TR, value)]
            current = value
    return "PWL(" + " ".join(f"{a:.12g} {b:.12g}" for a, b in points) + ")"


lines = [
    "* LDO of Infineon adsbenchmark (v4.0) for ngspice, generated by make_top.py: the Verilog-A module ldo_stim",
    "* (stimuli and checker) is replaced by equivalent sources and by .measure statements with the same state",
    "* sequence, check instants and limits (limits in manifest_ldo.json).",
    ".param rbulkpanalog=1m rbulkpcore=1m rhsupanalog=1m rhsupcore=1m td_ps=1n tr_ps=1n vsup1v5=1.5 vsup2v5=2.5 vref=1.2",
    '.inc "model/bip_nom.scs"',
    '.inc "model/mosfets.scs"',
    '.include "tb_ldo.hsp"',
    "* Stimuli (ports of XI1 ldo_stim: vdda_ao=VDDa_pulsed, vref_ao=net011, vdisable_o=net09, ibp_1u_ao=ibias,",
    "* clk_o=net013, vout_aio=vout, overvoltage_i=net23, undervoltage_i=net28)",
    f"Vstim_vddactl stim_vdda 0 {pwl('vdda')}",
    "Bstim_vdda VDDa_pulsed 0 V = V(VDDa!) + V(stim_vdda)",
    f"Vstim_vrefctl stim_vref 0 {pwl('vref')}",
    "Bstim_vref net011 0 V = V(vref) + V(stim_vref)",
    f"Vstim_disctl stim_dis 0 {pwl('dis')}",
    "Bstim_dis net09 0 V = V(stim_dis) * V(VDDa_pulsed)",
    f"Istim_ibp ibias 0 {pwl('ibp', scale=-1.0)}",
    f"Istim_load vout 0 {pwl('iout')}",
    f"Vstim_clkctl stim_clk 0 PULSE(0 1 {T0 + 1e-6:.12g} {TR} {TR} {1 / FCLK / 2 - TR:.12g} {1 / FCLK:.12g})",
    "Bstim_clk net013 0 V = V(stim_clk) * V(VDDa_pulsed)",
    "* Checks of the checker at the instants of the state machine",
]
limits, cmp_vars, previous = {}, [], None
for k, ((state, _, _, check), t_state) in enumerate(zip(STATES, times)):
    if not check:
        continue
    s = f"s{k:02d}"
    at = f"AT={t_state:.12g}"
    lines += [f".measure tran {s}_vo FIND v(vout) {at}", f".measure tran {s}_ov FIND v(net23) {at}",
              f".measure tran {s}_uv FIND v(net28) {at}", f".measure tran {s}_vd FIND v(VDDa_pulsed) {at}",
              f".measure tran {s}_ovm param='{s}_ov-{s}_vd/2'", f".measure tran {s}_uvm param='{s}_uv-{s}_vd/2'"]
    base = check if check in ("OV", "UV", "IDLE") else check.rstrip("D")
    if base in ("A", "AH", "AL"):
        offset = {"A": 0.0, "AH": DV_VREF, "AL": -DV_VREF}[base]
        limits[f"{s}_vo"] = {"lower": round(VNOM - VTOL + offset, 6), "upper": round(VNOM + VTOL + offset, 6)}
    else:
        limits[f"{s}_vo"] = {"lower": None, "upper": MAXIDLE}
    limits[f"{s}_ovm"] = {"lower": 0.0, "upper": None} if check == "OV" else {"lower": None, "upper": 0.0}
    limits[f"{s}_uvm"] = {"lower": 0.0, "upper": None} if check == "UV" else {"lower": None, "upper": 0.0}
    cmp_vars += [f"{s}_vo", f"{s}_ovm", f"{s}_uvm"]
    if check in ("AD", "AHD", "ALD"):
        lines.append(f".measure tran {s}_dvo param='abs({s}_vo-{previous}_vo)'")
        limits[f"{s}_dvo"] = {"lower": None, "upper": MAXDIFF}
        cmp_vars.append(f"{s}_dvo")
    previous = s
FIRST_OPTIONS = ["* 1 TOhm from every node to ground: without it ngspice stops (timestep too small) when the LDO is re-enabled",
                 ".options rshunt=1e12"]
# Second pass: the 1 TOhm shunt sets the voltage of the floating gate of the open gate defect model (the gate is behind
# 1 TOhm, on a 0.5 TOhm + 0.5 TOhm divider between drain and source); 100 TOhm leaves it almost where the divider puts
# it. With Gear integration ngspice completes simulations that it abandons with the trapezoidal method.
SECOND_OPTIONS = ["* Second pass: 100 TOhm from every node to ground, which does not set the voltage of a floating gate, and Gear",
                  "* integration, with which ngspice completes simulations that it abandons with the trapezoidal method",
                  ".options method=gear rshunt=1e14"]
END = [f".tran 1u {T_END + 1e-6:.6g}", ".end"]
(HERE / "top.hsp").write_text("\n".join(lines + FIRST_OPTIONS + END) + "\n")
(HERE / "top_second_pass.hsp").write_text("\n".join(lines + SECOND_OPTIONS + END) + "\n")

manifest = {
    "dut": "cell_ldo",
    "dut_instance": "XI83",
    "dialect": "hspice",
    "tolerance_limit": 5,
    "cmp_vars": cmp_vars,
    "test_limits": limits,
    "llm_triage": False,
    "include_bulk_opens": True,
    "perform_optimization": {"merge": True, "collapse": True},
    "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                        "parameters": [{"name": None, "exclusion_reason": None}]},
    "process_model": {"pdk_name": "adsbenchmark generic models (PTM MOSFETs, bip_nom BJTs)", "corner": "typical"},
    "second_pass": {
        "entry_point": "top_second_pass.hsp",
        "reason": "The first entry point puts 1 TOhm from every node to ground (.options rshunt=1e12), without which "
                  "ngspice stops when the LDO is re-enabled. On the floating gate of the open gate defect model that "
                  "shunt sets the gate voltage, so these defects are simulated with 100 TOhm. The second entry point "
                  "also uses Gear integration, with which ngspice completes simulations that it abandons with the "
                  "trapezoidal method: the defects left without a result by the solver or by the time-out in the "
                  "first pass are simulated with it too.",
        "defect_models": ["open_gate_model"],
        "unknown_causes": ["simulator", "computer"],
        "timeout_s": 3600,
    },
}
(HERE / "manifest_ldo.json").write_text(json.dumps(manifest, indent=1) + "\n")
print(f"{sum(1 for s in STATES if s[3])} checks, {len(cmp_vars)} compared measurements, sequence end {T_END * 1e6:.3f} us")
