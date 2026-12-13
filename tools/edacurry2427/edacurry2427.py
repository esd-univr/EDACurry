# @author: Christian Checchetti (chris22checchetti@gmail.com)

import json
import hashlib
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
from src import Optimizer, DefectEngine, DependencyManager, CampaignDirector, Analyzer, CoverageReportBuilder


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
        if os.path.exists(ngspice_netlists_dir):
            shutil.rmtree(ngspice_netlists_dir)
            print("[EDACURRY2427] ngspice_netlists directory removed")
        print("\n")
    except Exception as e:
        print(f"[EDACURRY2427] Unable to remove temporary directory: {e}\n")


def write_json(path, data):
    with open(path, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=4, ensure_ascii=False, default=str)


# Signature of what determines the simulation results: universe, injected netlist, testbench, models, timeout and dialect.
# If it changes, the results saved in simulation_results refer to other defects.
def campaign_signature(universe_details, files, timeout, dialect):
    digest = hashlib.sha256()
    digest.update(json.dumps(universe_details, sort_keys=True, default=str, ensure_ascii=False).encode("utf-8"))
    for file in files:
        p = Path(file)
        digest.update(str(p.name).encode("utf-8"))
        digest.update(p.read_bytes() if p.exists() else b"<missing>")
    digest.update(f"{timeout}|{dialect}".encode("utf-8"))
    return digest.hexdigest()


# IDs that already have a result file in simulation_results
def simulated_ids(results_dir):
    return {f[:-5] for f in os.listdir(results_dir) if f.endswith(".json") and f != "golden_report.json"}



if __name__ == '__main__':
    parser = argparse.ArgumentParser(description="IEEE 2427 compliant tool to perform fault injection")
    parser.add_argument("-dut", "--dut", required=True, help="Name of the design under test on which to perform the analysis")
    parser.add_argument("-i", "--input", required=True, help="Entry point file for simulation")
    parser.add_argument("-m", "--manifest", required=True, help="Json manifest file used to configure the system")
    parser.add_argument("-t", "--timeout", required=True, help="Timeout limit in seconds for each simulation")
    args = parser.parse_args()

    # Check dependencies : ngspice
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

    # The DUT on the command line selects the folder, the one in the manifest selects the circuitry to analyze:
    # if they differ, the universe would be built on another subckt (Rule 3.1c: application circuitry).
    manifest_dut = manifest_data.get("dut")
    manifest_duts = {manifest_dut} if isinstance(manifest_dut, str) else set(manifest_dut or [])
    if manifest_duts and dut not in manifest_duts:
        raise ValueError(f"[EDACURRY2427] DUT '{dut}' on the command line differs from the manifest one ({manifest_dut})")

    # Check netlist dialect
    dialect = None
    try:
        dialect = manifest_data["dialect"]
    except KeyError:
        raise ValueError("[EDACURRY2427] Unable to extract dialect details from manifest")
    if dialect is None:
        raise ValueError("[EDACURRY2427] Unable to extract dialect details from manifest")

    # Check for Spectre dialect
    if dialect.lower() == "spectre":
        print("[EDACURRY2427] Spectre dialect is not supported\n")
        exit(1)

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

    # Retrieving llm api key
    github_token = None
    try:
        github_token = manifest_data["github_token"]
    except KeyError:
        raise ValueError("[EDACURRY2427] Unable to get GitHub token from manifest")
    if github_token is None:
        raise ValueError("[EDACURRY2427] Unable to get GitHub token from manifest")
    print("[EDACURRY2427] GitHub token retrieved\n")

    # Retrieving timeout
    timeout = None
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
        raise ValueError(f"Unable to find the circuit netlist {raw_circuit_filename}.* in {content_dir}")
    if not found_entry_point_filename:
        raise ValueError("Unable to find the specified entry point file for circuit analysis")
    print("[EDACURRY2427] Data retrieved\n")

    # Add full path to circuit filename
    circuit_filename = str(content_dir/raw_circuit_filename)
    entry_point_filename = str(content_dir/entry_point_filename)

    # Rule 3.7a: the Summary must identify the test. If the manifest does not declare it, the files actually used are reported
    manifest_data.setdefault("testbench", f"{Path(entry_point_filename).name} + {raw_circuit_filename}")

    # Load circuit as AST
    print("[EDACURRY2427] Loading circuit...")
    circuit = None
    try:
        circuit = edacurry.parse_eldo(circuit_filename)
    except ValueError as e:
        raise ValueError(f"Unable to parse circuit file: {e}")
    if circuit is None:
        raise ValueError("Unable to parse circuit file")
    print("[EDACURRY2427] Done\n")

    # Run optimizer to merge parallel equivalent components
    print("[EDACURRY2427] Running optimizer...")
    optimizer = Optimizer(circuit, circuit_filename, manifest_data)
    optimizer.optimize_merge()
    # If the merge combined parallel elements, the universe is built on the merged circuit (M = N): the
    #      defects must be injected into that netlist (Perm. 3.1x, Rule 3.1l)
    injection_netlist = optimizer.get_optimized_filename() or circuit_filename
    if injection_netlist != circuit_filename:
        print(f"[EDACURRY2427] Defects will be injected into the optimized netlist {injection_netlist}")
    print("[EDACURRY2427] Done\n")

    # Defect universe generation
    print("[EDACURRY2427] Initializing defect universe...")
    defect_engine = DefectEngine(circuit, circuit_filename, manifest_data)
    print("[EDACURRY2427] Done\n")
    print("[EDACURRY2427] Retrieving defect universe details...")
    defect_universe_details = defect_engine.get_universe_details()
    print("[EDACURRY2427] Done\n")

    output_dir = content_dir/"output"
    os.makedirs(output_dir, exist_ok=True)

    # Retrieving Defect universe
    print("[EDACURRY2427] Retrieving defect universe...")
    defect_universe = defect_engine.generate_defect_universe()
    defect_universe_details = defect_engine.get_universe_details()
    print("[EDACURRY2427] Done\n\n")

    # Saving defect universe details to output directory after collapsing
    defect_universe_output = output_dir/"defect_universe_details.json"
    print(f"[EDACURRY2427] Writing {defect_universe_output}...")
    write_json(defect_universe_output, defect_universe_details)
    # Rule 3.1f: description of each circuit element (nodes per terminal with their type, element type, No_2427_defect), including the excluded ones and the ones without defects
    defect_elements_output = output_dir/"defect_universe_elements.json"
    print(f"[EDACURRY2427] Writing {defect_elements_output}...")
    write_json(defect_elements_output, defect_engine.get_element_details())
    print("[EDACURRY2427] Done\n")
    
    # Running simulation
    print("[EDACURRY2427] Creating temporary simulation results directory...")
    simulation_results = content_dir/"simulation_results"
    os.makedirs(simulation_results, exist_ok=True)
    print("[EDACURRY2427] Done\n")

    print("[EDACURRY2427] Creating directory for ngspice defected netlists...")
    ngspice_netlists_dir = content_dir/"ngspice_defected_netlists"
    os.makedirs(ngspice_netlists_dir, exist_ok=True)
    print("[EDACURRY2427] Done\n")

    # Results saved by previous runs are reused ONLY if they refer to the same universe, netlist and testbench. The triage files are removed together with the results.
    model_files = [content_dir / m for m in (manifest_data.get("process_model", {}) or {}).get("model_files", [])]
    signature = campaign_signature(defect_universe_details, [injection_netlist, entry_point_filename, *model_files], timeout, dialect)
    signature_file = simulation_results / "campaign.signature"
    previous_signature = signature_file.read_text(encoding="utf-8").strip() if signature_file.exists() else None
    stored_results = [f for f in os.listdir(simulation_results) if f.endswith(".json")]
    if stored_results and previous_signature != signature:
        print("[EDACURRY2427] Stored simulation results refer to a different universe/netlist/testbench: they are discarded")
        for f in stored_results:
            os.remove(simulation_results / f)
        stale_triage = output_dir / "llm_triage"
        if stale_triage.exists():
            shutil.rmtree(stale_triage)
            print("[EDACURRY2427] Stale LLM triage files removed")
    signature_file.write_text(signature, encoding="utf-8")

    print("[EDACURRY2427] Running golden simulation on defect-free netlist...")
    golden_report_file = simulation_results/"golden_report.json"
    golden_director = CampaignDirector(defect_universe, ngspice_path, injection_netlist, ngspice_netlists_dir, raw_circuit_filename, entry_point_filename, tmp_log_dir)
    if not golden_report_file.exists():
        golden_report = golden_director.run_golden_simulation(circuit, timeout, dialect)
        write_json(golden_report_file, golden_report)
        print("[EDACURRY2427] Golden report retrieved and saved in JSON format\n")
    else:
        print("[EDACURRY2427] Golden report already generated\n")

    # Only the defects without a result are simulated: an interrupted campaign resumes where it stopped.
    print("[EDACURRY2427] Retrieving defect simulation reports...")
    universe_ids = {d.get_info()["defect_record"]["id"] for d in defect_universe}
    missing_defects = [d for d in defect_universe if d.get_info()["defect_record"]["id"] not in simulated_ids(simulation_results)]
    if missing_defects:
        print(f"[EDACURRY2427] {len(missing_defects)}/{len(defect_universe)} defects to simulate")
        campaign_director = CampaignDirector(missing_defects, ngspice_path, injection_netlist, ngspice_netlists_dir, raw_circuit_filename, entry_point_filename, tmp_log_dir)
        campaign_report = campaign_director.run_campaign(timeout, dialect)
        for cr in campaign_report:
            # the dict is saved whole: the keys simulation_error / simulation_attempted / error are needed by the Analyzer to tell undetected, unknown and unsimulated apart
            write_json(simulation_results / f"{cr['target']}.json", cr)
        print("[EDACURRY2427] Reports acquired. Simulation results have been saved in JSON format\n")
    else:
        print("[EDACURRY2427] Reports already generated\n")

    # Check data integrity
    print("[EDACURRY2427] Checking data integrity...")
    still_missing = sorted(universe_ids - simulated_ids(simulation_results))
    if not still_missing:
        print(f"[EDACURRY2427] {len(universe_ids)}/{len(universe_ids)} defect reports found. OK to proceed\n")
    else:
        print(f"[EDACURRY2427] ERROR: no result for {len(still_missing)} defects ({', '.join(still_missing[:20])}{', ...' if len(still_missing) > 20 else ''}). Run the tool again to resume the campaign. Operation aborted\n")
        sys.exit(1)

    # Running analyzer
    print("[EDACURRY2427] Loading analyzer...")
    analyzer = Analyzer(defect_universe, tolerance_lim, cmp_vars, simulation_results, github_token, injection_netlist, entry_point_filename, ngspice_netlists_dir, output_dir, accept_unreviewed_llm_classification=manifest_data.get("accept_unreviewed_llm_classification", False), test_limits=manifest_data.get("test_limits"))
    analyzer.analyze()
    print("[EDACURRY2427] Done\n")

    # Rec. 3.1s: The Defect Universe Details should indicate for each defect whether it is potentially or structurally undetectable.
    # The classification exists only after the analysis and the human review: the Defect Universe Details is updated and rewritten.
    records = {d.get_info()["defect_record"]["id"]: d.get_record().get_info() for d in defect_universe}
    for defects in defect_universe_details.values():
        for d in defects:
            if "defect_type" not in d:
                continue
            reason = records.get(d.get("defect_id"), {}).get("undetectability_reason")
            classified = reason in ("potentially_undetectable", "structurally_undetectable")
            d["potentially_undetectable"] = reason == "potentially_undetectable"
            d["structurally_undetectable"] = reason == "structurally_undetectable"
            d["undetectability_category"] = records[d["defect_id"]].get("undetectability_category") if classified else None
    print(f"[EDACURRY2427] Updating {defect_universe_output} with the undetectability classification (Rec. 3.1s)...")
    write_json(defect_universe_output, defect_universe_details)

    # Saving detection information as a JSON file inside the output directory (defect coverage details)
    defect_coverage_output = output_dir/"defect_coverage_details.json"
    # Saving defect record using defect id as key
    defect_coverage_details = {
        defect.get_info()["defect_record"]["id"] : defect.get_info()["defect_record"] for defect in defect_universe
    }
    print(f"[EDACURRY2427] Writing {defect_coverage_output}...")
    write_json(defect_coverage_output, defect_coverage_details)
    print("[EDACURRY2427] Done\n")


    # Generating final defect coverage report
    # Universe details: weight-0 justifications in the Summary (Rule 3.1m)
    coverage_report_builder = CoverageReportBuilder(manifest_data, defect_universe, universe_details=defect_universe_details)
    coverage_report_file = output_dir/"coverage_report.txt"
    print(f"[EDACURRY2427] Writing final coverage report into {coverage_report_file}...")
    try:
        with open(coverage_report_file, "w", encoding="utf-8") as f:
            f.write(coverage_report_builder.build_coverage_report())
            print("[EDACURRY2427] Done\n")
    except Exception as e:
        print(f"[EDACURRY2427] An error occurred while writing the final coverage report: {e}\n")

    # End-of-campaign notice: the LLM proposals awaiting review are pointed out right away, together with the file to fill in, before the next run (Rules 3.4c-3.4e: classifications that are not confirmed do not change the detectable coverage).
    pending_reviews, review_file = analyzer.get_review_summary()
    if pending_reviews:
        border = "!" * 65
        print(f"\n{border}")
        print(f"[EDACURRY2427] {pending_reviews} 'potentially/structurally undetectable' classifications proposed by the LLM")
        print("               await human review. Until they are reviewed, these defects are counted as")
        print("               undetected and are not excluded from the detectable coverage.")
        print(f"[EDACURRY2427] Review file: {review_file}")
        print("               Set review_status to 'confirmed' or 'rejected' (optional reviewer_note), then run")
        print("               the tool again: simulations and triage are reused and the report is regenerated.")
        print("               Answer N to the next question, otherwise the simulations must be run again.")
        print(f"{border}\n")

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
