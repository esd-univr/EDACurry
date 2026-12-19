# @author: Christian Checchetti (chris22checchetti@gmail.com)

import json
import shutil
from pathlib import Path
import sys
import os

# Get EDACurry
edacurry_build_dir = Path(__file__).parent.parent.parent.resolve()/"build"
sys.path.append(str(edacurry_build_dir))
import edacurry

# argparse
import argparse

# Import modules
from src import Optimizer, DefectEngine, DependencyManager, CampaignDirector, Analyzer, CoverageReportBuilder, HierarchyUniquifier, dut_subckt_names
from src import build_coverage_details
from src import review
from src import second_pass
from src.campaign_director import CampaignError
from src.campaign_store import CampaignStore


# --restart archives the stored simulation results and nothing else. The triage files and the review file in the output
# folder stay where they are: they hold the work of people (labels, review decisions), which the tool must not throw
# away, but they were written for the defects of the campaign that is being replaced. Say what is there and what to do.
def explain_review_files_after_restart(output_dir):
    triage_dir = Path(output_dir)/"llm_triage"
    engineer, llm, llm_unbound = 0, 0, 0
    for path in sorted(triage_dir.glob("*.json")) if triage_dir.is_dir() else []:
        try:
            with open(path, "r", encoding="utf-8-sig") as f:
                data = json.load(f)
        except Exception:
            data = None
        if not isinstance(data, dict) or review.label_source(data) == "engineer":
            engineer += 1
        else:
            llm += 1
            llm_unbound += not data.get("defect_fingerprint")
    review_files = [name for name in (review.REVIEW_FILE_NAME, "llm_review.previous.csv") if (Path(output_dir)/name).exists()]
    if not (engineer or llm or review_files):
        return
    print(f"[EDACURRY2427] --restart leaves the review files of {output_dir} as they are: {engineer + llm} triage files in "
          f"llm_triage ({engineer} written by an engineer or unreadable, {llm} answers of the LLM)"
          f"{', ' + ' and '.join(review_files) if review_files else ''}.")
    print("[EDACURRY2427] They are bound to the defect ids of the campaign that produced them, and the ids are serial numbers "
          "that move when the defect universe changes (another netlist, another version of the tool). What to do:")
    if engineer:
        print("[EDACURRY2427]  - labels of an engineer: check each one against the new output/defect_universe_details.json. A label "
              "with \"instance_name\" (optionally \"defect_type\", \"terminals\") is ignored by the tool when its id now belongs "
              "to another defect; a label without it is applied to whatever defect has its id, and the tool only counts it in a warning.")
    if llm:
        print(f"[EDACURRY2427]  - answers of the LLM: those with a \"defect_fingerprint\" are ignored when their defect or its "
              f"status changed, and asked again if the LLM is enabled: nothing to do. {llm_unbound} have none (written by an "
              f"earlier version of the tool): delete them.")
    if review_files:
        print("[EDACURRY2427]  - decisions in llm_review.csv: each is applied only to the proposal with the same fingerprint (same "
              "defect, same text). The others are reported as not applied and their proposals wait for a new review: nothing to delete.")
    print("")


# Cleaning temporary dirs
def clean():
    print("[EDACURRY2427] Cleaning up temporary directories...")
    try:
        if os.path.exists(tmp_log_dir):
            shutil.rmtree(tmp_log_dir)
            print("[EDACURRY2427] tmp_logs directory removed")
        if os.path.exists(simulation_results):
            shutil.rmtree(simulation_results)
            print("[EDACURRY2427] simulation_results directory removed")
        if os.path.exists(second_pass_results):
            shutil.rmtree(second_pass_results)
            print(f"[EDACURRY2427] {second_pass.RESULTS_DIR_NAME} directory removed")
        if os.path.exists(ngspice_netlists_dir):
            shutil.rmtree(ngspice_netlists_dir)
            print("[EDACURRY2427] ngspice_netlists directory removed")
        print("\n")
    except Exception as e:
        print(f"[EDACURRY2427] Unable to remove temporary directory: {e}\n")



if __name__ == '__main__':
    parser = argparse.ArgumentParser(description="IEEE 2427 compliant tool to perform fault injection")
    parser.add_argument("-dut", "--dut", required=True, help="Name of the design under test on which to perform the analysis")
    parser.add_argument("-i", "--input", required=False, help="Entry point file for simulation (not needed with --universe-only)")
    parser.add_argument("-m", "--manifest", required=True, help="Json manifest file used to configure the system")
    parser.add_argument("-t", "--timeout", required=False, help="Timeout limit in seconds for each simulation (not needed with --universe-only)")
    parser.add_argument("--universe-only", action="store_true", help="Generate and save the Defect Universe Details only, without simulating")
    parser.add_argument("--headless", action="store_true", help="Run the campaign without the dashboard, with plain progress lines (automatic when the output is not a terminal)")
    parser.add_argument("--workers", type=int, default=None, help="Number of simulation processes (default: one per CPU core); each runs ngspice with one thread")
    parser.add_argument("--restart", action="store_true", help="Archive the stored simulation results under a time-stamped name and simulate the campaign from the beginning")
    parser.add_argument("--restart-second-pass", action="store_true", help="Archive the stored results of the second pass only (manifest key second_pass) and simulate its defects again; the results of the first pass are kept")
    parser.add_argument("--no-llm", action="store_true", help="Do not ask the LLM, whatever the manifest says (e.g. to run the analysis again and apply the review decisions)")
    args = parser.parse_args()
    if not args.universe_only and (args.input is None or args.timeout is None):
        parser.error("-i/--input and -t/--timeout are required unless --universe-only is given")

    # Check dependencies : ngspice
    ngspice_path = None
    if not args.universe_only:
        print("[EDACURRY2427] Checking ngspice dependency...")
        dependency_manager = DependencyManager()
        ngspice_path = dependency_manager.get_ngspice_path()
        print("[EDACURRY2427] Found ngspice\n")


    print("[EDACURRY2427] Initializing...")
    dut = args.dut
    entry_point = args.input
    manifest_data = None
    try:
        with Path(args.manifest).open('r', encoding='utf-8') as f:
            manifest_data = json.load(f)
    except FileNotFoundError as e:
        raise FileNotFoundError(f"Unable to load manifest file: {e}")
    if manifest_data is None:
        raise ValueError("Unable to extract manifest data")
    print("[EDACURRY2427] Manifest has been correctly processed\n")

    # Check netlist dialect
    dialect = None
    try:
        dialect = manifest_data["dialect"]
    except KeyError:
        raise ValueError("[EDACURRY2427] Unable to extract dialect details from manifest")
    if dialect is None:
        raise ValueError("[EDACURRY2427] Unable to extract dialect details from manifest")

    # A Spectre DUT is translated by EDACurry into an Eldo/HSPICE netlist (see below);
    # the testbench, simulated by ngspice, is written in SPICE syntax in any case.
    spectre_input = dialect.lower() == "spectre"

    # Retrieving test tolerance limits
    print("[EDACURRY2427] Retrieving tolerance limits to establish defect relevation...")
    tolerance_lim = None
    try:
        tolerance_lim = manifest_data["tolerance_limit"] # Expressed as a percentual
    except KeyError:
        raise ValueError("[EDACURRY2427] Unable to extract tolerance limit value from manifest")
    if tolerance_lim is None:
        raise ValueError("[EDACURRY2427] Unable to extract tolerance limit value from manifest")
    print(f"[EDACURRY2427] Tolerance limit set to ±{tolerance_lim}%\n")

    # Retrieving variables defined by test that have to be compared to verify defect detection
    cmp_vars = None
    try:
        cmp_vars = manifest_data["cmp_vars"]
    except KeyError:
        raise ValueError("[EDACURRY2427] Unable to extract test variables from manifest")
    if cmp_vars is None:
        raise ValueError("[EDACURRY2427] Unable to extract test variables from manifest")
    print("[EDACURRY2427] Variables in test to be compared:")
    for var in cmp_vars:
        print(f"> {var}")
    print("\n")

    # Retrieving llm api key. The LLM is optional: its manager is created by the analyzer only when triage is enabled
    # and some defect needs it, and only then the token is used. An analysis that finds every triage file in place
    # (e.g. a run that applies the review decisions) needs neither.
    llm_triage = bool(manifest_data.get("llm_triage", True)) and not args.no_llm
    github_token = manifest_data.get("github_token")
    if llm_triage and not github_token and not args.universe_only:
        print("[EDACURRY2427] WARNING: LLM triage is enabled but the manifest has no 'github_token': undetected and unknown "
              "defects without a triage file will not be sent to the LLM")
    print(f"[EDACURRY2427] LLM triage {'enabled' if llm_triage else 'disabled'}\n")

    # A potentially/structurally undetectable classification proposed by the LLM is applied only after a person has
    # confirmed it in output/llm_review.csv, unless the manifest asks otherwise; the Summary then declares it
    accept_unreviewed_llm = bool(manifest_data.get("accept_unreviewed_llm_classification", False))
    if accept_unreviewed_llm:
        print("[EDACURRY2427] WARNING: accept_unreviewed_llm_classification is true: classifications proposed by the LLM "
              "are applied without review\n")

    # Retrieving timeout
    timeout = None
    if not args.universe_only:
        try:
            timeout = int(args.timeout)
        except Exception as e:
            raise Exception(f"[EDACURRY2427] Unable to parse timeout value: {e}")
        if timeout is None:
            raise ValueError("[EDACURRY2427] Unable to parse timeout value")
        print(f"[EDACURRY2427] Simulation timeout set to {timeout} seconds\n")


    # Access DUT directory inside the workspace dir
    print("[EDACURRY2427] Retrieving DUT data...")
    workspace_dir = Path(__file__).parent.resolve()/"workspace"
    available_duts = os.listdir(workspace_dir)
    dut_dir = None
    for _dut in available_duts:
        if _dut == dut:
            dut_dir = Path(_dut)
            break
    if not dut_dir:
        raise ValueError("Unable to find the specified DUT in the workspace")
    content_dir = workspace_dir/dut_dir

    # Add temp dir for log files produced during the analysis
    print("[EDACURRY2427] Creating temporary directory for logs produced by divergent simulations...")
    tmp_log_dir = content_dir/"tmp_logs"
    os.makedirs(tmp_log_dir, exist_ok=True)
    print("[EDACURRY2427] Logs directory successfully created")

    content = os.listdir(content_dir)
    entry_point_filename = None
    raw_circuit_filename = f"tb_{dut}"
    found_circuit_filename = False
    found_entry_point_filename = False
    for element in content:
        if not entry_point_filename and element == entry_point:
            entry_point_filename = element
            found_entry_point_filename = True
        if element.split(".")[0] == raw_circuit_filename:
            raw_circuit_filename = element
            found_circuit_filename = True

    if not found_circuit_filename:
        raise ValueError(f"Unable to find the circuit file tb_{dut} in the workspace of the DUT")
    if not found_entry_point_filename and not args.universe_only:
        raise ValueError("Unable to find the specified entry point file for circuit analysis")
    print("[EDACURRY2427] Data retrieved\n")

    # Add full path to circuit filename
    circuit_filename = str(content_dir/raw_circuit_filename)
    if entry_point_filename:
        entry_point_filename = str(content_dir/entry_point_filename)

    # Second pass of the campaign, if the manifest declares one (see src/second_pass.py): checked here, before any
    # simulation, so that a mistake in its declaration does not come out at the end of the first pass
    second_pass_config = None
    if not args.universe_only:
        try:
            second_pass_config = second_pass.SecondPassConfig.from_manifest(manifest_data, content_dir, entry_point_filename)
        except CampaignError as e:
            print(f"\n{e}\n[EDACURRY2427] Operation aborted\n")
            sys.exit(1)
        if second_pass_config is not None:
            print(f"[EDACURRY2427] Second pass declared in the manifest: entry point {second_pass_config.entry_point.name}\n")

    output_dir = content_dir/"output"
    os.makedirs(output_dir, exist_ok=True)

    # Spectre DUT: EDACurry reads it and writes the equivalent Eldo/HSPICE netlist, on which the rest of the flow runs
    # unchanged. SPICE needs the device letter at the start of an instance name, so EDACurry writes e.g. I0 as XI0, as
    # Virtuoso does for HSPICE; the renames are saved next to the outputs. A master defined in a file that is not read
    # (a PDK cell) can be typed in the manifest: "spectre_device_types": {"nch_mac": "dev_subckt_instance"}.
    if spectre_input:
        print("[EDACURRY2427] Spectre netlist: translating it to Eldo/HSPICE with EDACurry...")
        spectre_circuit = edacurry.parse_spectre(circuit_filename)
        device_types = manifest_data.get("spectre_device_types", {})
        if device_types:
            def _set_device_types(obj):
                for child in getattr(obj, "content", []) or []:
                    if isinstance(child, edacurry.Component) and child.master in device_types:
                        child.device_type = getattr(edacurry.DeviceType, device_types[child.master])
                    _set_device_types(child)
            _set_device_types(spectre_circuit)
        translated_text, translation_warnings, renames = edacurry.write_report(spectre_circuit, "eldo")
        for warning in translation_warnings:
            print(warning)
        translated_filename = output_dir/f"translated_{Path(raw_circuit_filename).stem}.hsp"
        with open(translated_filename, "w") as f:
            f.write(translated_text)
        with open(output_dir/"spectre_renames.json", "w") as f:
            json.dump([{"spectre": a, "spice": b} for a, b in renames], f, indent=4)
        # Instance paths of the manifest follow the SPICE names.
        if manifest_data.get("dut_instance"):
            manifest_data["dut_instance"] = ".".join(s if s[:1] in ("x", "X") else "X" + s
                                                     for s in manifest_data["dut_instance"].split("."))
        circuit_filename = str(translated_filename)
        dialect = "hspice"
        print(f"[EDACURRY2427] Translated netlist written to {translated_filename} ({len(renames)} instances renamed)\n")

    # Hierarchical DUT: one copy of each subcircuit per instance below the DUT instance, so that every defect is
    # enumerated and injected in one instance only (see src/hierarchy.py). The tool then works on the uniquified
    # netlist; the entry point keeps including the original file name, which the campaign director replaces.
    instance_paths = {}
    dut_instance = manifest_data.get("dut_instance")
    if dut_instance:
        print(f"[EDACURRY2427] Hierarchical DUT: uniquifying the subcircuits instantiated below {dut_instance}...")
        uniquifier = HierarchyUniquifier(circuit_filename, dut_instance)
        # Named after the netlist actually read: the translated one for a Spectre input.
        uniquified_filename = output_dir/f"uniquified_{Path(circuit_filename).name}"
        dut_subckts, instance_paths = uniquifier.uniquify(uniquified_filename)
        uniquifier.write_map(output_dir/"hierarchy_map.json")
        manifest_data["dut_subckts"] = dut_subckts
        manifest_data["dut_instance_paths"] = instance_paths
        circuit_filename = str(uniquified_filename)
        print(f"[EDACURRY2427] {len(dut_subckts)} subcircuit instances; uniquified netlist written to {uniquified_filename}\n")

    # Load circuit as AST
    print("[EDACURRY2427] Loading circuit...")
    circuit = None
    try:
        circuit = edacurry.parse_eldo(circuit_filename)
    except ValueError as e:
        raise ValueError(f"Unable to parse circuit file: {e}")
    if circuit is None:
        raise ValueError("Unable to parse circuit file")
    # The parser stops silently at a construct it does not support (e.g. a '.hdl' line): check that every DUT
    # subcircuit has been read, instead of producing an incomplete defect universe
    parsed_subckts = {c.name for c in circuit.content if type(c).__name__ == "Subckt"}
    missing_subckts = sorted(dut_subckt_names(manifest_data) - parsed_subckts)
    if missing_subckts:
        raise ValueError(f"[EDACURRY2427] {len(missing_subckts)} DUT subcircuits not found in the parsed netlist "
                         f"(e.g. {missing_subckts[:3]}): the netlist may contain a construct that the parser does not support")
    print("[EDACURRY2427] Done\n")

    # Run optimizer to merge parallel equivalent components
    print("[EDACURRY2427] Running optimizer...")
    optimizer = Optimizer(circuit, circuit_filename, manifest_data)
    optimizer.optimize_merge()
    print("[EDACURRY2427] Done\n")

    # Defect universe generation
    print("[EDACURRY2427] Initializing defect universe...")
    defect_engine = DefectEngine(circuit, circuit_filename, manifest_data)
    print("[EDACURRY2427] Done\n")

    # Retrieving Defect universe. This step also collapses the opens of each two-terminal element (Recommendation
    # 3.1t, Rule 3.5a), so it comes before the Defect Universe Details are written: the saved details then carry the
    # collapsed defects with weight 0
    print("[EDACURRY2427] Retrieving defect universe...")
    defect_universe = defect_engine.generate_defect_universe()
    print("[EDACURRY2427] Done\n\n")

    print("[EDACURRY2427] Retrieving defect universe details...")
    defect_universe_details = defect_engine.get_universe_details()
    print("[EDACURRY2427] Done\n")

    # Saving defect universe details to output directory
    defect_universe_output = output_dir/"defect_universe_details.json"
    print(f"[EDACURRY2427] Writing {defect_universe_output}...")
    with open(defect_universe_output, "w") as f:
        json.dump(defect_universe_details, f, indent=4)
    # Rule 3.1f: every circuit element of the DUT, with or without defects. Both files are written here, after the
    # merge of parallel elements and the collapse of equivalent defects, so that they describe the universe that is
    # simulated; the analysis later adds the undetectable flags to the first one (Recommendation 3.1s).
    defect_universe_elements_output = output_dir/"defect_universe_elements.json"
    with open(defect_universe_elements_output, "w") as f:
        json.dump(defect_engine.get_element_details(), f, indent=4)
    print("[EDACURRY2427] Done\n")

    if args.universe_only:
        records = [r for recs in defect_universe_details.values() for r in recs]
        enumerated = [r for r in records if not r.get("No_2427_defect") and "defect_type" in r]
        by_type = {t: sum(1 for d in defect_universe if str(d.get_record().get_info()["type"]) == t) for t in ("short", "open", "parametric")}
        print(f"[EDACURRY2427] Defect universe: {len(enumerated)} enumerated defects, {len(defect_universe)} to simulate "
              f"({by_type['short']} shorts, {by_type['open']} opens, {by_type['parametric']} parametric), "
              f"{len(records) - len(enumerated)} elements excluded with a rationale\n")
        sys.exit(0)
    
    # Running simulation
    print("[EDACURRY2427] Creating temporary simulation results directory...")
    simulation_results = content_dir/"simulation_results"
    second_pass_results = content_dir/second_pass.RESULTS_DIR_NAME
    os.makedirs(simulation_results, exist_ok=True)
    print("[EDACURRY2427] Done\n")

    print("[EDACURRY2427] Creating directory for ngspice defected netlists...")
    ngspice_netlists_dir = content_dir/"ngspice_defected_netlists"
    os.makedirs(ngspice_netlists_dir, exist_ok=True)
    print("[EDACURRY2427] Done\n")

    # The campaign director runs the golden simulation and the defects, writes every result in simulation_results as soon
    # as it arrives, reuses the stored results of the same campaign only (signature in campaign_meta.json) and checks,
    # before the analysis, that every defect has exactly one result.
    campaign_director = CampaignDirector(defect_universe, ngspice_path, circuit_filename, ngspice_netlists_dir, raw_circuit_filename, entry_point_filename, tmp_log_dir,
                                         results_dir=simulation_results, cmp_vars=cmp_vars, workers=args.workers, headless=args.headless)
    print("[EDACURRY2427] Running golden simulation and defect simulations...")
    if args.restart:
        explain_review_files_after_restart(output_dir)
    try:
        campaign_director.run(circuit, timeout, dialect, restart=args.restart)
    except CampaignError as e:
        print(f"\n{e}\n[EDACURRY2427] Operation aborted: the stored simulation results have been kept\n")
        sys.exit(1)

    # Running analyzer
    print("[EDACURRY2427] Loading analyzer...")
    # Without a terminal (--headless, or output to a file) the LLM triage, like the campaign, runs without its dashboard
    analyzer = Analyzer(defect_universe, tolerance_lim, cmp_vars, simulation_results, github_token, circuit_filename, entry_point_filename, ngspice_netlists_dir, output_dir, llm_triage, manifest_data.get("test_limits"),
                        accept_unreviewed_llm_classification=accept_unreviewed_llm, instance_paths=instance_paths,
                        headless=campaign_director.headless)
    # Second pass: the defects that the manifest selects (by defect model, or because the first pass gave no result
    # for them) are simulated again with the second entry point, in a results folder of their own, and take their
    # status from there. The selection is computed from the results of the first pass at every run.
    if second_pass_config is not None:
        for name in second_pass.unused_models(defect_universe, second_pass_config):
            print(f"[EDACURRY2427] WARNING: second pass: no defect of the universe uses the defect model '{name}'")
        selection = second_pass.select_defects(defect_universe, analyzer.first_pass_outcomes(), second_pass_config)
        by_model = sum(1 for reason in selection.values() if reason.startswith("model:"))
        print(f"[EDACURRY2427] Second pass with {second_pass_config.entry_point.name}: {len(selection)} of {len(defect_universe)} defects "
              f"selected ({by_model} by defect model, {len(selection) - by_model} without a result in the first pass)")
        restart_second = args.restart or args.restart_second_pass
        if selection:
            os.makedirs(tmp_log_dir, exist_ok=True)
            selected_defects = [defect for defect in defect_universe if defect.get_info()["defect_record"]["id"] in selection]
            second_director = CampaignDirector(defect_universe, ngspice_path, circuit_filename, ngspice_netlists_dir, raw_circuit_filename,
                                               str(second_pass_config.entry_point), tmp_log_dir, results_dir=second_pass_results,
                                               cmp_vars=cmp_vars, workers=args.workers, headless=args.headless,
                                               selection=selected_defects, restart_option=second_pass.RESTART_OPTION)
            try:
                second_director.run(circuit, second_pass_config.timeout(timeout), dialect, restart=restart_second)
            except CampaignError as e:
                print(f"\n{e}\n[EDACURRY2427] Operation aborted: the stored simulation results have been kept\n")
                sys.exit(1)
        elif restart_second:
            # Nothing to simulate: the results of an earlier second pass are still moved aside, as asked
            archived = CampaignStore(second_pass_results, second_pass.RESTART_OPTION).archive()
            if archived is not None:
                print(f"[EDACURRY2427] The previous results of the second pass have been moved to {archived}")
        analyzer.set_second_pass(second_pass_results, selection, second_pass_config.entry_point, second_pass_config.describe())
        print("")

    # Besides the status of each defect, the analysis writes the potentially/structurally undetectable flags into the
    # Defect Universe Details saved above (Recommendation 3.1s) and brings output/llm_review.csv up to date
    analyzer.analyze()
    print("[EDACURRY2427] Done\n")

    # Saving detection information as a JSON file inside the output directory (defect coverage details)
    defect_coverage_output = output_dir/"defect_coverage_details.json"
    # Saving defect record using defect id as key. Besides the keys of the record, each entry says what the defect is
    # applied to (terminals, scope of an open, parameters) and, for a hierarchical DUT, the instance path besides the
    # name of the per-instance subcircuit copy
    defect_coverage_details = build_coverage_details(defect_universe, instance_paths)
    print(f"[EDACURRY2427] Writing {defect_coverage_output}...")
    with open(defect_coverage_output, "w") as f:
        json.dump(defect_coverage_details, f, indent=4)
    print("[EDACURRY2427] Done\n")


    # Generating final defect coverage report. Besides manifest and universe it gets the facts of the analysis (files
    # used, review file, proposals waiting) with the name of the netlist given by the user, which the Summary states
    # (Rule 3.7a), and the Defect Universe Details, which hold the justifications of the zero-weight defects (Rule 3.1m)
    analysis_info = analyzer.get_analysis_info()
    analysis_info["original_netlist_file"] = str(content_dir/raw_circuit_filename)
    # What the defect engine knows about the universe and the records do not say: DF_PDK and the process corners of
    # the parametric defects (Rule 3.2k), the elements that the tool cannot handle, the instances whose multiplier is
    # not a whole number, and the file with the element list of the Defect Universe Details (Rule 3.1f)
    analysis_info["parametric_setup"] = defect_engine.get_parametric_setup()
    analysis_info["unsupported_elements"] = defect_engine.get_unsupported_elements()
    analysis_info["unresolved_multipliers"] = defect_engine.get_unresolved_multipliers()
    analysis_info["element_list_file"] = str(defect_universe_elements_output)
    coverage_report_builder = CoverageReportBuilder(manifest_data, defect_universe, analysis_info, defect_universe_details)
    coverage_report_file = output_dir/"coverage_report.txt"
    print(f"[EDACURRY2427] Writing final coverage report into {coverage_report_file}...")
    try:
        with open(coverage_report_file, "w") as f:
            f.write(coverage_report_builder.build_coverage_report())
            print("[EDACURRY2427] Done\n")
    except Exception as e:
        print(f"[EDACURRY2427] An error occurred while writing the final coverage report: {e}\n")

    # What is left to a person: the proposals of the LLM that wait for a decision
    if analysis_info.get("pending_proposals"):
        print(f"[EDACURRY2427] {analysis_info['pending_proposals']} potentially/structurally undetectable classifications proposed by the LLM await review.")
        print(f"[EDACURRY2427] Open {analysis_info['review_file']}, write 'confirmed' or 'rejected' in the review_status column (and your name in 'reviewer'),")
        print("[EDACURRY2427] then run the tool again with the same arguments: the stored simulation results are reused and only the analysis is repeated.")
        if not campaign_director.headless:
            print("[EDACURRY2427] Answer N to the next question to keep those results.")
        print("")

    # Headless run: there is nobody to answer, and the temporary directories hold the campaign results
    if campaign_director.headless:
        sys.exit(0)

    choice = input("[EDACURRY2427] Do you like to remove all temporary files? [Y/N] ")
    stop = 0
    while not stop:
        if choice.lower() == "y" or choice.lower() == "yes":
            clean()
            stop = 1
        elif choice.lower() == "n" or choice.lower() == "no":
            stop = 1
        else:
            print(f"[EDACURRY2427] {choice} is not a valid option")
            choice = input("[EDACURRY2427] Do you like to remove all temporary files? [Y/N] ")
