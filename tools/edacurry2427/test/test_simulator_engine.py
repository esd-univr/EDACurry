"""Simulator engine: the settings that the tool sends to ngspice, and when.

- the compatibility mode of the dialect is sent before the circuit is loaded, so that it applies to the first
  simulation of a process too (ngspice reads it while it parses the circuit); sent after the load, as before, it left
  the golden simulation without it and applied to the defects only from the second simulation of each worker on;
- moving it does not change any measured value of the golden simulations checked here: the toy and slow test circuits
  and the bandgap of the workspace (the netlist is the one the tool writes for the golden run);
- one simulator thread per process; the version of the library can be read; a watchdog that fires after the simulation
  has ended does not stop the process.

Each simulation runs in its own process (the setting stays in an ngspice instance once given), with the real ngspice
shared library; about twenty seconds, nearly all for the two bandgap runs. Run with
    LD_LIBRARY_PATH=<ngspice>/lib python test/test_simulator_engine.py"""
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent))
import campaign_testlib as lib
from src.simulator_engine import SimulatorEngine


class OldOrderEngine(SimulatorEngine):
    # The order of main before this change: the compatibility mode after the circuit is loaded
    @classmethod
    def tool_commands(cls, dialect):
        return [("after_load" if "ngbehavior" in command else when, command) for when, command in super().tool_commands(dialect)]


# One simulation in this (fresh) process; prints what the parent compares
def child(entry_point: str, dialect: str, order: str, names: list):
    os.chdir(Path(entry_point).parent)
    engine_class = OldOrderEngine if order == "old" else SimulatorEngine
    with open(os.devnull, "w") as devnull:
        stdout, sys.stdout = sys.stdout, devnull
        try:
            engine = engine_class(lib.ngspice_library(), os.devnull, 600)
            log = engine.simulate(entry_point, dialect)
            threads = engine.query("echo $num_threads")
            version = engine.get_version()
            # The simulation has ended: a late watchdog must find it finished and leave the process alone
            engine.on_timeout()
        finally:
            sys.stdout = stdout
    print("RESULT " + json.dumps({"measures": lib.measures(log, names), "threads": threads, "version": version,
                                  "mode_line": next((line for line in log.splitlines() if "ompatibility mode" in line), None),
                                  "duration": engine.last_duration, "fatal": engine.fatal_exit}))


def start_child(entry_point: str, dialect: str, order: str, names: list) -> subprocess.Popen:
    return subprocess.Popen([sys.executable, __file__, "--child", entry_point, dialect, order, ",".join(names)],
                            stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)


def result_of(process: subprocess.Popen) -> dict:
    output, _ = process.communicate(timeout=600)
    lines = [line for line in output.splitlines() if line.startswith("RESULT ")]
    assert process.returncode == 0 and len(lines) == 1, output[-3000:]
    return json.loads(lines[0][len("RESULT "):])


# Golden simulation of a bench in both orders, each in a fresh process: (new, old)
def both_orders(bench, dialect: str = "hspice") -> tuple:
    netlist, _ = lib.edacurry.write_ngspice(bench.circuit)
    entry_point = bench.director()._write_golden_files(netlist)
    children = [start_child(entry_point, dialect, order, bench.cmp_vars) for order in ("new", "old")]
    return tuple(result_of(process) for process in children)


def test_tool_commands():
    for dialect, behavior in (("hspice", "hsa"), ("Eldo", "hsa"), ("pspice", "ltpsa"), ("ltspice", "ltpsa"), ("kicad", "ki")):
        assert SimulatorEngine.tool_commands(dialect) == [("before_load", "set num_threads=1"),
                                                           ("before_load", f"set ngbehavior={behavior}"),
                                                           ("after_load", "option itl4=20")], dialect
    assert SimulatorEngine.tool_commands("spice") == [("before_load", "set num_threads=1"), ("after_load", "option itl4=20")]


def test_compatibility_mode_before_the_load_and_same_values():
    with tempfile.TemporaryDirectory() as d:
        toy = lib.Bench(Path(d) / "toy", "toy", lib.TOY_NETLIST, lib.TOY_TOP, lib.TOY_CMP_VARS)
        slow = lib.Bench(Path(d) / "slow", "slow", lib.SLOW_NETLIST, lib.slow_top(20), lib.SLOW_CMP_VARS)
        for bench in (toy, slow):
            new, old = both_orders(bench)
            # The mode applies to the first simulation of the process only when it is sent before the load
            assert "hs a" in new["mode_line"], new
            assert "No compatibility mode" in old["mode_line"], old
            assert None not in new["measures"].values() and new["measures"] == old["measures"], (new, old)
            assert new["threads"] == ["stdout 1"] and new["version"].startswith("ngspice-") and not new["fatal"]


def test_bandgap_golden_same_values():
    workspace = lib.TOOL_DIR / "workspace" / "bandgap"
    manifest = json.loads((workspace / "manifest_bandgap.json").read_text())
    # Every measurement of the testbench, not only the compared ones
    names = sorted(set(manifest["cmp_vars"]) | {"v_bg_val", "v_idle", "v_bg50", "v_bg100", "v_drift"})
    with tempfile.TemporaryDirectory() as d:
        folder = Path(d) / "bandgap"
        shutil.copytree(workspace / "model", folder / "model")
        bench = lib.Bench(folder, "bandgap", (workspace / "tb_bandgap.hsp").read_text(), (workspace / "top.hsp").read_text(), names)
        new, old = both_orders(bench, manifest["dialect"])
    assert "hs a" in new["mode_line"] and "No compatibility mode" in old["mode_line"], (new, old)
    assert None not in new["measures"].values(), new
    assert new["measures"] == old["measures"], (new["measures"], old["measures"])
    # The defect-free bandgap passes its own test (limits of the manifest)
    for name, limits in manifest["test_limits"].items():
        value = float(new["measures"][name])
        assert limits["lower"] is None or value >= limits["lower"], (name, value)
        assert limits["upper"] is None or value <= limits["upper"], (name, value)


if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "--child":
        child(sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5].split(","))
        sys.exit(0)
    lib.ngspice_library()
    test_tool_commands()
    print("test_tool_commands: ok")
    test_compatibility_mode_before_the_load_and_same_values()
    print("test_compatibility_mode_before_the_load_and_same_values: ok")
    test_bandgap_golden_same_values()
    print("test_bandgap_golden_same_values: ok")
    print("test_simulator_engine: OK")
