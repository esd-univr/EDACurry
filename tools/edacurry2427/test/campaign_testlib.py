"""Shared helpers of the campaign tests (test_campaign_robustness.py, test_campaign_headless.py,
test_simulator_engine.py): tiny circuits, a defect universe built as the tool builds it, a private copy of the tool to
run its command line, and a few defect models that fail on purpose.

The tests simulate with the real ngspice shared library: it must be found by the dynamic loader, e.g.
    LD_LIBRARY_PATH=<ngspice>/lib python test/test_campaign_robustness.py"""
import json
import os
import shutil
import signal
import subprocess
import sys
import threading
import time
from ctypes.util import find_library
from pathlib import Path

TOOL_DIR = Path(__file__).resolve().parent.parent
REPO_DIR = TOOL_DIR.parent.parent
sys.path.append(str(TOOL_DIR))
from src import Optimizer, DefectEngine, ShortModel
import edacurry

MANIFEST_COMMON = {
    "dialect": "hspice",
    "tolerance_limit": 5,
    "llm_triage": False,
    "include_bulk_opens": True,
    "perform_optimization": {"merge": True, "collapse": True},
    "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                        "parameters": [{"name": None, "exclusion_reason": None}]},
    "process_model": {"pdk_name": "test models", "corner": "typical"},
}

# ---------------------------------------------------------------------------------------------------------------------
# "toy": the circuit of the reference toy campaign (diodes, 4-terminal BJTs, resistors; all its defects are fast)
# ---------------------------------------------------------------------------------------------------------------------
TOY_NETLIST = """* toy DUT: area-based weights of diodes and BJTs (edacurry2427)
.SUBCKT toy in vss n1 n2 out1 out2 sub
R1 in n1 10k
Q1 vss vss n1 sub QP area=1
R2 in n2 10k
Q2 vss vss n2 sub QP 8
D1 n1 out1 DM area=2e-12
R3 out1 vss 100k
D2 n2 out2 DF
R4 out2 vss 100k
RS sub vss 1k
.ENDS
XDUT in 0 n1 n2 out1 out2 sub toy
VIN in 0 DC 3
"""
TOY_TOP = """* toy testbench
.model QP PNP (IS=1e-16 BF=50)
.model DM D (IS=1e-2)
.model DF D (IS=1e-14)
.include "tb_toy.hsp"
.measure tran v_n1 AVG v(n1) from=5u to=20u
.measure tran v_n2 AVG v(n2) from=5u to=20u
.measure tran v_out1 AVG v(out1) from=5u to=20u
.measure tran v_out2 AVG v(out2) from=5u to=20u
.measure tran v_sub AVG v(sub) from=5u to=20u
.tran 1u 20u

.end
"""
TOY_CMP_VARS = ["v_n1", "v_n2", "v_out1", "v_out2", "v_sub"]
# Same testbench with a small maximum time step: each simulation takes a fraction of a second instead of milliseconds,
# so that a campaign can be interrupted half-way
TOY_TOP_LONG = TOY_TOP.replace(".tran 1u 20u", ".tran 1n 20u 0 0.5n")
# Same testbench with the device models in a separate file
TOY_MODELS = "".join(line + "\n" for line in TOY_TOP.splitlines() if line.startswith(".model"))
TOY_TOP_WITH_MODEL_FILE = "".join(line + "\n" for line in TOY_TOP.splitlines() if not line.startswith(".model")).replace(
    '.include "tb_toy.hsp"', '.inc "models/toy_models.inc"\n.include "tb_toy.hsp"')

# Detection status of each defect of the toy campaign: id: (type, element, terminals or MIN/MAX, status). The ids follow
# the enumeration of the defect universe; a collapsed defect is listed under the id and the terminals of the defect
# that stands for its group (the opens of a two-terminal element; the shorts C-E and B-E, C-S and B-S of a transistor
# whose collector and base are on one node).
# Each status has been checked against the circuit (golden: v_n1 = 0.735 V, v_n2 = 0.682 V, v_out1 = 0.2525 V,
# v_out2 = 0.1890 V, v_sub = 0 V; limits: golden +/- 5 %):
# - shorts and opens that existed on main keep the status found there with the external headless driver: the resistor
#   and diode defects move a measured node by 15 % or more; the shorts between vss and sub join two nodes at 0 V; no
#   current flows in the substrate terminal (the model has no substrate junction), so its open, and every defect of
#   RS, changes nothing;
# - the collector open of Q1 and Q2 now leaves the base on vss (an open moves only its own terminal): the transistor
#   saturates, its emitter-base voltage rises by Vt x ln(1.02 / 0.52) = 17 mV (reverse gain 1), which is +2.3 % on
#   v_n1 (inside the limits) and +6.2 % on v_out1 (+8.0 % on v_out2): detected through the output;
# - the base open still turns the transistor off (v_n1 = 2.78 V);
# - parametric defects of the 10 kOhm and 100 kOhm resistors: MIN (half the value) doubles a diode current, +/- 18 mV,
#   i.e. 6.4 % to 8.4 % of the output: detected; MAX (1.5 times the value) moves the output by 3.8 % (out1) and 4.9 %
#   (out2): undetected. The two on out2 are close to the limit (DP19: -4.85 %, DP45: +4.92 %).
TOY_REFERENCE = {
    "D0": ("short", "toy.R1", "P-N", "detected"), "D1": ("open", "toy.R1", "P", "detected"),
    "DP3": ("parametric", "toy.R1", "MIN", "detected"), "DP4": ("parametric", "toy.R1", "MAX", "undetected"),
    "D6": ("short", "toy.Q1", "C-E", "detected"), "D7": ("short", "toy.Q1", "C-S", "undetected"),
    "D10": ("short", "toy.Q1", "E-S", "detected"), "D11": ("open", "toy.Q1", "C", "detected"),
    "D12": ("open", "toy.Q1", "B", "detected"), "D13": ("open", "toy.Q1", "E", "detected"),
    "D14": ("open", "toy.Q1", "S", "undetected"),
    "D15": ("short", "toy.R2", "P-N", "detected"), "D16": ("open", "toy.R2", "P", "detected"),
    "DP18": ("parametric", "toy.R2", "MIN", "detected"), "DP19": ("parametric", "toy.R2", "MAX", "undetected"),
    "D21": ("short", "toy.Q2", "C-E", "detected"), "D22": ("short", "toy.Q2", "C-S", "undetected"),
    "D25": ("short", "toy.Q2", "E-S", "detected"), "D26": ("open", "toy.Q2", "C", "detected"),
    "D27": ("open", "toy.Q2", "B", "detected"), "D28": ("open", "toy.Q2", "E", "detected"),
    "D29": ("open", "toy.Q2", "S", "undetected"),
    "D30": ("short", "toy.D1", "A-C", "detected"), "D31": ("open", "toy.D1", "A", "detected"),
    "D33": ("short", "toy.R3", "P-N", "detected"), "D34": ("open", "toy.R3", "P", "detected"),
    "DP36": ("parametric", "toy.R3", "MIN", "detected"), "DP37": ("parametric", "toy.R3", "MAX", "undetected"),
    "D38": ("short", "toy.D2", "A-C", "detected"), "D39": ("open", "toy.D2", "A", "detected"),
    "D41": ("short", "toy.R4", "P-N", "detected"), "D42": ("open", "toy.R4", "P", "detected"),
    "DP44": ("parametric", "toy.R4", "MIN", "detected"), "DP45": ("parametric", "toy.R4", "MAX", "undetected"),
    "D46": ("short", "toy.RS", "P-N", "undetected"), "D47": ("open", "toy.RS", "P", "undetected"),
    "DP49": ("parametric", "toy.RS", "MIN", "undetected"), "DP50": ("parametric", "toy.RS", "MAX", "undetected"),
}
TOY_STATUSES = {identifier: entry[-1] for identifier, entry in TOY_REFERENCE.items()}

# ---------------------------------------------------------------------------------------------------------------------
# "slow": four resistors. Node "en" is near 0 V in the defect-free circuit; a short across R3 or an open of R4 raises
# it and enables, in the testbench, a ring oscillator (three inverting stages, each with an RC of 1 ns, started from an
# asymmetric state): the simulator
# then has to follow every oscillation, so those defects (and only those) take seconds instead of milliseconds.
# ---------------------------------------------------------------------------------------------------------------------
SLOW_NETLIST = """* slow DUT: two defects enable an oscillator of the testbench
.SUBCKT slow in en out vss
R1 in out 10k
R2 out vss 10k
R3 in en 1meg
R4 en vss 1k
.ENDS
XDUT in en out 0 slow
VIN in 0 DC 3
"""


def slow_top(microseconds: int = 300, always_on: bool = False) -> str:
    # The simulated time sets the number of oscillations, hence the duration of a slow simulation. Only the two
    # measured nodes, and only the last tenth of the time, are saved: a slow simulation stays small in memory.
    enable = "1" if always_on else "v(en) > 1"
    stages = "".join(f"Bring{i} a{i} 0 V = {enable} ? 0.5*(1 - tanh(20*(v(c{(i + 1) % 3 + 1}) - 0.5))) : 0\n"
                     f"Rring{i} a{i} c{i} 1k\nCring{i} c{i} 0 1p\n" for i in (1, 2, 3))
    return f"""* slow testbench
.include "tb_slow.hsp"
{stages}.ic v(c1)=1 v(c2)=0 v(c3)=0
.save v(out) v(en)
.measure tran v_out AVG v(out) from={microseconds * 0.9}u to={microseconds}u
.measure tran v_en AVG v(en) from={microseconds * 0.9}u to={microseconds}u
.tran {microseconds / 100}u {microseconds}u {microseconds * 0.9}u

.end
"""


SLOW_CMP_VARS = ["v_out", "v_en"]


def ngspice_library() -> str:
    library = find_library("ngspice")
    if not library:
        print("ngspice shared library not found: set LD_LIBRARY_PATH to the folder of libngspice")
        sys.exit(2)
    return library


def manifest_for(dut: str, cmp_vars: list) -> dict:
    return dict(MANIFEST_COMMON, dut=dut, cmp_vars=list(cmp_vars))


# Write tb_<dut>.hsp, top.hsp and the manifest of a DUT in a folder; returns the manifest file
def write_workspace(folder: Path, dut: str, netlist: str, top: str, cmp_vars: list) -> Path:
    folder.mkdir(parents=True, exist_ok=True)
    (folder / f"tb_{dut}.hsp").write_text(netlist)
    (folder / "top.hsp").write_text(top)
    manifest = folder / f"manifest_{dut}.json"
    manifest.write_text(json.dumps(manifest_for(dut, cmp_vars), indent=2))
    return manifest


# Everything a CampaignDirector needs for a DUT in a folder, built as edacurry2427.py builds it
class Bench:
    def __init__(self, folder: Path, dut: str, netlist: str, top: str, cmp_vars: list):
        self.folder = folder
        self.dut = dut
        self.cmp_vars = list(cmp_vars)
        self.manifest = manifest_for(dut, cmp_vars)
        write_workspace(folder, dut, netlist, top, cmp_vars)
        self.raw_circuit_filename = f"tb_{dut}.hsp"
        self.circuit_filename = str(folder / self.raw_circuit_filename)
        self.entry_point = str(folder / "top.hsp")
        self.tmp_logs = folder / "tmp_logs"
        self.netlists = folder / "ngspice_defected_netlists"
        self.results = folder / "simulation_results"
        self.netlists.mkdir(exist_ok=True)
        self.circuit = edacurry.parse_eldo(self.circuit_filename)
        Optimizer(self.circuit, self.circuit_filename, self.manifest).optimize_merge()
        # optimize_merge saves the merged netlist next to the tool sources: remove this test's copy
        (TOOL_DIR / "optimized netlists" / f"optimized_{self.raw_circuit_filename}").unlink(missing_ok=True)
        engine = DefectEngine(self.circuit, self.circuit_filename, self.manifest)
        self.universe = engine.generate_defect_universe()

    def director(self, universe=None, **options):
        from src import CampaignDirector
        options.setdefault("results_dir", self.results)
        options.setdefault("cmp_vars", self.cmp_vars)
        options.setdefault("workers", 2)
        options.setdefault("headless", True)
        options.setdefault("progress_interval", 0)
        return CampaignDirector(self.universe if universe is None else universe, ngspice_library(), self.circuit_filename,
                                self.netlists, self.raw_circuit_filename, self.entry_point, self.tmp_logs, **options)

    def result(self, identifier: str) -> dict:
        return json.loads((self.results / f"{identifier}.json").read_text())

    def result_ids(self) -> set:
        return {p.stem for p in self.results.glob("*.json") if p.stem != "golden_report"}


def ids_of(universe) -> list:
    return [d.get_info()["defect_record"]["id"] for d in universe]


# What a defect of the universe is, in the form of TOY_REFERENCE: (type, element, terminals or MIN/MAX)
def identity_of(defect) -> tuple:
    info = defect.get_info()
    record = info["defect_record"]
    what = record["model_name"] if str(record["type"]) == "parametric" else "-".join(info["terminals"])
    return str(record["type"]), record["instance_name"], what


# Number of defects of the "slow" universe that come before its first slow one (the short across R3)
def fast_defects_before_the_first_slow_one(universe) -> int:
    return next(index for index, defect in enumerate(universe) if identity_of(defect)[:2] == ("short", "slow.R3"))


# ---------------------------------------------------------------------------------------------------------------------
# Defects that fail on purpose (defined here, in an importable module, because the worker processes unpickle them)
# ---------------------------------------------------------------------------------------------------------------------
def _short(defect_id: str, instance: str, n1: str, n2: str, cls=ShortModel):
    return cls(defect_id, "resistor", instance, "short_model", "1", 1.0, None, 1, None, n1, n2)


# A short on an element that does not exist: the injection raises
def missing_element_defect(defect_id: str, dut: str):
    return _short(defect_id, f"{dut}.RNOTHERE", "in", "out")


def _crash():
    # What a crash of a native library does to the process, without leaving a core file
    import resource
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    os.kill(os.getpid(), signal.SIGSEGV)


class CrashWhileInjecting(ShortModel):
    # The worker process crashes while it injects the defect (as a fault of the netlist library would do)
    def inject(self, circuit_path):
        _crash()


class CrashWhileSimulating(ShortModel):
    # The worker process crashes a moment after the injection, while the (slow) simulation of the defect is running
    def inject(self, circuit_path):
        timer = threading.Timer(1.0, _crash)
        timer.daemon = True
        timer.start()
        return super().inject(circuit_path)


class StoppedOnce(ShortModel):
    # The first worker that takes the defect is stopped from outside (SIGTERM) while injecting; the next one is not
    def inject(self, circuit_path):
        marker = Path(self._test_marker)
        if not marker.exists():
            marker.write_text("stopped once")
            os.kill(os.getpid(), signal.SIGTERM)
            time.sleep(60)
        return super().inject(circuit_path)


class WithoutWatchdog(ShortModel):
    # The worker that takes this (slow) defect loses its watchdog: the timer of the simulator engine never fires
    def inject(self, circuit_path):
        import types
        import src.simulator_engine as engine_module

        class NeverFires:
            def __init__(self, *args, **kwargs):
                self.daemon = True

            def start(self):
                pass

            def cancel(self):
                pass

        engine_module.threading = types.SimpleNamespace(Timer=NeverFires, Lock=threading.Lock)
        return super().inject(circuit_path)


def without_watchdog_defect(defect_id: str, instance: str, n1: str, n2: str):
    return _short(defect_id, instance, n1, n2, WithoutWatchdog)


def crash_while_injecting_defect(defect_id: str, instance: str, n1: str, n2: str):
    return _short(defect_id, instance, n1, n2, CrashWhileInjecting)


def crash_while_simulating_defect(defect_id: str, instance: str, n1: str, n2: str):
    return _short(defect_id, instance, n1, n2, CrashWhileSimulating)


def stopped_once_defect(defect_id: str, instance: str, n1: str, n2: str, marker: Path):
    defect = _short(defect_id, instance, n1, n2, StoppedOnce)
    defect._test_marker = str(marker)
    return defect


# ---------------------------------------------------------------------------------------------------------------------
# The tool's own command line, on a private copy: edacurry2427.py looks for the workspace and the build next to itself
# ---------------------------------------------------------------------------------------------------------------------
def make_tool_copy(folder: Path) -> Path:
    tool = folder / "repo" / "tools" / "edacurry2427"
    tool.mkdir(parents=True)
    shutil.copy2(TOOL_DIR / "edacurry2427.py", tool / "edacurry2427.py")
    shutil.copytree(TOOL_DIR / "src", tool / "src", ignore=shutil.ignore_patterns("__pycache__"))
    (tool / "workspace").mkdir()
    os.symlink(REPO_DIR / "build", folder / "repo" / "build")
    return tool


def tool_command(tool: Path, dut: str, timeout: int, *extra: str) -> list:
    return [sys.executable, str(tool / "edacurry2427.py"), "-dut", dut, "-i", "top.hsp",
            "-m", str(tool / "workspace" / dut / f"manifest_{dut}.json"), "-t", str(timeout), *extra]


def run_tool(tool: Path, dut: str, timeout: int, *extra: str, wait: float = 300) -> subprocess.CompletedProcess:
    return subprocess.run(tool_command(tool, dut, timeout, *extra), cwd=tool, stdin=subprocess.DEVNULL,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=wait)


# The measurements printed in a simulation log, as text (name -> value)
def measures(log: str, names: list) -> dict:
    import re
    found = {}
    for name in names:
        match = re.search(rf"{re.escape(name)}\s*=\s*([+-]?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)", log)
        found[name] = match.group(1) if match else None
    return found
