"""Second pass of a campaign (manifest key second_pass, src/second_pass.py): a declared group of defects takes its
detection status from a second simulation with another entry point.

The circuit is one NMOS with a resistive load, biased so that its drain sits at twice its gate voltage (2.4 V and
1.2 V). The open gate defect model leaves the gate at the mid-point between drain and source, which is then the
voltage it had: the defect changes nothing and is undetected. The first entry point adds a shunt of 1 GOhm on every
node (.options rshunt), as a testbench does to help convergence: on the floating gate, behind 1 TOhm, that shunt pulls
the gate to ground, the transistor turns off and the same defect is detected. The second entry point has no shunt.

- by defect model: the open gate defect is simulated again with the second entry point and takes its status from
  there; the records and the Summary say so, with the difference between the two entry points and what the first pass
  had found; every other defect keeps the first pass; without the declaration the same results give the first status;
- by cause of an unknown: a defect whose first simulation was abandoned by the solver is added to the second pass,
  whose stored results stay valid, and gets a status;
- a changed second entry point stops the tool and names --restart-second-pass, which archives the results of the
  second pass only;
- a wrong declaration stops the tool before any simulation;
- a campaign director with a selection simulates and checks only the selected defects, and the selection may change;
- each pass is compared with its own defect-free simulation; a missing result of the second pass stops the analysis.

Real ngspice shared library, about one minute. Run with
    LD_LIBRARY_PATH=<ngspice>/lib python test/test_second_pass.py"""
import json
import re
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent))
import campaign_testlib as lib
from src import second_pass
from src.second_pass import SecondPassConfig, SecondPassError
from src import Analyzer
from src.campaign_store import load_campaign_meta, IntegrityError

AMP_NETLIST = """* amp DUT: one NMOS with a resistive load
.SUBCKT amp in out vdd vss
M1 out in vss vss NCH W=10u L=1u
R1 vdd out 4.8k
.ENDS
XDUT in out vdd 0 amp
VDD vdd 0 DC 3
VIN in 0 DC 1.2
"""
# KP x W/L = 1 mA/V^2, so 125 uA at 0.5 V of overdrive: v(out) = 3 V - 4.8 kOhm x 125 uA = 2.4 V = 2 x v(in)
AMP_TOP = """* amp testbench
.model NCH NMOS (LEVEL=1 VTO=0.7 KP=100u)
.include "tb_amp.hsp"
* shunt on every node, as a convergence aid
.options rshunt=1e9
.measure tran v_out AVG v(out) from=5u to=20u
.tran 1u 20u

.end
"""
AMP_TOP_SECOND = AMP_TOP.replace("* shunt on every node, as a convergence aid\n.options rshunt=1e9\n", "* no shunt: second pass\n")
AMP_CMP_VARS = ["v_out"]
REASON = "The shunt of the first entry point sets the voltage of the floating gate of the open gate defect model."
ABORTED_LOG = ("stderr doAnalyses: TRAN:  Timestep too small; time = 1e-06, timestep = 1.25e-18: trouble with node \"out\"\n"
               "stderr run simulation(s) aborted\n")


def write_amp(tool: Path, declaration) -> Path:
    workspace = tool / "workspace" / "amp"
    lib.write_workspace(workspace, "amp", AMP_NETLIST, AMP_TOP, AMP_CMP_VARS)
    (workspace / "top_second_pass.hsp").write_text(AMP_TOP_SECOND)
    set_declaration(workspace, declaration)
    return workspace


def set_declaration(workspace: Path, declaration) -> None:
    manifest = lib.manifest_for("amp", AMP_CMP_VARS)
    if declaration is not None:
        manifest["second_pass"] = declaration
    (workspace / "manifest_amp.json").write_text(json.dumps(manifest, indent=2))


def details_of(workspace: Path) -> dict:
    return json.loads((workspace / "output" / "defect_coverage_details.json").read_text())


def summary_of(workspace: Path) -> str:
    return " ".join((workspace / "output" / "coverage_report.txt").read_text().split())


def result_names(folder: Path) -> set:
    return {p.stem for p in folder.glob("*.json")}


def measured(folder: Path, identifier: str) -> float:
    log = json.loads((folder / f"{identifier}.json").read_text())["simulation_result"]
    return float(lib.measures(log, AMP_CMP_VARS)["v_out"])


def test_second_pass_by_model_and_by_unknown_cause():
    with tempfile.TemporaryDirectory() as d:
        tool = lib.make_tool_copy(Path(d))
        by_model = {"entry_point": "top_second_pass.hsp", "reason": REASON, "defect_models": ["open_gate_model"]}
        workspace = write_amp(tool, by_model)
        first_dir, second_dir = workspace / "simulation_results", workspace / second_pass.RESULTS_DIR_NAME

        # ---- selection by defect model
        run = lib.run_tool(tool, "amp", 60, "--headless", "--workers", "2")
        assert run.returncode == 0, run.stdout[-3000:]
        details = details_of(workspace)
        gate = [i for i, r in details.items() if r["model_name"] == "open_gate_model"]
        assert len(gate) == 1, gate
        gate = gate[0]
        assert "Second pass with top_second_pass.hsp: 1 of" in run.stdout and "(1 by defect model, 0 without a result in the first pass)" in run.stdout
        assert f"[CampaignDirector::run] Selection of 1 of the {len(details)} defects of the universe" in run.stdout
        # The circuit does what the test relies on: 2.4 V without defect in both passes; gate pulled low by the shunt
        # in the first pass (output at the supply), left where it was in the second
        assert abs(measured(first_dir, "golden_report") - 2.4) < 1e-3 and abs(measured(second_dir, "golden_report") - 2.4) < 1e-3
        assert measured(first_dir, gate) > 2.9 and abs(measured(second_dir, gate) - 2.4) < 1e-3
        # The status of the selected defect is that of the second pass; the record says where it comes from
        record = details[gate]
        assert str(record["detection_status"]) == "undetected", record
        assert (record["simulation_pass"], record["second_pass_reason"], record["first_pass_status"]) == (2, "model:open_gate_model", "detected")
        others = {i: r for i, r in details.items() if i != gate}
        assert all(r["simulation_pass"] == 1 and r["second_pass_reason"] is None and r["first_pass_status"] is None for r in others.values())
        assert {str(r["detection_status"]) for r in others.values()} <= {"detected", "undetected"}
        # Every defect has a result of the first pass; the second folder holds the selected defect and its own golden
        assert result_names(first_dir) == set(details) | {"golden_report"}
        assert result_names(second_dir) == {gate, "golden_report"}
        meta = load_campaign_meta(second_dir)
        assert meta["status"] == "complete" and meta["selection"] == {"defects": 1, "of": len(details)}
        assert meta["signature"] != load_campaign_meta(first_dir)["signature"] and load_campaign_meta(first_dir)["selection"] is None
        # The Summary states the second pass, its reason, the difference between the entry points and the outcome
        summary = summary_of(workspace)
        assert f"Second Pass : 1 of the {len(details)} simulated defects take their status from a second simulation" in summary, summary
        assert f"Second Pass Reason : {REASON} (statement of the manifest)" in summary
        assert "Second Pass Selection : 1 by defect model (open_gate_model: 1)" in summary
        assert 'Entry Point Difference : only in top.hsp: ".options rshunt=1e9". Comments apart, every other statement' in summary
        assert "Second Pass Outcome : selected by defect model: 0 have the status of the first pass, 1 another one (detected -> undetected: 1)" in summary
        assert "Second Pass Simulator : ngspice-" in summary and "time-out 60 s (1 results)" in summary
        assert f"Simulation Time-out : 60 s for each defect of the first pass ({len(details) - 1} results)" in summary
        statuses_with = {i: str(r["detection_status"]) for i, r in details.items()}

        # ---- same command again: every result of both passes is reused
        run = lib.run_tool(tool, "amp", 60, "--headless", "--workers", "2")
        assert run.returncode == 0, run.stdout[-3000:]
        assert f"{len(details)} defects: {len(details)} stored results reused, 0 to simulate" in run.stdout
        assert "1 defects: 1 stored results reused, 0 to simulate" in run.stdout
        assert {i: str(r["detection_status"]) for i, r in details_of(workspace).items()} == statuses_with

        # ---- without the declaration the same stored results give the status of the first pass
        set_declaration(workspace, None)
        run = lib.run_tool(tool, "amp", 60, "--headless", "--workers", "2")
        assert run.returncode == 0, run.stdout[-3000:]
        details = details_of(workspace)
        assert str(details[gate]["detection_status"]) == "detected" and details[gate]["simulation_pass"] == 1
        assert "Second Pass" not in summary_of(workspace)
        assert {i: s for i, s in statuses_with.items() if i != gate} == {i: str(r["detection_status"]) for i, r in details.items() if i != gate}

        # ---- selection by cause of an unknown: the solver "abandons" the first simulation of another defect
        victim = next(i for i, r in details.items() if str(r["type"]) == "short" and r["instance_name"] == "amp.R1")
        victim_status = statuses_with[victim]
        stored = json.loads((first_dir / f"{victim}.json").read_text())
        stored["simulation_result"] = ABORTED_LOG
        (first_dir / f"{victim}.json").write_text(json.dumps(stored))
        set_declaration(workspace, dict(by_model, unknown_causes=["simulator"], timeout_s=45))
        run = lib.run_tool(tool, "amp", 60, "--headless", "--workers", "2")
        assert run.returncode == 0, run.stdout[-3000:]
        # The counters of the first pass tell the abandoned simulation apart
        assert f"({len(details)} simulated, 1 of them without all the compared measurements, 0 time-outs, 0 simulator crashes, 0 not simulated)" in run.stdout
        assert "(1 by defect model, 1 without a result in the first pass)" in run.stdout
        # The result already stored for the second pass is reused: only the new defect is simulated
        assert "2 defects: 1 stored results reused, 1 to simulate" in run.stdout
        details = details_of(workspace)
        record = details[victim]
        assert (record["simulation_pass"], record["second_pass_reason"], record["first_pass_status"]) == (2, "unknown:simulator", "unknown (simulator)")
        assert str(record["detection_status"]) == victim_status and record["unknown_cause"] is None
        assert str(details[gate]["detection_status"]) == "undetected"
        assert result_names(second_dir) == {gate, victim, "golden_report"}
        assert json.loads((second_dir / f"{victim}.json").read_text())["timeout_s"] == 45
        summary = summary_of(workspace)
        assert "Second Pass Selection : 1 by defect model (open_gate_model: 1); 1 because their first simulation gave no result (cause simulator: 1)" in summary, summary
        assert f"without a result in the first pass: 1 {victim_status}" in summary
        assert "time-out 45 s (1 results), 60 s (1 results)" in summary
        # Without the second pass that defect is an unknown with its cause
        set_declaration(workspace, None)
        assert lib.run_tool(tool, "amp", 60, "--headless").returncode == 0
        record = details_of(workspace)[victim]
        assert str(record["detection_status"]) == "unknown" and record["unknown_cause"] == "simulator"

        # ---- a selection that shrinks leaves a result of the second pass unused, which is not an error
        set_declaration(workspace, by_model)
        run = lib.run_tool(tool, "amp", 60, "--headless")
        assert run.returncode == 0, run.stdout[-3000:]
        details = details_of(workspace)
        assert details[victim]["simulation_pass"] == 1 and str(details[victim]["detection_status"]) == "unknown"
        assert details[gate]["simulation_pass"] == 2

        # ---- another second entry point: the stored second pass is not reused, the first pass is not touched
        before = {p.name: p.stat().st_mtime_ns for p in first_dir.glob("*.json")}
        (workspace / "top_second_pass.hsp").write_text(AMP_TOP_SECOND.replace(".measure", ".options reltol=1e-4\n.measure"))
        run = lib.run_tool(tool, "amp", 60, "--headless")
        assert run.returncode == 1, run.stdout[-3000:]
        assert "file changed: top_second_pass.hsp" in run.stdout
        assert "Run again with --restart-second-pass" in run.stdout and "Run again with --restart " not in run.stdout
        run = lib.run_tool(tool, "amp", 60, "--headless", "--restart-second-pass")
        assert run.returncode == 0, run.stdout[-3000:]
        assert "--restart-second-pass: the previous results have been moved to" in run.stdout
        assert len(list(workspace.glob(f"{second_pass.RESULTS_DIR_NAME}_archived_*"))) == 1
        assert not list(workspace.glob("simulation_results_archived_*"))
        assert {p.name: p.stat().st_mtime_ns for p in first_dir.glob("*.json")} == before
        assert result_names(second_dir) == {gate, "golden_report"}
        summary = summary_of(workspace)
        assert 'only in top.hsp: ".options rshunt=1e9". only in top_second_pass.hsp: ".options reltol=1e-4"' in summary, summary
        # --restart starts both passes again
        run = lib.run_tool(tool, "amp", 60, "--headless", "--restart")
        assert run.returncode == 0, run.stdout[-3000:]
        assert len(list(workspace.glob("simulation_results_archived_*"))) == 1
        assert len(list(workspace.glob(f"{second_pass.RESULTS_DIR_NAME}_archived_*"))) == 2
        assert str(details_of(workspace)[gate]["detection_status"]) == "undetected"


def test_wrong_declaration_stops_before_simulating():
    with tempfile.TemporaryDirectory() as d:
        folder = Path(d)
        (folder / "top.hsp").write_text(AMP_TOP)
        (folder / "top2.hsp").write_text(AMP_TOP_SECOND)
        good = {"entry_point": "top2.hsp", "reason": REASON, "defect_models": ["open_gate_model"]}

        def declare(**changes):
            data = {k: v for k, v in dict(good, **changes).items() if v is not ...}
            return SecondPassConfig.from_manifest({"second_pass": data}, folder, folder / "top.hsp")

        assert SecondPassConfig.from_manifest({}, folder, folder / "top.hsp") is None
        config = declare(unknown_causes=["simulator", "computer"], timeout_s=30)
        assert config.entry_point == folder / "top2.hsp" and config.timeout(10) == 30 and declare().timeout(10) == 10
        assert config.describe()["unknown_causes"] == ["simulator", "computer"]
        for changes, text in (({"entry_point": "missing.hsp"}, "not found"),
                              ({"entry_point": "top.hsp"}, "entry point of the first pass"),
                              ({"entry_point": ...}, "must name the entry point"),
                              ({"reason": "  "}, "'reason' must say why"),
                              ({"reason": ...}, "'reason' must say why"),
                              ({"defect_models": ...}, "selects no defect"),
                              ({"defect_models": "open_gate_model"}, "must be a list of names"),
                              ({"unknown_causes": ["solver"]}, "the causes of an unknown status are"),
                              ({"timeout_s": 0}, "positive number"),
                              ({"timeout_s": "60"}, "positive number"),
                              ({"models": ["x"]}, "unexpected keys ['models']")):
            try:
                declare(**changes)
            except SecondPassError as e:
                assert text in str(e), (changes, str(e))
            else:
                raise AssertionError(f"accepted: {changes}")
        try:
            SecondPassConfig.from_manifest({"second_pass": ["top2.hsp"]}, folder, folder / "top.hsp")
        except SecondPassError as e:
            assert "must be an object" in str(e)
        else:
            raise AssertionError("a list was accepted")

        # Through the command line: stopped before the defect universe, nothing simulated
        tool = lib.make_tool_copy(folder / "cli")
        workspace = write_amp(tool, {"entry_point": "top_second_pass.hsp", "defect_models": ["open_gate_model"]})
        run = lib.run_tool(tool, "amp", 60, "--headless")
        assert run.returncode == 1 and "Manifest key 'second_pass': 'reason' must say why" in run.stdout, run.stdout[-2000:]
        assert not (workspace / "simulation_results").exists() and "Traceback" not in run.stdout
        # --universe-only does not need the second entry point
        set_declaration(workspace, {"entry_point": "nowhere.hsp", "reason": REASON, "unknown_causes": ["simulator"]})
        run = lib.run_tool(tool, "amp", 60, "--universe-only")
        assert run.returncode == 0, run.stdout[-2000:]


def test_selection_and_differences():
    with tempfile.TemporaryDirectory() as d:
        folder = Path(d)
        bench = lib.Bench(folder / "amp", "amp", AMP_NETLIST, AMP_TOP, AMP_CMP_VARS)
        (bench.folder / "top2.hsp").write_text(AMP_TOP_SECOND)
        ids = lib.ids_of(bench.universe)
        models = {i: defect.get_info()["defect_record"]["model_name"] for i, defect in zip(ids, bench.universe)}
        gate = next(i for i, name in models.items() if name == "open_gate_model")
        plain = [i for i, name in models.items() if name != "open_gate_model"]
        outcomes = {plain[0]: {"status": "unknown", "cause": "simulator"}, plain[1]: {"status": "unknown", "cause": "computer"},
                    plain[2]: {"status": "unknown", "cause": "test"}, plain[3]: {"status": "not_attempted", "cause": None},
                    plain[4]: {"status": "detected", "cause": None}, gate: {"status": "unknown", "cause": "computer"}}

        def config(**keys):
            return SecondPassConfig.from_manifest({"second_pass": dict({"entry_point": "top2.hsp", "reason": REASON}, **keys)},
                                                  bench.folder, bench.entry_point)

        assert second_pass.select_defects(bench.universe, outcomes, config(defect_models=["open_gate_model"])) == {gate: "model:open_gate_model"}
        assert second_pass.select_defects(bench.universe, outcomes, config(unknown_causes=["simulator", "computer"])) == {
            plain[0]: "unknown:simulator", plain[1]: "unknown:computer", gate: "unknown:computer"}
        both = second_pass.select_defects(bench.universe, outcomes, config(defect_models=["open_gate_model"], unknown_causes=["test"]))
        assert both == {gate: "model:open_gate_model", plain[2]: "unknown:test"}
        assert second_pass.unused_models(bench.universe, config(defect_models=["open_gate_model", "open_gate"])) == ["open_gate"]

        # Differences between entry points: statements only, whatever the spacing and the comments
        assert second_pass.entry_point_differences(bench.entry_point, bench.folder / "top2.hsp") == {
            "only_first": [".options rshunt=1e9"], "only_second": []}
        (bench.folder / "top3.hsp").write_text(AMP_TOP.replace(".options rshunt=1e9", ".options   method=gear  rshunt=1e14\n* note"))
        assert second_pass.entry_point_differences(bench.entry_point, bench.folder / "top3.hsp") == {
            "only_first": [".options rshunt=1e9"], "only_second": [".options method=gear rshunt=1e14"]}

        # A director with a selection: only the selected defects are simulated and checked; the selection may grow and
        # shrink on the same stored results; a defect outside the universe is refused
        by_id = dict(zip(ids, bench.universe))
        results = folder / "selected_results"

        def run(selected_ids):
            director = bench.director(results_dir=results, selection=[by_id[i] for i in selected_ids], restart_option="--restart-second-pass")
            return director.run(bench.circuit, 60, "hspice")

        meta = run([gate, plain[0]])
        assert result_names(results) == {gate, plain[0], "golden_report"}
        assert meta["counts"]["defects"] == 2 and meta["counts"]["simulated"] == 2 and meta["counts"]["incomplete"] == 0
        assert meta["selection"] == {"defects": 2, "of": len(ids)}
        meta = run([gate, plain[0], plain[1]])
        assert meta["sessions"][-1]["reused"] == 2 and meta["sessions"][-1]["to_simulate"] == 1
        meta = run([plain[1]])
        assert meta["counts"]["defects"] == 1 and meta["sessions"][-1]["to_simulate"] == 0
        assert result_names(results) == {gate, plain[0], plain[1], "golden_report"}
        # A result that belongs to no defect of the universe is still refused, with the option of this folder
        (results / "D99999.json").write_text(json.dumps({"target": "D99999", "timeout_limit_exceeded": False, "simulation_result": ""}))
        try:
            run([gate])
        except IntegrityError as e:
            assert "D99999" in str(e) and "--restart-second-pass" in str(e)
        else:
            raise AssertionError("foreign result accepted")
        (results / "D99999.json").unlink()
        # The whole universe without selection, in its own folder, is not affected by any of this
        meta = bench.director().run(bench.circuit, 60, "hspice")
        assert meta["selection"] is None and meta["counts"]["defects"] == len(ids)


def test_each_pass_has_its_own_reference():
    # Stored results written by hand: the two defect-free simulations give different values, and a variable compared
    # with golden +/- tolerance must use the golden of the pass the result comes from
    with tempfile.TemporaryDirectory() as d:
        folder = Path(d)
        bench = lib.Bench(folder / "amp", "amp", AMP_NETLIST, AMP_TOP, AMP_CMP_VARS)
        (bench.folder / "top2.hsp").write_text(AMP_TOP_SECOND)
        ids = lib.ids_of(bench.universe)
        first, second, output = folder / "first", folder / "second", folder / "output"
        for path in (first, second, output):
            path.mkdir()

        def write(results_dir, target, value, name=None):
            log = f"v_out               =  {value:e} from=  5.0e-06 to=  2.0e-05" if value is not None else ABORTED_LOG
            (results_dir / f"{name or target}.json").write_text(json.dumps(
                {"target": target, "timeout_limit_exceeded": False, "simulation_result": log, "timeout_s": 60}))

        write(first, "golden simulation", 1.0, "golden_report")
        write(second, "golden simulation", 2.0, "golden_report")
        for identifier in ids:
            write(first, identifier, 1.0)
        a, b, c = ids[0], ids[1], ids[2]
        write(first, a, 2.0)            # detected in the first pass (golden 1.0)
        write(second, a, 2.0)           # same value, undetected against the golden of the second pass (2.0)
        write(first, b, None)           # no result in the first pass
        write(second, b, 1.0)           # 1.0 is the golden of the first pass: detected against that of the second
        write(second, c, None)          # undetected in the first pass, abandoned in the second: unknown

        def analyzer():
            return Analyzer(bench.universe, 5, AMP_CMP_VARS, first, None, bench.circuit_filename, bench.entry_point,
                            bench.netlists, output, llm_triage=False)

        an = analyzer()
        outcomes = an.first_pass_outcomes()
        assert outcomes[a] == {"status": "detected", "cause": None} and outcomes[b] == {"status": "unknown", "cause": "simulator"}
        assert outcomes[c] == {"status": "undetected", "cause": None} and len(outcomes) == len(ids)
        selection = {a: "model:x", b: "unknown:simulator", c: "model:x"}
        an.set_second_pass(second, selection, bench.folder / "top2.hsp", {"reason": REASON})
        an.analyze()

        def records_now():
            return {i: defect.get_info()["defect_record"] for i, defect in zip(ids, bench.universe)}

        records = records_now()
        assert [str(records[i]["detection_status"]) for i in (a, b, c)] == ["undetected", "detected", "unknown"]
        assert [records[i]["first_pass_status"] for i in (a, b, c)] == ["detected", "unknown (simulator)", "undetected"]
        assert records[c]["unknown_cause"] == "simulator" and records[b]["unknown_cause"] is None
        assert all(str(records[i]["detection_status"]) == "undetected" and records[i]["simulation_pass"] == 1 for i in ids[3:])
        info = an.get_analysis_info()["second_pass"]
        assert info["selected"] == 3 and info["by_reason"] == {"model:x": 2, "unknown:simulator": 1}
        assert info["transitions"] == {"model": {"detected -> undetected": 1, "undetected -> unknown": 1},
                                       "unknown": {"unknown (simulator) -> detected": 1}}
        assert info["result_timeouts"] == {"60": 3} and an.get_analysis_info()["result_timeouts"] == {"60": len(ids) - 3}
        # Without the second pass: the first results alone
        an = analyzer()
        an.analyze()
        records = records_now()
        assert [str(records[i]["detection_status"]) for i in (a, b, c)] == ["detected", "unknown", "undetected"]
        assert all(records[i]["simulation_pass"] == 1 and records[i]["first_pass_status"] is None for i in (a, b, c))
        assert "second_pass" not in an.get_analysis_info()
        # A selected defect without a result of the second pass, or a second golden without the compared variable,
        # stops the analysis: no status is taken from the first pass in silence
        (second / f"{c}.json").unlink()
        an = analyzer()
        an.set_second_pass(second, selection, bench.folder / "top2.hsp", {"reason": REASON})
        try:
            an.analyze()
        except Exception as e:
            assert f"no usable result of the second pass for @{c}" in str(e), str(e)
        else:
            raise AssertionError("missing result of the second pass accepted")
        write(second, "golden simulation", None, "golden_report")
        an = analyzer()
        an.set_second_pass(second, {a: "model:x"}, bench.folder / "top2.hsp", {"reason": REASON})
        try:
            an.analyze()
        except Exception as e:
            assert "golden report" in str(e), str(e)
        else:
            raise AssertionError("second golden without measurements accepted")


TESTS = [
    test_each_pass_has_its_own_reference,
    test_wrong_declaration_stops_before_simulating,
    test_selection_and_differences,
    test_second_pass_by_model_and_by_unknown_cause,
]

if __name__ == "__main__":
    lib.ngspice_library()
    for test in TESTS:
        test()
        print(f"{test.__name__}: ok")
    print("test_second_pass: OK")
