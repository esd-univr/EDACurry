"""The tool's own command line runs a whole campaign without a terminal (--headless, automatic when the output is not a
terminal), writes each result as it arrives and resumes an interrupted campaign.

- toy campaign through edacurry2427.py: plain output without terminal control codes, the detection statuses of the
  reference toy campaign, campaign metadata (time-out, ngspice version, workers);
- the outputs of that run agree with each other: Defect Universe Details with the fields of the universe and the
  flags of the analysis, element list, Defect Coverage Details, and a Summary that states simulator and time-out;
- a second run reuses every stored result; a label and a reviewed proposal of the LLM are applied by runs that only
  repeat the analysis; a changed testbench stops the tool until --restart is given, and --restart archives the results
  and leaves the triage and review files as they are, saying what to do with them;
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
from src import review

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

        # The number of defects is that of the universe of the toy circuit, whatever it is: the reference lists them
        total = len(lib.TOY_REFERENCE)
        run = lib.run_tool(tool, "toy", 60, "--headless", "--workers", "2")
        assert run.returncode == 0, run.stdout[-3000:]
        assert not CONTROL_CODES.search(run.stdout), repr(CONTROL_CODES.search(run.stdout))
        # Plain progress lines with counts and elapsed time
        assert f"[CampaignDirector] simulating {total} defects on 2 worker processes, one simulator thread each, time-out 60 s (headless)" in run.stdout
        assert re.search(rf"\[CampaignDirector\] campaign completed in \d+:\d\d:\d\d: {total} simulated, 0 of them without all the compared measurements, 0 time-outs, 0 simulator crashes, 0 not simulated", run.stdout)
        # The defects are those of the reference, each with its id, and have its detection status
        found = statuses(tool, "toy")
        details = json.loads((workspace / "output" / "defect_coverage_details.json").read_text())
        identities = {identifier: (str(record["type"]), record["instance_name"],
                                   record["model_name"] if record["type"] == "parametric" else "-".join(record["terminals"]),
                                   str(record["detection_status"])) for identifier, record in details.items()}
        assert identities == lib.TOY_REFERENCE, identities
        assert found == lib.TOY_STATUSES, found
        assert (workspace / "output" / "coverage_report.txt").exists()
        results = stored_results(tool, "toy")
        assert set(results) == set(lib.TOY_REFERENCE) | {"golden_report"}
        # Result files keep the three keys that their readers know
        assert all({"target", "timeout_limit_exceeded", "simulation_result"} <= set(r) for r in results.values())
        meta = load_campaign_meta(results_dir)
        assert meta["status"] == "complete" and meta["timeout_s"] == 60 and meta["workers"] == 2
        assert meta["threads_per_worker"] == 1 and re.fullmatch(r"ngspice-[\w.+-]+", meta["ngspice_version"])
        assert meta["counts"]["simulated"] == total and meta["started"] and meta["ended"]
        before = {p.name: p.stat().st_mtime_ns for p in results_dir.glob("*.json")}

        # The outputs of one run agree with each other. Defect Universe Details: the fields of the universe (written
        # after merge and collapse) are still there after the analysis added its flags; the element list is next to it
        output = workspace / "output"
        universe_records = [r for r in json.loads((output / "defect_universe_details.json").read_text())["toy"] if "defect_id" in r]
        simulated = {r["defect_id"]: r for r in universe_records if r["weight"] > 0}
        assert set(simulated) == set(lib.TOY_REFERENCE)
        for record in universe_records:
            assert {"potentially_undetectable", "structurally_undetectable", "reason_code"} <= set(record), record["defect_id"]
            assert record["defect_type"] == "parametric" or record["terminals"], record["defect_id"]
        assert simulated["D6"]["collapsed"] == 2 and [e["terminals"] for e in simulated["D6"]["collapsed_from"]] == [["C", "E"], ["B", "E"]]
        elements = json.loads((output / "defect_universe_elements.json").read_text())["toy"]
        assert [row["instance_name"] for row in elements] == [f"toy.{n}" for n in ("R1", "Q1", "R2", "Q2", "D1", "R3", "D2", "R4", "RS")]
        # Defect Coverage Details: what each defect is applied to, next to the keys of its record
        assert details["D11"]["terminals"] == ["C"] and details["D11"]["open_scope"] == "terminal" and details["D11"]["terminal_index"] == 0
        assert details["DP4"]["parameters"][0]["defective_value"] == 15000.0 and details["DP4"]["parameters"][0]["positional"] is True
        assert all(details[i]["weight"] == simulated[i]["weight"] for i in details)
        # Summary: simulator and time-out as the campaign recorded them, the element list, the coverage of the table
        summary = " ".join((output / "coverage_report.txt").read_text().split())
        assert f"Simulator : {meta['ngspice_version']}" in summary
        assert f"Simulation Time-out : 60 s for each defect ({total} results)" in summary
        assert "defect_universe_elements.json file" in summary and "Unsupported Elements : None" in summary
        weights = {kind: sum(r["weight"] for r in details.values() if r["type"] == kind) for kind in ("short", "open", "parametric")}
        detected = {kind: sum(r["weight"] for r in details.values() if r["type"] == kind and r["detection_status"] == "detected")
                    for kind in weights}
        coverage = [100 * detected[kind] / weights[kind] for kind in ("short", "open")]
        coverage += [100 * (detected["short"] + detected["open"]) / (weights["short"] + weights["open"]), 100 * detected["parametric"] / weights["parametric"]]
        row = next(line for line in (output / "coverage_report.txt").read_text().splitlines() if line.startswith("| Defect Coverage"))
        assert [cell.strip() for cell in row.strip("|").split("|")[1:]] == [f"{value:.2f}%" for value in coverage], row

        # Second run, without the flag: the output is a pipe, so the run is headless by itself; everything is reused
        run = lib.run_tool(tool, "toy", 60)
        assert run.returncode == 0, run.stdout[-3000:]
        assert not CONTROL_CODES.search(run.stdout)
        assert f"{total} stored results reused, 0 to simulate" in run.stdout
        assert {p.name: p.stat().st_mtime_ns for p in results_dir.glob("*.json")} == before
        assert statuses(tool, "toy") == found

        # Review flow through the command line, on the stored results (the analysis only is repeated): a label of an
        # engineer on the short across RS (both ends at 0 V), and a proposal of the LLM on the short between collector
        # and substrate of Q1, which waits in the review file until a person confirms it
        triage = output / "llm_triage"
        (triage / "triage@D46.json").write_text(json.dumps({
            "defect_id": "D46", "category": "structurally_undetectable", "reason_code": "SHORT_SAME_VOLTAGE_NODES",
            "technical_reason": "sub and vss are both at 0 V.", "suggested_remediation": "None"}))
        (triage / "triage@D7.json").write_text(json.dumps({
            "defect_id": "D7", "source": "llm", "category": "structurally_undetectable",
            "reason_code": "SHORT_SAME_VOLTAGE_NODES", "technical_reason": "No current flows in the substrate."}))
        run = lib.run_tool(tool, "toy", 60, "--no-llm")
        assert run.returncode == 0 and "1 potentially/structurally undetectable classifications proposed by the LLM await review" in run.stdout
        assert "WARNING: 1 labels written by an engineer identify their defect by its id only" in run.stdout
        details = json.loads((output / "defect_coverage_details.json").read_text())
        assert details["D46"]["undetectability_reason"] == "structurally_undetectable" and details["D46"]["label_source"] == "engineer"
        assert details["D7"]["undetectability_reason"] is None and details["D7"]["label_status"] == "pending_review"
        review_file = output / "llm_review.csv"
        rows, delimiter = review.read_review_file(review_file)
        assert [row["defect_id"] for row in rows] == ["D7"] and rows[0]["review_status"] == ""
        rows[0]["review_status"], rows[0]["reviewer"] = "confirmed", "A. Reviewer"
        review_file.write_text(review.review_file_text(rows, delimiter), encoding="utf-8")
        run = lib.run_tool(tool, "toy", 60, "--no-llm")
        assert run.returncode == 0, run.stdout[-3000:]
        details = json.loads((output / "defect_coverage_details.json").read_text())
        assert (details["D7"]["undetectability_reason"], details["D7"]["llm_review_status"], details["D7"]["reviewer"]) == \
            ("structurally_undetectable", "confirmed", "A. Reviewer")
        assert {p.name: p.stat().st_mtime_ns for p in results_dir.glob("*.json")} == before and statuses(tool, "toy") == found
        assert (output / "llm_review.previous.csv").exists()
        review_files = {p: p.read_bytes() for p in list(triage.glob("*.json")) + [review_file, output / "llm_review.previous.csv"]}
        assert len(review_files) == 4

        # Changed testbench: the tool stops, keeps the results and asks for --restart
        (workspace / "top.hsp").write_text(lib.TOY_TOP.replace(".tran 1u 20u", ".tran 1u 21u"))
        run = lib.run_tool(tool, "toy", 60)
        assert run.returncode == 1 and "--restart" in run.stdout and "file changed: top.hsp" in run.stdout, run.stdout[-3000:]
        assert "Traceback" not in run.stdout
        assert {p.name: p.stat().st_mtime_ns for p in results_dir.glob("*.json")} == before
        assert {p: p.read_bytes() for p in review_files} == review_files
        run = lib.run_tool(tool, "toy", 60, "--restart", "--workers", "1", "--no-llm")
        assert run.returncode == 0, run.stdout[-3000:]
        # --restart archives the simulation results only: labels, proposals and review decisions are where they were,
        # byte for byte, and the tool says what they are bound to and what to do with them
        assert {p: p.read_bytes() for p in review_files} == review_files
        said = " ".join(run.stdout.split())
        assert "--restart leaves the review files of" in said
        assert "2 triage files in llm_triage (1 written by an engineer or unreadable, 1 answers of the LLM), llm_review.csv and llm_review.previous.csv" in said
        assert "labels of an engineer: check each one against the new output/defect_universe_details.json" in said
        assert "1 have none (written by an earlier version of the tool): delete them" in said
        assert "decisions in llm_review.csv: each is applied only to the proposal with the same fingerprint" in said
        # The universe is the same, so the label and the confirmed proposal still apply after the new campaign
        details = json.loads((output / "defect_coverage_details.json").read_text())
        assert details["D46"]["label_status"] == "applied" and details["D7"]["llm_review_status"] == "confirmed"
        archives = [p for p in workspace.iterdir() if p.name.startswith("simulation_results_archived_")]
        assert len(archives) == 1 and len(list(archives[0].glob("D*.json"))) == total
        meta = load_campaign_meta(results_dir)
        assert meta["restarted_from"] == archives[0].name and meta["workers"] == 1 and meta["counts"]["simulated"] == total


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
    assert 5 <= len(done) < len(lib.TOY_REFERENCE), len(done)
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
    assert session["status"] == "complete" and session["reused"] >= len(done)
    assert session["reused"] + session["to_simulate"] == len(lib.TOY_REFERENCE)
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
        assert set(reference) == set(lib.TOY_REFERENCE) | {"golden_report"}
        assert set(reference_statuses.values()) == {"detected", "undetected"}

        # Killed outright (as by a power cut or a reboot), then stopped on request
        interrupt_and_resume(lib.make_tool_copy(Path(d) / "killed"), reference, reference_statuses, signal.SIGKILL)
        interrupt_and_resume(lib.make_tool_copy(Path(d) / "stopped"), reference, reference_statuses, signal.SIGTERM)


def test_killed_tool_leaves_no_simulation_running():
    with tempfile.TemporaryDirectory() as d:
        tool = lib.make_tool_copy(Path(d))
        workspace = workspace_of(tool, "slow")
        lib.write_workspace(workspace, "slow", lib.SLOW_NETLIST, lib.slow_top(), lib.SLOW_CMP_VARS)
        results_dir = workspace / "simulation_results"
        # The defects come in the order of the universe: the fast ones of R1 and R2, then the short across R3
        fast = lib.fast_defects_before_the_first_slow_one(
            lib.Bench(Path(d) / "universe", "slow", lib.SLOW_NETLIST, lib.slow_top(), lib.SLOW_CMP_VARS).universe)
        assert fast >= 2
        with open(tool / "killed.log", "w") as log:
            process = subprocess.Popen(lib.tool_command(tool, "slow", 60, "--headless", "--workers", "1"), cwd=tool,
                                       stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT)
            try:
                # One worker: after the fast defects it simulates a slow one, for several seconds
                assert wait_until(lambda: len(list(results_dir.glob("D*.json"))) >= fast, 60), "no results after a minute"
                time.sleep(1.0)
                workers = processes_in(workspace)
                assert len(workers) == 1 and len(list(results_dir.glob("D*.json"))) == fast, workers
                process.kill()
                process.wait(30)
                # The simulation in progress is stopped with the tool: it does not go on for its remaining seconds
                assert wait_until(lambda: not os.path.exists(f"/proc/{workers[0]}"), 2), "the worker outlived the tool"
            finally:
                if process.poll() is None:
                    process.kill()
        time.sleep(0.5)
        assert len(list(results_dir.glob("D*.json"))) == fast


if __name__ == "__main__":
    lib.ngspice_library()
    test_toy_campaign_headless()
    print("test_toy_campaign_headless: ok")
    test_interrupt_and_resume()
    print("test_interrupt_and_resume: ok")
    test_killed_tool_leaves_no_simulation_running()
    print("test_killed_tool_leaves_no_simulation_running: ok")
    print("test_campaign_headless: OK")
