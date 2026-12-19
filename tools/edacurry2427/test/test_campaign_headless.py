"""The tool's own command line runs a whole campaign without a terminal (--headless, automatic when the output is not a
terminal), writes each result as it arrives and resumes an interrupted campaign.

- toy campaign through edacurry2427.py: plain output without terminal control codes, the detection statuses of the
  reference toy campaign, campaign metadata (time-out, ngspice version, workers);
- a second run reuses every stored result; a changed testbench stops the tool until --restart is given;
- a campaign killed half-way (SIGKILL, then SIGTERM) leaves valid results and no process behind, and the resumed
  campaign gives the same results as an uninterrupted one;
- when the tool is killed, the simulation in progress stops with it.

The tool runs on a private copy in a temporary folder (it looks for its workspace next to itself), with the real ngspice
shared library; about half a minute in all. Run with
    LD_LIBRARY_PATH=<ngspice>/lib python test/test_campaign_headless.py"""
import json
import os
import re
import signal
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent))
import campaign_testlib as lib
from src.campaign_store import load_campaign_meta

# Control characters other than new line and tab: escape sequences, carriage returns, backspaces
CONTROL_CODES = re.compile(r"[\x00-\x08\x0b-\x1f\x7f\x9b]")


def workspace_of(tool: Path, dut: str) -> Path:
    return tool / "workspace" / dut


def statuses(tool: Path, dut: str) -> dict:
    details = json.loads((workspace_of(tool, dut) / "output" / "defect_coverage_details.json").read_text())
    return {identifier: str(record["detection_status"]) for identifier, record in details.items()}


def stored_results(tool: Path, dut: str) -> dict:
    results = {}
    for path in (workspace_of(tool, dut) / "simulation_results").glob("*.json"):
        results[path.stem] = json.loads(path.read_text())
    return results


# What a result says, without the parts of the log that may differ between two identical simulations
def essence(result: dict) -> tuple:
    return (result["timeout_limit_exceeded"], result.get("simulation_attempted"), result.get("simulation_error"),
            tuple(sorted(lib.measures(result["simulation_result"], lib.TOY_CMP_VARS).items())))


def processes_in(folder: Path) -> list:
    found = []
    for pid in os.listdir("/proc"):
        if pid.isdigit():
            try:
                cwd = os.readlink(f"/proc/{pid}/cwd")
            except OSError:
                continue
            if cwd.startswith(str(folder)):
                found.append(int(pid))
    return found


def wait_until(condition, seconds: float) -> bool:
    deadline = time.monotonic() + seconds
    while time.monotonic() < deadline:
        if condition():
            return True
        time.sleep(0.02)
    return condition()


def test_toy_campaign_headless():
    with tempfile.TemporaryDirectory() as d:
        tool = lib.make_tool_copy(Path(d))
        workspace = workspace_of(tool, "toy")
        lib.write_workspace(workspace, "toy", lib.TOY_NETLIST, lib.TOY_TOP, lib.TOY_CMP_VARS)
        results_dir = workspace / "simulation_results"

        run = lib.run_tool(tool, "toy", 60, "--headless", "--workers", "2")
        assert run.returncode == 0, run.stdout[-3000:]
        assert not CONTROL_CODES.search(run.stdout), repr(CONTROL_CODES.search(run.stdout))
        # Plain progress lines with counts and elapsed time
        assert "[CampaignDirector] simulating 32 defects on 2 worker processes, one simulator thread each, time-out 60 s (headless)" in run.stdout
        assert re.search(r"\[CampaignDirector\] campaign completed in \d+:\d\d:\d\d: 32 simulated, 0 time-outs, 0 simulator errors, 0 not simulated", run.stdout)
        # Same detection statuses as the reference toy campaign (run with the external headless driver)
        found = statuses(tool, "toy")
        assert found == {identifier: status for identifier, (_, _, status) in lib.TOY_REFERENCE.items()}, found
        assert (workspace / "output" / "coverage_report.txt").exists()
        results = stored_results(tool, "toy")
        assert set(results) == set(lib.TOY_REFERENCE) | {"golden_report"}
        # Result files keep the three keys that their readers know
        assert all({"target", "timeout_limit_exceeded", "simulation_result"} <= set(r) for r in results.values())
        meta = load_campaign_meta(results_dir)
        assert meta["status"] == "complete" and meta["timeout_s"] == 60 and meta["workers"] == 2
        assert meta["threads_per_worker"] == 1 and re.fullmatch(r"ngspice-[\w.+-]+", meta["ngspice_version"])
        assert meta["counts"]["simulated"] == 32 and meta["started"] and meta["ended"]
        before = {p.name: p.stat().st_mtime_ns for p in results_dir.glob("*.json")}

        # Second run, without the flag: the output is a pipe, so the run is headless by itself; everything is reused
        run = lib.run_tool(tool, "toy", 60)
        assert run.returncode == 0, run.stdout[-3000:]
        assert not CONTROL_CODES.search(run.stdout)
        assert "32 stored results reused, 0 to simulate" in run.stdout
        assert {p.name: p.stat().st_mtime_ns for p in results_dir.glob("*.json")} == before
        assert statuses(tool, "toy") == found

        # Changed testbench: the tool stops, keeps the results and asks for --restart
        (workspace / "top.hsp").write_text(lib.TOY_TOP.replace(".tran 1u 20u", ".tran 1u 21u"))
        run = lib.run_tool(tool, "toy", 60)
        assert run.returncode == 1 and "--restart" in run.stdout and "file changed: top.hsp" in run.stdout, run.stdout[-3000:]
        assert "Traceback" not in run.stdout
        assert {p.name: p.stat().st_mtime_ns for p in results_dir.glob("*.json")} == before
        run = lib.run_tool(tool, "toy", 60, "--restart", "--workers", "1")
        assert run.returncode == 0, run.stdout[-3000:]
        archives = [p for p in workspace.iterdir() if p.name.startswith("simulation_results_archived_")]
        assert len(archives) == 1 and len(list(archives[0].glob("D*.json"))) == 32
        meta = load_campaign_meta(results_dir)
        assert meta["restarted_from"] == archives[0].name and meta["workers"] == 1 and meta["counts"]["simulated"] == 32


def interrupt_and_resume(tool: Path, reference: dict, reference_statuses: dict, stop_signal: int):
    workspace = workspace_of(tool, "toy")
    lib.write_workspace(workspace, "toy", lib.TOY_NETLIST, lib.TOY_TOP_LONG, lib.TOY_CMP_VARS)
    results_dir = workspace / "simulation_results"
    log = open(tool / "interrupted.log", "w")
    process = subprocess.Popen(lib.tool_command(tool, "toy", 60, "--headless", "--workers", "1"), cwd=tool,
                               stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)
    try:
        assert wait_until(lambda: len(list(results_dir.glob("D*.json"))) >= 5, 60), "no results after a minute"
        process.send_signal(stop_signal)
        if stop_signal == signal.SIGTERM:
            # Whoever stops a process group (e.g. the "timeout" command) signals its leader twice
            process.send_signal(stop_signal)
        code = process.wait(30)
    finally:
        if process.poll() is None:
            process.kill()
        log.close()
    # The workers do not outlive the tool, and nothing they were doing is recorded as a result
    assert wait_until(lambda: not processes_in(tool), 10), f"processes left behind: {processes_in(tool)}"
    partial = stored_results(tool, "toy")          # every file parses: results are written whole or not at all
    done = set(partial) - {"golden_report"}
    assert 5 <= len(done) < 32, len(done)
    assert all(essence(partial[i]) == essence(reference[i]) for i in done)
    meta = load_campaign_meta(results_dir)
    if stop_signal == signal.SIGTERM:
        assert code == 1 and meta["status"] == "interrupted" and meta["sessions"][-1]["ended"], (code, meta["status"])
        assert meta["counts"]["results"] == len(done) and meta["sessions"][-1]["simulated"] == len(done), meta["counts"]
        assert not list(workspace.glob("@*"))
        output = (tool / "interrupted.log").read_text()
        assert "Traceback" not in output and "[CampaignDirector] Interrupted by signal 15" in output, output[-2000:]
    else:
        assert code == -signal.SIGKILL and meta["status"] == "running"

    run = lib.run_tool(tool, "toy", 60, "--headless", "--workers", "2")
    assert run.returncode == 0, run.stdout[-3000:]
    session = load_campaign_meta(results_dir)["sessions"][-1]
    assert session["status"] == "complete" and session["reused"] >= len(done) and session["reused"] + session["to_simulate"] == 32
    resumed = stored_results(tool, "toy")
    assert set(resumed) == set(reference)
    assert all(essence(resumed[i]) == essence(reference[i]) for i in reference)
    assert statuses(tool, "toy") == reference_statuses
    assert not list(workspace.glob("@*")), "temporary netlists of the interrupted run are removed"


def test_interrupt_and_resume():
    with tempfile.TemporaryDirectory() as d:
        # Uninterrupted campaign, for comparison
        tool = lib.make_tool_copy(Path(d) / "whole")
        lib.write_workspace(workspace_of(tool, "toy"), "toy", lib.TOY_NETLIST, lib.TOY_TOP_LONG, lib.TOY_CMP_VARS)
        run = lib.run_tool(tool, "toy", 60, "--headless", "--workers", "2")
        assert run.returncode == 0, run.stdout[-3000:]
        reference, reference_statuses = stored_results(tool, "toy"), statuses(tool, "toy")
        assert len(reference) == 33 and set(reference_statuses.values()) == {"detected", "undetected"}

        # Killed outright (as by a power cut or a reboot), then stopped on request
        interrupt_and_resume(lib.make_tool_copy(Path(d) / "killed"), reference, reference_statuses, signal.SIGKILL)
        interrupt_and_resume(lib.make_tool_copy(Path(d) / "stopped"), reference, reference_statuses, signal.SIGTERM)


def test_killed_tool_leaves_no_simulation_running():
    with tempfile.TemporaryDirectory() as d:
        tool = lib.make_tool_copy(Path(d))
        workspace = workspace_of(tool, "slow")
        lib.write_workspace(workspace, "slow", lib.SLOW_NETLIST, lib.slow_top(), lib.SLOW_CMP_VARS)
        results_dir = workspace / "simulation_results"
        with open(tool / "killed.log", "w") as log:
            process = subprocess.Popen(lib.tool_command(tool, "slow", 60, "--headless", "--workers", "1"), cwd=tool,
                                       stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)
            try:
                # One worker: after the four fast defects it simulates a slow one, for several seconds
                assert wait_until(lambda: len(list(results_dir.glob("D*.json"))) >= 4, 60), "no results after a minute"
                time.sleep(1.0)
                workers = processes_in(workspace)
                assert len(workers) == 1 and len(list(results_dir.glob("D*.json"))) == 4, workers
                process.kill()
                process.wait(30)
                # The simulation in progress is stopped with the tool: it does not go on for its remaining seconds
                assert wait_until(lambda: not os.path.exists(f"/proc/{workers[0]}"), 2), "the worker outlived the tool"
            finally:
                if process.poll() is None:
                    process.kill()
        time.sleep(0.5)
        assert len(list(results_dir.glob("D*.json"))) == 4


if __name__ == "__main__":
    lib.ngspice_library()
    test_toy_campaign_headless()
    print("test_toy_campaign_headless: ok")
    test_interrupt_and_resume()
    print("test_interrupt_and_resume: ok")
    test_killed_tool_leaves_no_simulation_running()
    print("test_killed_tool_leaves_no_simulation_running: ok")
    print("test_campaign_headless: OK")
