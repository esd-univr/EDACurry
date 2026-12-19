"""Campaign robustness: a detection status must come from a simulation that really ran against a valid defect-free
reference (IEEE Std 2427-2025, Rules 3.3a, 3.3d, 3.3f), and "unknown" means that a simulation was attempted and gave no
result (NOTE 1 of Rule 3.3f).

- the golden simulation that times out, fails or measures nothing stops the campaign before any defect;
- an error while injecting a defect, or a worker process that dies, gives a result that says so and the campaign goes on;
- a campaign in which no simulation at all could be started stops with an error instead of going on to a report;
- a time-out is decided by the watchdog on the duration of each simulation, and a run with a longer time-out
  simulates again only the defects that timed out;
- the counters of a campaign tell a simulation that gave every compared measurement from one that did not;
- stored results are reused only for the same campaign signature (defects, netlist, testbench, model files, simulator),
  and never deleted: an explicit restart archives them;
- before the analysis every defect has exactly one result.

Tiny circuits, real ngspice shared library (under a minute in all). Run with
    LD_LIBRARY_PATH=<ngspice>/lib python test/test_campaign_robustness.py"""
import contextlib
import io
import json
import os
import sys
import tempfile
import traceback
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent))
import campaign_testlib as lib
from src.campaign_director import (CampaignError, GoldenSimulationError, SignatureMismatchError, IntegrityError,
                                   NothingSimulatedError, _Progress)
from src.campaign_store import CampaignStore, load_campaign_meta
from src.simulator_engine import SimulatorEngine


def expect(error_type, action) -> str:
    try:
        action()
    except error_type as e:
        return str(e)
    raise AssertionError(f"{error_type.__name__} not raised")


def mtimes(bench) -> dict:
    return {p.name: p.stat().st_mtime_ns for p in bench.results.glob("*.json")}


def last_session(bench) -> dict:
    return load_campaign_meta(bench.results)["sessions"][-1]


def test_golden_failure_stops_the_campaign():
    with tempfile.TemporaryDirectory() as d:
        # Time-out: the oscillator of the testbench always runs, so the defect-free simulation takes many seconds
        bench = lib.Bench(Path(d) / "timeout", "slow", lib.SLOW_NETLIST, lib.slow_top(always_on=True), lib.SLOW_CMP_VARS)
        message = expect(GoldenSimulationError, lambda: bench.director().run(bench.circuit, 1, "hspice"))
        assert "time-out of 1 s" in message and "1 seconds timeout exceeded" in message, message
        assert bench.result_ids() == set() and not (bench.results / "golden_report.json").exists()
        assert load_campaign_meta(bench.results)["status"] == "failed"
        assert (bench.results / "campaign" / "golden_failure_log.txt").exists()
        # The same check protects a caller that runs the golden simulation by itself
        expect(GoldenSimulationError, lambda: bench.director(results_dir=None).run_golden_simulation(bench.circuit, 1, "hspice"))

        # No measurement: the simulation completes but none of the compared variables is in its output
        bench = lib.Bench(Path(d) / "nomeasure", "toy", lib.TOY_NETLIST, lib.TOY_TOP, ["v_nothere", "v_missing"])
        message = expect(GoldenSimulationError, lambda: bench.director().run(bench.circuit, 60, "hspice"))
        assert "none of the compared measurements (v_nothere, v_missing)" in message, message
        assert "v_sub" in message, "the last lines of the golden log are part of the message"
        assert bench.result_ids() == set() and not (bench.results / "golden_report.json").exists()

        # Simulator failure: the testbench includes a file that does not exist
        broken = lib.TOY_TOP.replace('.include "tb_toy.hsp"', '.include "no_such_models.inc"\n.include "tb_toy.hsp"')
        bench = lib.Bench(Path(d) / "broken", "toy", lib.TOY_NETLIST, broken, lib.TOY_CMP_VARS)
        message = expect(GoldenSimulationError, lambda: bench.director().run(bench.circuit, 60, "hspice"))
        assert "no_such_models.inc" in message, message
        assert bench.result_ids() == set() and not (bench.results / "golden_report.json").exists()
        # Nothing was stored, so the corrected testbench starts the campaign without asking for a restart
        (bench.folder / "top.hsp").write_text(lib.TOY_TOP)
        meta = bench.director(universe=bench.universe[:2]).run(bench.circuit, 60, "hspice")
        assert meta["status"] == "complete" and meta["counts"]["simulated"] == 2 and len(meta["sessions"]) == 1

        # Fatal exit of the simulator (here asked by the testbench itself)
        quitting = lib.TOY_TOP.replace(".end\n", ".control\nquit\n.endc\n.end\n")
        bench = lib.Bench(Path(d) / "quit", "toy", lib.TOY_NETLIST, quitting, lib.TOY_CMP_VARS)
        message = expect(GoldenSimulationError, lambda: bench.director().run(bench.circuit, 60, "hspice"))
        assert "the simulator stopped without completing it" in message and "FATAL ERROR: ngspice" in message, message
        assert bench.result_ids() == set() and not (bench.results / "golden_report.json").exists()

        # One of several compared variables missing: the campaign runs, and says which one cannot detect anything
        bench = lib.Bench(Path(d) / "partial", "toy", lib.TOY_NETLIST, lib.TOY_TOP, ["v_n1", "v_nothere"])
        meta = bench.director(universe=bench.universe[:2]).run(bench.circuit, 60, "hspice")
        assert meta["golden"]["missing_measures"] == ["v_nothere"] and meta["counts"]["simulated"] == 2


def test_worker_failures_do_not_stop_the_campaign():
    with tempfile.TemporaryDirectory() as d:
        bench = lib.Bench(Path(d), "toy", lib.TOY_NETLIST, lib.TOY_TOP, lib.TOY_CMP_VARS)
        marker = Path(d) / "stopped_once"
        universe = bench.universe + [lib.missing_element_defect("DX1", "toy"),
                                     lib.crash_while_injecting_defect("DX2", "toy.R1", "in", "n1"),
                                     lib.stopped_once_defect("DX3", "toy.R1", "in", "n1", marker)]
        meta = bench.director(universe=universe).run(bench.circuit, 60, "hspice")
        assert meta["status"] == "complete"
        # The defects of the toy universe, plus the three that fail on purpose: one of them is simulated in the end
        toy = len(bench.universe)
        assert toy == len(lib.TOY_REFERENCE) and [lib.identity_of(defect) for defect in bench.universe] == \
            [entry[:3] for entry in lib.TOY_REFERENCE.values()]
        assert meta["counts"] == {"defects": toy + 3, "results": toy + 3, "simulated": toy + 1, "incomplete": 0, "timeouts": 0,
                                  "simulation_errors": 0, "not_attempted": 2}, meta["counts"]
        assert bench.result_ids() == set(lib.ids_of(universe))
        # Injection error: no simulation was attempted, with the error text; the old keys are still there
        failed = bench.result("DX1")
        assert failed["simulation_attempted"] is False and failed["timeout_limit_exceeded"] is False
        assert failed["simulation_result"] == "" and failed["target"] == "DX1"
        assert "RNOTHERE" in failed["error"] or "not found" in failed["error"].lower(), failed["error"]
        # Worker process that crashes while injecting: same outcome, and the next defects were simulated by a new process
        crashed = bench.result("DX2")
        assert crashed["simulation_attempted"] is False and "SIGSEGV" in crashed["worker_exit"], crashed
        # Worker process stopped from outside: not an outcome of the defect, which another worker simulates
        again = bench.result("DX3")
        assert marker.exists() and again["simulation_attempted"] is True and again["worker_restarts"] == 1, again
        assert again["simulation_error"] is False and None not in lib.measures(again["simulation_result"], lib.TOY_CMP_VARS).values()
        for identifier in lib.ids_of(bench.universe):
            result = bench.result(identifier)
            assert result["simulation_attempted"] is True and result["simulation_error"] is False
            assert None not in lib.measures(result["simulation_result"], lib.TOY_CMP_VARS).values(), identifier
        assert not list(bench.folder.glob("@*")), "temporary netlists are removed"

        # Resuming tries again the defects that could not be simulated, and only those
        before = mtimes(bench)
        bench.director(universe=universe).run(bench.circuit, 60, "hspice")
        session = last_session(bench)
        assert (session["reused"], session["to_simulate"], session["rerun_not_attempted"]) == (toy + 1, 2, 2), session
        after = mtimes(bench)
        assert {name for name in before if before[name] != after[name]} == {"DX1.json", "DX2.json"}


def test_campaign_without_any_simulation_stops():
    with tempfile.TemporaryDirectory() as d:
        bench = lib.Bench(Path(d), "toy", lib.TOY_NETLIST, lib.TOY_TOP, lib.TOY_CMP_VARS)
        # Every injection fails (as it would with a netlist that the tool reads in another way than the simulator):
        # the golden simulation is fine, and each defect ends as "not attempted"
        broken = [lib.missing_element_defect(f"DX{i}", "toy") for i in range(3)]
        message = expect(NothingSimulatedError, lambda: bench.director(universe=broken).run(bench.circuit, 60, "hspice"))
        assert "none of the 3 defects could be simulated" in message and "First error (@DX0)" in message, message
        assert "RNOTHERE" in message and "No report is produced" in message, message
        # The campaign is marked as failed; the results, which say why, are kept, and the next run tries again
        meta = load_campaign_meta(bench.results)
        assert meta["status"] == "failed" and meta["sessions"][-1]["status"] == "failed"
        assert meta["counts"] == {"defects": 3, "results": 3, "simulated": 0, "incomplete": 0, "timeouts": 0, "simulation_errors": 0,
                                  "not_attempted": 3}, meta["counts"]
        assert bench.result_ids() == {"DX0", "DX1", "DX2"} and (bench.results / "golden_report.json").exists()
        assert all(bench.result(i)["simulation_attempted"] is False and bench.result(i)["error"] for i in bench.result_ids())
        expect(NothingSimulatedError, lambda: bench.director(universe=broken).run(bench.circuit, 60, "hspice"))
        assert last_session(bench)["rerun_not_attempted"] == 3
        # It is a CampaignError: the tool prints the message and stops before the analysis (see edacurry2427.py)
        assert issubclass(NothingSimulatedError, CampaignError)

        # One defect that is simulated is enough for the campaign to complete: the failures are then stated one by
        # one in the results and the analysis reports them as unsimulated
        meta = bench.director(universe=broken + bench.universe[:1]).run(bench.circuit, 60, "hspice", restart=True)
        assert meta["status"] == "complete" and meta["counts"]["not_attempted"] == 3 and meta["counts"]["simulated"] == 1


def test_simulator_process_that_dies_is_a_simulation_without_result():
    with tempfile.TemporaryDirectory() as d:
        bench = lib.Bench(Path(d), "slow", lib.SLOW_NETLIST, lib.slow_top(), lib.SLOW_CMP_VARS)
        # A slow defect (short across R3) whose worker crashes one second after the injection
        universe = bench.universe[:2] + [lib.crash_while_simulating_defect("DK", "slow.R3", "in", "en")]
        meta = bench.director(universe=universe).run(bench.circuit, 60, "hspice")
        assert meta["counts"]["simulation_errors"] == 1 and meta["counts"]["simulated"] == 2, meta["counts"]
        dead = bench.result("DK")
        assert dead["simulation_attempted"] is True and dead["simulation_error"] is True
        assert dead["timeout_limit_exceeded"] is False and dead["simulation_result"].startswith("[SIMULATION ERROR]")
        assert "SIGSEGV" in dead["worker_exit"]
        assert None in lib.measures(dead["simulation_result"], lib.SLOW_CMP_VARS).values()
        # It was attempted: resuming does not simulate it again
        bench.director(universe=universe).run(bench.circuit, 60, "hspice")
        assert last_session(bench)["to_simulate"] == 0


def test_timeout_by_the_watchdog_and_second_pass():
    with tempfile.TemporaryDirectory() as d:
        bench = lib.Bench(Path(d), "slow", lib.SLOW_NETLIST, lib.slow_top(150), lib.SLOW_CMP_VARS)
        ids = lib.ids_of(bench.universe)
        # A log left by an interrupted run must not be read as the time-out of a new simulation of the same defect
        bench.tmp_logs.mkdir()
        (bench.tmp_logs / f"{ids[0]}_log.txt").write_text(f"old log\n{SimulatorEngine.TIMEOUT_MARKER} 1 seconds timeout exceeded.")

        # First pass, one worker, 1 s: the two slow defects time out. The defects queued behind them are simulated
        # more than one second after the campaign started and are not time-outs: the limit is on each simulation.
        meta = bench.director(workers=1).run(bench.circuit, 1, "hspice")
        timed_out = [i for i in ids if bench.result(i)["timeout_limit_exceeded"]]
        assert len(timed_out) == 2 and meta["counts"]["timeouts"] == 2, (timed_out, meta["counts"])
        assert ids[0] not in timed_out and ids.index(timed_out[0]) < len(ids) - 2
        for identifier in ids:
            result = bench.result(identifier)
            assert result["timeout_s"] == 1 and result["simulation_attempted"] is True
            if identifier in timed_out:
                assert result["simulation_result"].rstrip().endswith(f"{SimulatorEngine.TIMEOUT_MARKER} 1 seconds timeout exceeded.")
            else:
                assert None not in lib.measures(result["simulation_result"], lib.SLOW_CMP_VARS).values(), identifier
        assert meta["timeout_s"] == 1 and meta["ngspice_version"].startswith("ngspice-") and meta["workers"] == 1

        # Same time-out again: nothing to simulate
        before = mtimes(bench)
        bench.director().run(bench.circuit, 1, "hspice")
        assert last_session(bench)["to_simulate"] == 0 and mtimes(bench) == before

        # Second pass with a longer time-out: same campaign, only the time-outs are simulated again
        meta = bench.director().run(bench.circuit, 120, "hspice")
        session = last_session(bench)
        assert (session["reused"], session["to_simulate"], session["rerun_timeouts"]) == (len(ids) - 2, 2, 2), session
        after = mtimes(bench)
        assert {name for name in before if before[name] != after[name]} == {f"{i}.json" for i in timed_out}
        for identifier in timed_out:
            result = bench.result(identifier)
            assert result["timeout_limit_exceeded"] is False and result["timeout_s"] == 120 and result["duration_s"] > 1
            assert None not in lib.measures(result["simulation_result"], lib.SLOW_CMP_VARS).values()
        assert meta["timeout_s"] == 120 and len(meta["sessions"]) == 3 and meta["counts"]["timeouts"] == 0
        assert meta["golden"]["reused"] is True


def test_director_stops_a_simulation_whose_watchdog_failed():
    with tempfile.TemporaryDirectory() as d:
        bench = lib.Bench(Path(d), "slow", lib.SLOW_NETLIST, lib.slow_top(), lib.SLOW_CMP_VARS)
        universe = bench.universe[:2] + [lib.without_watchdog_defect("DW", "slow.R3", "in", "en")]
        director = bench.director(universe=universe)
        director._backstop_margin = 1.0
        meta = director.run(bench.circuit, 1, "hspice")
        assert meta["counts"]["timeouts"] == 1 and meta["counts"]["simulated"] == 2, meta["counts"]
        stopped = bench.result("DW")
        # Still a time-out on the real duration of the simulation, and the result says who stopped it
        assert stopped["timeout_limit_exceeded"] is True and stopped["duration_s"] >= 2 and "director" in stopped["timeout_source"]
        assert stopped["simulation_result"].rstrip().endswith(f"{SimulatorEngine.TIMEOUT_MARKER} 1 seconds timeout exceeded.")


def test_signature_and_restart():
    with tempfile.TemporaryDirectory() as d:
        folder = Path(d) / "toy"
        (folder / "models").mkdir(parents=True)
        models = folder / "models" / "toy_models.inc"
        models.write_text(lib.TOY_MODELS)
        bench = lib.Bench(folder, "toy", lib.TOY_NETLIST, lib.TOY_TOP_WITH_MODEL_FILE, lib.TOY_CMP_VARS)
        top = folder / "top.hsp"
        meta = bench.director().run(bench.circuit, 60, "hspice")
        files = meta["signature_inputs"]["files"]
        assert set(files) == {"top.hsp", "models/toy_models.inc", "<netlist under test> tb_toy.hsp"}, files
        assert "timeout" not in json.dumps(meta["signature_inputs"])
        before = mtimes(bench)

        def refused(universe=None) -> str:
            message = expect(SignatureMismatchError, lambda: bench.director(universe=universe).run(bench.circuit, 60, "hspice"))
            assert "--restart" in message and mtimes(bench) == before, "stored results are neither reused nor touched"
            return message

        # A changed model file, a changed testbench, a changed defect list: each is detected and named
        models.write_text(lib.TOY_MODELS.replace("BF=50", "BF=60"))
        assert "file changed: models/toy_models.inc" in refused()
        models.write_text(lib.TOY_MODELS)
        top.write_text(lib.TOY_TOP_WITH_MODEL_FILE.replace(".tran 1u 20u", ".tran 1u 21u"))
        assert "file changed: top.hsp" in refused()
        top.write_text(lib.TOY_TOP_WITH_MODEL_FILE)
        assert "list of defects" in refused(universe=bench.universe[:-1])

        # Back to the same inputs: the campaign is recognized and nothing is simulated
        bench.director().run(bench.circuit, 60, "hspice")
        assert last_session(bench)["to_simulate"] == 0 and mtimes(bench) == before

        # Results without metadata cannot be shown to belong to the campaign
        meta_file = bench.results / "campaign" / "campaign_meta.json"
        saved = meta_file.read_text()
        meta_file.unlink()
        assert "without campaign metadata" in refused()
        meta_file.write_text(saved)

        # Explicit restart after a change: the old folder is archived whole, the new campaign is complete
        top.write_text(lib.TOY_TOP_WITH_MODEL_FILE.replace(".tran 1u 20u", ".tran 1u 21u"))
        meta = bench.director().run(bench.circuit, 60, "hspice", restart=True)
        archives = [p for p in folder.iterdir() if p.name.startswith("simulation_results_archived_")]
        assert len(archives) == 1 and meta["restarted_from"] == archives[0].name
        assert {p.name: p.stat().st_mtime_ns for p in archives[0].glob("*.json")} == before
        assert load_campaign_meta(archives[0])["signature"] == json.loads(saved)["signature"] != meta["signature"]
        assert meta["status"] == "complete" and meta["counts"]["simulated"] == len(bench.universe)
        assert bench.result_ids() == set(lib.ids_of(bench.universe))


def test_integrity_and_lock():
    with tempfile.TemporaryDirectory() as d:
        bench = lib.Bench(Path(d), "toy", lib.TOY_NETLIST, lib.TOY_TOP, lib.TOY_CMP_VARS)
        universe = bench.universe[:4]
        ids = lib.ids_of(universe)
        bench.director(universe=universe).run(bench.circuit, 60, "hspice")
        before = mtimes(bench)

        # A result that belongs to no defect of the campaign stops it before anything is simulated
        foreign = bench.results / "DZZ.json"
        foreign.write_text(json.dumps({"target": "DZZ", "timeout_limit_exceeded": False, "simulation_result": ""}))
        message = expect(IntegrityError, lambda: bench.director(universe=universe).run(bench.circuit, 60, "hspice"))
        assert "DZZ" in message
        foreign.unlink()

        # A missing result is found by the integrity check; the next run simulates that defect only.
        # A truncated or foreign file under the name of a defect is not a result either.
        (bench.results / f"{ids[0]}.json").unlink()
        message = expect(IntegrityError, lambda: CampaignStore(bench.results).check_integrity(ids))
        assert ids[0] in message and "run the same command again" in message
        (bench.results / f"{ids[1]}.json").write_text('{"target": "' + ids[1] + '", "simulation_res')
        bench.director(universe=universe).run(bench.circuit, 60, "hspice")
        session = last_session(bench)
        assert (session["to_simulate"], session["rerun_unusable"]) == (2, 1), session
        after = mtimes(bench)
        assert {name for name in before if before[name] != after[name]} == {f"{ids[0]}.json", f"{ids[1]}.json"}
        CampaignStore(bench.results).check_integrity(ids)

        # One campaign at a time on a results folder
        other = CampaignStore(bench.results)
        other.lock()
        message = expect(CampaignError, lambda: bench.director(universe=universe).run(bench.circuit, 60, "hspice"))
        assert "Another campaign" in message
        other.unlock()
        bench.director(universe=universe).run(bench.circuit, 60, "hspice")


def test_progress_counters():
    # The counter advances at each completion, whatever the order, and never passes the total
    progress = _Progress(5, reused=1)
    assert progress.title() == "Campaign Status: 1/5 processed"
    progress.record({"target": "a", "timeout_limit_exceeded": False})
    progress.record({"target": "b", "timeout_limit_exceeded": True})
    progress.record({"target": "c", "timeout_limit_exceeded": False, "simulation_attempted": False})
    progress.record({"target": "d", "timeout_limit_exceeded": False, "simulation_error": True})
    assert progress.title() == "Campaign Status: 5/5 processed"
    assert (progress.completed, progress.timeouts, progress.not_attempted, progress.simulation_errors) == (1, 1, 1, 1)
    line = progress.line(0)
    assert "5/5 defects processed (1 simulated, 0 of them without all the compared measurements, 1 time-outs, 1 simulator crashes, 1 not simulated, 1 reused)" in line, line


def test_outcome_counters():
    # A simulation that the solver abandons ends normally for the simulator library: it is counted as simulated and,
    # apart, among those without all the compared measurements (the analysis reports them as unknown). A crash of the
    # simulator process is another count.
    with tempfile.TemporaryDirectory() as d:
        director = lib.Bench(Path(d), "toy", lib.TOY_NETLIST, lib.TOY_TOP, lib.TOY_CMP_VARS).director()
        all_measures = "".join(f"{var}               =  1.000000e+00 from=  5.0e-06 to=  2.0e-05\n" for var in lib.TOY_CMP_VARS)
        results = [
            {"target": "a", "timeout_limit_exceeded": False, "simulation_result": all_measures},
            {"target": "b", "timeout_limit_exceeded": False, "simulation_result": all_measures.replace("v_sub", "v_other")},
            {"target": "c", "timeout_limit_exceeded": False, "simulation_result":
                "stderr doAnalyses: TRAN:  Timestep too small; time = 1e-06, timestep = 1.25e-18: trouble with node \"n1\"\n"
                "stderr run simulation(s) aborted\n"},
            {"target": "d", "timeout_limit_exceeded": True, "simulation_result": ""},
            {"target": "e", "timeout_limit_exceeded": False, "simulation_error": True, "simulation_result": ""},
            {"target": "f", "timeout_limit_exceeded": False, "simulation_attempted": False, "simulation_result": ""},
        ]
        summaries = [director._summarize(result) for result in results]
        assert [summary["incomplete"] for summary in summaries] == [False, True, True, False, False, False], summaries
        assert all("simulation_result" not in summary for summary in summaries)
        progress = _Progress(6)
        for summary in summaries:
            progress.record(summary)
        assert (progress.completed, progress.incomplete, progress.timeouts, progress.simulation_errors, progress.not_attempted) == (3, 2, 1, 1, 1)
        line = progress.line(0)
        assert "6/6 defects processed (3 simulated, 2 of them without all the compared measurements, 1 time-outs, 1 simulator crashes, 1 not simulated)" in line, line
        counts = director._count_results(list("abcdef"), {summary["target"]: summary for summary in summaries})
        assert counts == {"defects": 6, "results": 6, "simulated": 3, "incomplete": 2, "timeouts": 1, "simulation_errors": 1, "not_attempted": 1}, counts
        # A measurement that the defect-free simulation does not give either is not compared, hence not missing
        director._compared_vars = [var for var in lib.TOY_CMP_VARS if var != "v_sub"]
        assert [director._summarize(result)["incomplete"] for result in results[:3]] == [False, False, True]


TESTS = [
    test_progress_counters,
    test_outcome_counters,
    test_golden_failure_stops_the_campaign,
    test_worker_failures_do_not_stop_the_campaign,
    test_campaign_without_any_simulation_stops,
    test_simulator_process_that_dies_is_a_simulation_without_result,
    test_timeout_by_the_watchdog_and_second_pass,
    test_director_stops_a_simulation_whose_watchdog_failed,
    test_signature_and_restart,
    test_integrity_and_lock,
]


if __name__ == "__main__":
    lib.ngspice_library()
    for test in TESTS:
        # The tool prints a lot: its output is shown only if the test fails
        output = io.StringIO()
        try:
            with contextlib.redirect_stdout(output):
                test()
        except BaseException:
            print(output.getvalue()[-6000:])
            traceback.print_exc()
            print(f"{test.__name__}: FAILED")
            sys.exit(1)
        print(f"{test.__name__}: ok")
    print("test_campaign_robustness: OK")
