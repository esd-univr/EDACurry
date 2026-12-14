# @author: Christian Checchetti (chris22checchetti@gmail.com)
# Analyzer aim is to analyze simulation reports and establish if a defect is detected or not according to the specified tolerance limit

from typing import List, Optional, Dict, Any
from .models import DefectModel
from .utility import DetectionStatus, TechnicalReason, PotentiallyUndetectabilityReason, StructuralUndetectabilityReason, REASONS_REQUIRING_EXPLANATION
from .injector import Injector
from .llm_manager import LlmManager
from pathlib import Path
import os
import re
import json
import csv
import io
import time
import shutil
import textwrap
import signal
import atexit
import threading
import multiprocessing as mp
import requests
import sys
from textual.app import App, ComposeResult
from textual.containers import Grid
from textual.widgets import Header, Footer, RichLog


class WorkerStdoutStream:
    # Custom stream replacing sys.stdout to redirect worker print() outputs to the assigned Textual slot
    def __init__(self, slot_id: int, log_queue: mp.Queue):
        self._slot_id = slot_id
        self._log_queue = log_queue
        self._buffer = ""

    def write(self, text: str):
        if not text:
            return
        self._buffer += text
        while "\n" in self._buffer:
            line, self._buffer = self._buffer.split("\n", 1)
            self._log_queue.put((self._slot_id, line.rstrip("\r")))

    def flush(self):
        if self._buffer:
            self._log_queue.put((self._slot_id, self._buffer.rstrip("\r")))
            self._buffer = ""


class TriageDashboard(App):
    # Textual dashboard mirroring CampaignDirector style for parallel LLM triage
    CSS = """
    Grid {
        grid-size: 2;
        grid-gutter: 1;
        padding: 1;
    }
    RichLog {
        border: round cyan;
        height: 100%;
    }
    """

    def __init__(self, workers_count: int, log_queue: mp.Queue):
        super().__init__()
        self._workers_count = workers_count
        self._log_queue = log_queue
        self._logs = {}
        # Function returning the current status text, read by the UI thread
        self.progress_text = None

    def compose(self) -> ComposeResult:
        yield Header(show_clock=True)
        with Grid():
            for i in range(self._workers_count):
                log_widget = RichLog(highlight=True, markup=False, wrap=True)
                log_widget.border_title = f"LLM Worker #{i}"
                self._logs[i] = log_widget
                yield log_widget
        yield Footer()

    def on_mount(self) -> None:
        self.set_interval(0.05, self._drain_queue)

    def _drain_queue(self) -> None:
        while not self._log_queue.empty():
            try:
                slot_id, message = self._log_queue.get_nowait()
                if slot_id in self._logs:
                    if message == "__CLEAR__":
                        self._logs[slot_id].clear()
                    else:
                        self._logs[slot_id].write(message)
            except Exception:
                break
        # The title is updated here, on the Textual thread, every 50 ms: Textual is not thread-safe, so the triage thread must not change it directly
        if self.progress_text is not None:
            text = self.progress_text()
            if text != self.title:
                self.title = text


def _execute_triage_worker(
        slot_id: int,
        log_queue: mp.Queue,
        target: str,
        defect_info: dict,
        golden_simulation: str,
        defect_simulation: str,
        circuit_netlist_content: str,
        entry_point_content: str,
        triage_output_dir: str | Path,
        llama_server_url: str,
        detection_status: str = "undetected",
        fixed_category: Optional[str] = None,
        fingerprint: Optional[dict] = None,
        measurements: str = "",
        description: str = ""
    ) -> None:
    # Redirect worker stdout and stderr to the dedicated Textual UI panel
    stream = WorkerStdoutStream(slot_id, log_queue)
    sys.stdout = stream
    sys.stderr = stream

    #log_queue.put((slot_id, "__CLEAR__"))
    defect_id = defect_info["defect_record"]["id"]
    print(f"[Analyzer::llm_triage] Starting diagnostic workflow for defect @{defect_id}...\n")

    try:
        # Prompt indications against IEEE 2427:
        #  - for "unknown" the category is NOT chosen by the LLM: it is fixed by the Analyzer from the run (Rec. 3.3m) and the LLM only explains it;
        #  - "potentially/structurally undetectable" only with one of the reasons listed by Rules 3.4d/3.4e
        #  - the model must not invent node voltages that don't appear in the logs
        system_content = """You are an expert in analog IC design, SPICE simulation engines (ngspice), and the IEEE Std 2427-2025 defect modeling standard.
            Your role is to explain why an injected circuit defect was not detected by the testbench, or why its simulation produced no result, and to PROPOSE a classification that will be reviewed by a human engineer.

            STRICT INSTRUCTIONS:
            1. Output Format:
                - Output EXCLUSIVELY a single valid JSON object.
                - Do NOT wrap in markdown code blocks (no ```json or ```).
                - Do NOT output any introductory text, explanation, or conversational closing.
                - Text Encoding: Use raw plain ASCII text only. NEVER use LaTeX math mode, subscripts, superscripts, backslashes, or Unicode formatting for variable/node names (e.g., always write "v_bg_val" or "xi79.net011").

            2. Defects with detection status "unknown" (the simulation produced no result):
                - The cause has ALREADY been determined by the tool from the run and is given as FIXED_CATEGORY. Copy it verbatim into "category". Do not change it.
                - simulator_issue = convergence failure, singular matrix, timestep too small; computer_issue = wall-clock timeout, memory exhaustion, killed process; test_issue = the measurement (.MEAS) produced no value.
                - Set "undetectability_category" to null and explain the cause in "technical_reason".

            3. Defects with detection status "undetected" (simulation completed, every measured value inside the test limits). Choose exactly ONE category:
                - "within_tolerance": the DEFAULT. The defect is simply not detected by the current test. Use it whenever the defect could be detected by ANY allowed stimulus or measurement, including operating modes or time windows already present in the testbench stimulus but not measured (e.g. a power-down phase).
                - "potentially_undetectable": only with one of these reasons (IEEE 2427 Rule 3.4d), written verbatim in "undetectability_category":
                    OPEN_IN_PARALLEL (open in one of N identical elements in parallel, indistinguishable from process variation)
                    SHORT_IN_SERIES (short in one of N identical elements in series, indistinguishable from process variation)
                    TEST_ACCESS (detection is prevented by the impact of test access - the impact MUST be stated)
                    REDUNDANCY (defect in circuitry that is redundant to improve yield)
                    OTHER (the explanation MUST be stated)
                - "structurally_undetectable": only if NO allowed test could ever detect the defect, with one of these reasons (IEEE 2427 Rule 3.4e), written verbatim in "undetectability_category":
                    REDUNDANCY (defect in circuitry that is redundant to improve yield)
                    UNUSED_OUTPUT (open to an unused output)
                    TIE_INPUT_SHORT (short across a resistor that ties an input to a rail)
                    EQUAL_POTENTIAL_SHORT (short between two nodes that are logically prevented from having differing voltages)
                    DISALLOWED_STIMULUS (could only be detected by a stimulus that is not allowed - state WHICH stimulus and WHY it is not allowed)
                    OTHER (the explanation MUST be stated)
                - A device being OFF during the measurement window is NOT by itself a reason for "structurally_undetectable": if another allowed operating mode would expose the defect, the category is "within_tolerance".
                - Resistors, capacitors and diodes cannot be "cut off": never use that argument for them.

            4. Evidence:
                - Base your analysis only on the netlist, the testbench and the logs provided. If node voltages or currents are not printed in the logs, do NOT invent them: say that they are not available and lower "confidence".
                - Numbers: use ONLY the values given in "TEST LIMITS AND MEASURED VALUES" and in "DEFECT METADATA" (e.g. "defective_value", "typical_value", "weight", "multiplier"). Never estimate or recompute percentages, limits or parameter deviations.
                - "multiplier" (M) > 1 means M devices in parallel; an injected open disconnects the terminal of ALL of them, so it is never an open "in one of N in parallel".
                - "DEFECT DESCRIPTION" is generated by the tool and is authoritative: rely on it to know what was injected. For an open, "node_terminals" lists the same node twice: it is an open on ONE terminal, NOT a short and NOT a node connected to itself.

            5. Remediation Constraints:
                - Do NOT suggest SPICE solver options tuning (gmin stepping, itl1, itl4, reltol, abstol, timestep reduction) for completed simulations.
                - Propose concrete, allowed test improvements: an additional .MEAS in an existing time window or operating mode, supply-current (IDDQ, quiescent supply current) monitoring, probing an internal node, or tighter limits."""

        # Prompt user content: providing Circuit Topology, Top Entry Point, Defect Metadata, Golden Run & Defect Run
        user_content = f"""Compare and diagnose the following analog circuit defect run.

            --- DETECTION STATUS (determined by the tool) ---
            STATUS: {detection_status}
            FIXED_CATEGORY: {fixed_category if fixed_category else "none (choose according to rule 3)"}

            --- TEST LIMITS AND MEASURED VALUES (computed by the tool: do not recompute or invent them) ---
            {measurements if measurements else "not available"}

            --- SIMULATOR ENTRY POINT (TOP-LEVEL TESTBENCH) ---
            {entry_point_content}

            --- CIRCUIT NETLIST TOPOLOGY ---
            {circuit_netlist_content}

            --- DEFECT DESCRIPTION (generated by the tool, authoritative) ---
            {description if description else "not available"}

            --- DEFECT METADATA (IEEE STD 2427) ---
            {json.dumps(defect_info, indent=2, ensure_ascii=False)}

            --- NOMINAL GOLDEN SIMULATION LOG ---
            {golden_simulation}

            --- DEFECTIVE SIMULATION LOG ---
            {defect_simulation}

            --- DIAGNOSTIC WORKFLOW ---
            1. Identify the affected element and its role in the circuit; check the stimulus (including control signals like disable/enable) over the WHOLE simulation, not only during the .MEAS window.
            2. Using only the available evidence, decide whether the defect could be exposed by an allowed stimulus or measurement.
            3. Select the category according to the system rules.

            --- REQUIRED JSON OUTPUT SCHEMA ---
            {{
                "defect_id": "{defect_id}",
                "diagnosis_type": "unknown_triage" | "undetected_analysis",
                "circuit_state_analysis": "<Brief deduction based only on available evidence; state explicitly what is not available>",
                "category": "simulator_issue" | "computer_issue" | "test_issue" | "within_tolerance" | "potentially_undetectable" | "structurally_undetectable",
                "undetectability_category": null | "<one of the reasons listed in rule 3, verbatim>",
                "category_explanation": "<required for TEST_ACCESS, DISALLOWED_STIMULUS and OTHER, otherwise empty>",
                "confidence": "low" | "medium" | "high",
                "technical_reason": "<Concise physical breakdown explaining why simulation halted or why output metric remained within tolerance>",
                "suggested_remediation": "<Actionable circuit or testbench remediation adhering to system prompt rules>"
            }}"""

        triage_prompt = f"""<|im_start|>system
                {system_content}<|im_end|>
                <|im_start|>user
                {user_content}<|im_end|>
                <|im_start|>assistant
                """


        print(f"[Analyzer::llm_triage] Sending prompt for defect @{defect_id} to llama-server {llama_server_url}...")

        payload = {
            "prompt": triage_prompt,
            "n_predict": 2048,
            "temperature": 0.0,
            "stream": False,
            "stop": ["<|im_end|>", "<|endoftext|>"]
        }

        res = requests.post(llama_server_url, json=payload, timeout=300)
        res.raise_for_status()

        response_raw = res.json().get("content", "")
        print(f"[Analyzer::llm_triage] Response received for defect @{defect_id}.")

        # Strip accidental Markdown code blocks if emitted
        cleaned_res = response_raw.strip()
        if cleaned_res.startswith("```json"):
            cleaned_res = cleaned_res[7:]
        elif cleaned_res.startswith("```"):
            cleaned_res = cleaned_res[3:]
        if cleaned_res.endswith("```"):
            cleaned_res = cleaned_res[:-3]
        cleaned_res = cleaned_res.strip()

        parsed_json = None
        try:
            parsed_json = json.loads(cleaned_res)
            # For "unknown" the category fixed by the tool always wins over the LLM's (Rec. 3.3m)
            if fixed_category:
                parsed_json["category"] = fixed_category
                parsed_json["undetectability_category"] = None
            # Fields for review and for recognizing the defect if the IDs change between universes
            parsed_json["detection_status"] = detection_status
            parsed_json["fingerprint"] = fingerprint
            parsed_json["review_status"] = "unreviewed"      # the engineer sets it to "confirmed" or "rejected"
            print(f"[Analyzer::llm_triage] Successfully parsed JSON diagnosis for @{defect_id}:\n")
            triage_output = json.dumps(parsed_json, indent=4, ensure_ascii=False)
            print(triage_output, "\n")

            # Save triage output into triage output folder
            filename = f"{triage_output_dir}/triage@{defect_id}.json"
            print(f"[Analyzer::execute_triage_worker] Writing {filename}...")
            try:
                with open(filename, "w", encoding="utf-8") as f:
                    f.write(triage_output)
                print(f"[Analyzer::execute_triage_worker] Done\n\n\n")

            except Exception as e:
                print(f"[Analyzer::execute_triage_worker] Unable to write {filename}: {e}\n")

        except Exception as e:
            print(f"[Analyzer::llm_triage] Warning: JSON parsing failed for @{defect_id}: {e}\n")

    except Exception as e:
        print(f"[Analyzer::llm_triage] Error during triage execution for @{defect_id}: {e}\n")


class Analyzer:
    _defect_universe_dict: dict[str, DefectModel]
    _tolerance_limit: float
    _cmp_vars: List[str]
    _simulation_results_dir: Path | str
    _golden_report_file: Path | str
    _circuit_path: str | Path
    _entry_point_content: str
    _circuit_netlist_content: str
    _netlist_dir: str | Path
    _triage_output_dir: Path | str
    _llm_manager: LlmManager
    _pool: Optional[mp.Pool]
    _manager: Optional[mp.Manager]
    _dashboard_app: Optional[TriageDashboard]

    def __init__(self, defect_universe, tolerance_limit, cmp_vars, simulation_results_dir, github_token, circuit_path,
                 entry_point_path, netlist_dir, output_dir, accept_unreviewed_llm_classification : bool = False,
                 test_limits : Optional[dict] = None):
        if defect_universe is None:
            raise ValueError("[Analyzer] Initialization error: no defect universe has been provided")
        self._defect_universe_dict = {
            defect.get_info()["defect_record"]["id"]: defect for defect in defect_universe
        }
        if tolerance_limit is None:
            raise ValueError("[Analyzer] Initialization error: no tolerance limit has been provided")
        self._tolerance_limit = tolerance_limit
        if cmp_vars is None:
            raise ValueError("[Analyzer] Initialization error: no variables has been provided for comparison between defect-free netlist and defected ones")
        self._cmp_vars = cmp_vars
        if simulation_results_dir is None:
            raise ValueError("[Analyzer] Initialization error: no simulation results directory has been provided")
        self._simulation_results_dir = Path(simulation_results_dir)
        self._golden_report_file = self._simulation_results_dir / "golden_report.json"

        if circuit_path is None:
            raise ValueError("[Analyzer] Initialization error: no circuit path has been provided")
        self._circuit_path = Path(circuit_path)
        with open(self._circuit_path, "r", encoding="utf-8", errors="ignore") as f:
            self._circuit_netlist_content = f.read()

        if entry_point_path is None:
            raise ValueError("[Analyzer] Initialization error: no entry point path has been provided")
        with open(entry_point_path, "r", encoding="utf-8", errors="ignore") as f:
            self._entry_point_content = f.read()

        if netlist_dir is None:
            raise ValueError("[Analyzer] Initialization error: Missing netlist_dir directory")
        self._netlist_dir = Path(netlist_dir)

        if output_dir is None:
            raise ValueError("[Analyzer] Initialization error: Missing output_dir directory")
        self._triage_output_dir = Path(output_dir)/"llm_triage"
        self._review_file = Path(output_dir)/"llm_review.csv"
        self._pending_review_count = 0
        print("[Analyzer] Creating llm triage output directory...")
        os.makedirs(self._triage_output_dir, exist_ok=True)
        print("[Analyzer] Done\n")

        # Initialize LLM manager
        self._llm_manager = LlmManager(github_token)

        self._pool = None
        self._manager = None
        self._dashboard_app = None
        # Triage requests actually finished (counted when they finish, not in submission order)
        self._done_count = 0
        self._done_lock = threading.Lock()

        # If False (default) the LLM's "potentially/structurally undetectable" classifications are applied only after review (review_status = "confirmed" in the triage file); until then they stay a proposal.
        # They remove weight from the denominator of the detectable coverage (Rule 3.4c) and Rules 3.4d/3.4e require a stated reason for each defect: an automatic, unverified classification must not change it.
        # To pass from the manifest: "accept_unreviewed_llm_classification".
        self._accept_unreviewed = bool(accept_unreviewed_llm_classification)

        # Optional absolute limits per variable, e.g. {"v_bg_off": {"lower": -0.05, "upper": 0.05}}.
        # A ±tolerance% relative to golden is meaningless for quantities with a nominal value close to 0 (output in power-down, leakage current). From the manifest: "test_limits".
        self._test_limits = test_limits or {}

    # Data identifying a defect independently of its ID (the IDs change when the universe changes)
    @staticmethod
    def _fingerprint(defect) -> dict:
        info = defect.get_info()
        rec = info["defect_record"]
        fingerprint = {
            "instance_name": rec.get("instance_name"),
            "type": str(rec.get("type")),
            "model_name": rec.get("model_name"),
            "node_terminals": list(rec.get("node_terminals") or [])
        }
        if info.get("terminal_index") is not None:
            fingerprint["terminal_index"] = info["terminal_index"]
        if info.get("terminals"):
            fingerprint["terminals"] = info["terminals"]
        if info.get("parameters"):
            fingerprint["parameters"] = [str(p["parameter_name"]) for p in info["parameters"]]
        return fingerprint

    # Reads the triage file only if it refers to this defect (same fingerprint)
    def _load_valid_triage(self, defect_id: str) -> Optional[dict]:
        path = Path(self._triage_output_dir) / f"triage@{defect_id}.json"
        if not path.exists() or defect_id not in self._defect_universe_dict:
            return None
        try:
            with open(path, "r", encoding="utf-8") as f:
                data = json.load(f)
        except Exception as e:
            print(f"[Analyzer::analyze] Warning: unable to read {path}: {e}")
            return None
        if data.get("fingerprint") != self._fingerprint(self._defect_universe_dict[defect_id]):
            return None
        return data

    def _extract_metric_value(self, log_content: str, var_name: str) -> Optional[float]:
        pattern = rf"{re.escape(var_name)}\s*(?:=|\s)\s*([+-]?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)"
        match = re.search(pattern, log_content)
        if match:
            return float(match.group(1))
        return None

    # Called by the pool (result-handler thread) as soon as a triage request ends, in any order. Only a counter: no UI call from this thread
    def _mark_done(self, *_):
        with self._done_lock:
            self._done_count += 1

    def _cleanup(self):
        if self._pool is not None:
            self._pool.terminate()
            self._pool.join()
        if self._manager is not None:
            self._manager.shutdown()

    def _signal_handler(self, signum, frame):
        print(f"\n[Analyzer] Interrupted by signal {signum}. Terminating processes...")
        self._cleanup()
        sys.exit(1)

    def _execute_triage_tasks(self, undetected_defects: list, workers_num: int, llama_server_url: str, log_queue: mp.Queue):
        try:
            total_items = len(undetected_defects)
            self._done_count = 0
            if self._dashboard_app:
                # The UI reads the counter on its own thread
                self._dashboard_app.progress_text = lambda: f"LLM Triage Status: {min(self._done_count, total_items)}/{total_items} processed"

            async_results = [
                (
                    target,
                    self._pool.apply_async(
                        _execute_triage_worker,
                        (
                            idx % workers_num,
                            log_queue,
                            target,
                            self._defect_universe_dict[target].get_info(),
                            golden_log,
                            defect_log,
                            self._circuit_netlist_content,
                            self._entry_point_content,
                            self._triage_output_dir,
                            llama_server_url,
                            status,
                            fixed_category,
                            self._fingerprint(self._defect_universe_dict[target]),
                            measurements,
                            self._describe_defect(self._defect_universe_dict[target])
                        ),
                        callback=self._mark_done,
                        error_callback=self._mark_done,
                    ),
                )
                for idx, (target, golden_log, defect_log, status, fixed_category, measurements) in enumerate(undetected_defects)
            ]

            # The loop only waits for every request and shows its errors: the progress is counted by the callbacks, so a slow request no longer holds the counter while the other workers go on
            for target, async_res in async_results:
                try:
                    async_res.get()
                except Exception as e:
                    log_queue.put((0, f"[Analyzer] An error occurred while analyzing {target}: {e}"))

        except Exception as e:
            # An exception in this thread shows in worker #0
            log_queue.put((0, f"[Analyzer] Triage aborted: {type(e).__name__}: {e}. Press Ctrl+C to exit"))
            raise

        finally:
            if self._dashboard_app:
                self._dashboard_app.call_from_thread(self._dashboard_app.exit)

    def _run_parallel_triage(self, undetected_defects: list, workers_num: int, llama_server_url: str) -> None:
        print(f"[Analyzer::analyze] Starting parallel triage across {workers_num} workers...")
        triage_reports = []

        atexit.register(self._cleanup)
        try:
            signal.signal(signal.SIGINT, self._signal_handler)
            signal.signal(signal.SIGTERM, self._signal_handler)
        except ValueError:
            pass

        ctx = mp.get_context("spawn")
        self._manager = ctx.Manager()
        log_queue = self._manager.Queue()

        self._pool = ctx.Pool(workers_num)

        self._dashboard_app = TriageDashboard(
            workers_count=workers_num,
            log_queue=log_queue
        )
        self._dashboard_app.title = f"LLM Triage Status: 0/{len(undetected_defects)} processed"

        triage_thread = threading.Thread(
            target=self._execute_triage_tasks,
            args=(undetected_defects, workers_num, llama_server_url, log_queue),
            daemon=True
        )
        triage_thread.start()

        # Start Textual UI (blocking on main thread)
        self._dashboard_app.run()

        triage_thread.join()

        self._pool.terminate()
        self._pool.join()
        self._manager.shutdown()

    # Text of the reason for the "unknown" status, determined from the run (Rec. 3.3m and its NOTE:
    # convergence failure = simulator, timeout = computer system, failed measurement = test)
    _UNKNOWN_REASON_TEXT = {
        TechnicalReason.COMPUTER_ISSUE: "The simulation was stopped by the wall-clock timeout: computer system problem (IEEE 2427 Rec. 3.3m)",
        TechnicalReason.SIMULATOR_ISSUE: "The simulation terminated with a simulator error: simulator problem (IEEE 2427 Rec. 3.3m)",
        TechnicalReason.TEST_ISSUE: "The simulation completed but the measurement produced no value: test problem (IEEE 2427 Rec. 3.3m)",
    }

    # Messages with which ngspice reports a solver failure without raising an exception, plus the message of the exit handler of SimulatorEngine ("FATAL ERROR: ngspice encountered an error ...")
    _SIMULATOR_FAILURE_PATTERN = re.compile(
        r"timestep too small|singular matrix|no convergence|iteration limit reached|gmin stepping failed|"
        r"source stepping failed|transient solution failed|doAnalyses:.*(?:aborted|failed)|"
        r"FATAL ERROR: ngspice encountered an error", re.IGNORECASE)

    # Values computed by the tool, passed to the LLM: prevent invented limits and percentages
    def _format_measurements(self, text_res: str, cmp_dict: dict, active_vars: list) -> str:
        lines = []
        for var in active_vars:
            measured = self._extract_metric_value(text_res, var)
            lines.append(f"{var}: golden = {cmp_dict[var]['value']:.6e}, pass limits = "
                         f"[{cmp_dict[var]['lower_limit']:.6e}, {cmp_dict[var]['upper_limit']:.6e}], "
                         f"defective run = {f'{measured:.6e}' if measured is not None else 'not available'}")
        return "\n    ".join(lines)

    # Deterministic consistency check between the reason of Rules 3.4d/3.4e and the defect actually injected.
    # Returns the reason for incompatibility, or None. Applied before review: the reviewer only sees plausible proposals
    def _inapplicable_reason(self, defect_id: str, sub_category) -> Optional[str]:
        rec = self._defect_universe_dict[defect_id].get_info()["defect_record"]
        dtype = str(rec.get("type"))
        element = rec.get("component_category")
        sub = str(sub_category or "").strip().upper().replace(" ", "_")
        if sub in ("OPEN_IN_PARALLEL", "OPEN IN ONE OF N IN PARALLEL"):
            # Rule 3.4d: "Open in one of N in parallel" presupposes an open in ONE of the N elements (Perm. 3.2s, 3.2v).
            # The tool injects the open on the terminal of the whole element (all M devices / merged elements)
            # and does not exercise 3.2s: the case does not apply to any defect of the universe.
            return "the injected open disconnects all parallel devices (no 1-of-N open is injected, Perm. 3.2s not exercised)"
        if sub == "SHORT_IN_SERIES":
            # Rule 3.4d with Perm. 3.2w (R, L, C) and 3.2x (MOS): only for a short across one of N elements in series
            if dtype != "short" or element not in ("resistor", "capacitor", "inductor", "mosfet"):
                return f"'short in one of N in series' does not apply to a {dtype} defect on a {element} (Perm. 3.2w/3.2x)"
        if sub in ("EQUAL_POTENTIAL_SHORT", "TIE_INPUT_SHORT") and dtype != "short":
            return f"{sub} applies only to short defects (Rule 3.4e), not to a {dtype} defect"
        if sub == "TIE_INPUT_SHORT" and element != "resistor":
            return "a short across a tie resistor requires a resistor (Rule 3.4e)"
        if sub == "UNUSED_OUTPUT" and dtype != "open":
            return f"'open to an unused output' applies only to open defects (Rule 3.4e), not to a {dtype} defect"
        return None


    # Readable description of the injected defect, generated by the tool (not by the LLM)
    _TERMINAL_LABELS = {"D": "drain", "G": "gate", "S": "source", "B": "bulk", "C": "collector", "E": "emitter",
                        "A": "anode", "K": "cathode", "1": "terminal 1", "2": "terminal 2"}

    @staticmethod
    def _ohm(value: float) -> str:
        for factor, prefix in ((1e12, "T"), (1e9, "G"), (1e6, "M"), (1e3, "k")):
            if abs(value) >= factor:
                return f"{value / factor:g} {prefix}Ohm"
        return f"{value:g} Ohm"

    def _describe_defect(self, defect) -> str:
        info = defect.get_info()
        rec = info["defect_record"]
        instance, element = rec.get("instance_name"), rec.get("component_category")
        dtype, model = str(rec.get("type")), rec.get("model_name")
        nodes = list(rec.get("node_terminals") or [])
        m = str(rec.get("multiplier") or "1")
        parallel = "" if m in ("1", "1.0") else f" M = {m}: {m} devices in parallel, the defect affects all of them."
        collapsed = f" This defect represents {rec['collapsed']} equivalent defects (collapsed)." if rec.get("collapsed") else ""
        if dtype == "short":
            across = f" across terminals {info['terminals']}" if info.get("terminals") else ""
            return (f"Short ({self._ohm(info.get('r', 100))} resistor) between nodes {nodes[0]} and {nodes[1]} of {instance} ({element})"
                    f"{across}.{parallel}{collapsed}")
        if dtype == "open" and model == "open_gate_model":
            return (f"Gate open of {instance} ({element}): the gate is disconnected from node {nodes[1] if len(nodes) > 1 else '?'} "
                    f"and left floating, biased at (Vd+Vs)/2 through very high resistances (open_gate_model).{parallel}")
        if dtype == "open":
            term = info.get("terminal")
            label = self._TERMINAL_LABELS.get(str(term), f"terminal {term}") if term is not None else "one terminal"
            return (f"Open ({self._ohm(info.get('r', 1e9))}) on the {label} of {instance} ({element}): only that terminal is disconnected "
                    f"from node {nodes[0] if nodes else '?'}; the node and its other connections remain intact.{parallel}{collapsed}")
        if dtype == "parametric":
            changes = ", ".join(f"{p['parameter_name']} {float(p['typical_value']):.4g} -> {float(p['defective_value']):.4g}"
                                for p in info.get("parameters", []))
            return (f"Parametric defect ({info.get('performance')}) on {instance} ({element}), DF_PDK = {info.get('df_pdk')}: "
                    f"{changes}. No node is opened or shorted.{parallel}")
        return f"{dtype} defect ({model}) on {instance} ({element})"

    # File for the human review of the "potentially/structurally undetectable" proposals: one row per pending proposal, review_status column to fill in ("confirmed" or "rejected"). It is read at the next run.
    _REVIEW_COLUMNS = ["defect_id", "instance", "defect_type", "element", "description", "proposed_category",
                       "proposed_reason", "category_explanation", "llm_technical_reason", "review_status", "reviewer_note"]

    # Reads the review file as saved by the editor in use. Excel, Numbers and LibreOffice can change the delimiter
    # (";" or ","), the encoding and the case or spacing of the column names
    def _read_review_rows(self) -> tuple:
        raw = self._review_file.read_bytes()
        text = None
        # UTF-16 only with its BOM (Excel "Unicode text"): without a BOM any even-length file would "decode" as UTF-16
        encodings = ("utf-16",) if raw[:2] in (b"\xff\xfe", b"\xfe\xff") else \
            ("utf-8-sig", "mac_roman", "cp1252") if sys.platform == "darwin" else ("utf-8-sig", "cp1252", "mac_roman")   # Excel for Mac saves non-UTF-8 CSV in Mac Roman
        for encoding in encodings:
            try:
                text = raw.decode(encoding)
                break
            except UnicodeDecodeError:
                continue
        lines = text.splitlines()
        header = lines[0] if lines else ""
        delimiter = max((";", ",", "\t"), key=header.count)
        reader = csv.DictReader(io.StringIO(text, newline=""), delimiter=delimiter)
        fields = [(f or "").strip().lower() for f in (reader.fieldnames or [])]
        rows = [{(k or "").strip().lower(): (v or "") for k, v in row.items()} for row in reader]
        return fields, rows

    def _sync_review_file(self):
        if not self._review_file.exists():
            return
        try:
            fields, rows = self._read_review_rows()
        except Exception as e:
            print(f"[Analyzer::analyze] Warning: unable to read {self._review_file}: {e}. Reviews not applied")
            return
        if "defect_id" not in fields or "review_status" not in fields:
            print(f"[Analyzer::analyze] Warning: {self._review_file} has no 'defect_id' / 'review_status' columns "
                  f"(columns found: {fields}). Reviews not applied")
            return
        applied, invalid = 0, []
        for row in rows:
            defect_id = row.get("defect_id", "").strip()
            decision = row.get("review_status", "").strip().lower()
            if not defect_id or not decision:
                continue
            if decision not in ("confirmed", "rejected"):
                invalid.append(f"{defect_id} ('{decision}')")
                continue
            data = self._load_valid_triage(defect_id)
            if data is None:
                print(f"[Analyzer::analyze] Warning: review of {defect_id} ignored: no valid triage file for this defect")
                continue
            data["review_status"] = decision
            data["reviewer_note"] = row.get("reviewer_note", "").strip()
            with open(Path(self._triage_output_dir) / f"triage@{defect_id}.json", "w", encoding="utf-8") as out:
                json.dump(data, out, indent=4, ensure_ascii=False)
            applied += 1
        # Always reported, also when nothing is applied: before, a file read wrongly gave no message at all
        print(f"[Analyzer::analyze] {self._review_file.name}: {applied} reviews applied, "
              f"{len(rows) - applied - len(invalid)} rows without a decision")
        if invalid:
            print(f"[Analyzer::analyze] Warning: review_status not recognized (use 'confirmed' or 'rejected'): {', '.join(invalid)}")

    def _write_review_file(self, rows: list):
        # The file edited by the reviewer is kept as llm_review.previous.csv before it is rewritten or removed:
        # if something is not applied, the decisions are not lost
        if self._review_file.exists():
            shutil.copyfile(self._review_file, self._review_file.with_name(self._review_file.stem + ".previous.csv"))
        if not rows:
            if self._review_file.exists():
                self._review_file.unlink()          # its content has already been saved in the triage files
            return
        with open(self._review_file, "w", encoding="utf-8-sig", newline="") as f:     # utf-8-sig: opens correctly in Excel
            writer = csv.DictWriter(f, fieldnames=self._REVIEW_COLUMNS, delimiter=";")
            writer.writeheader()
            writer.writerows(rows)

    # Summary for the main: number of proposals to review and file to edit
    def get_review_summary(self):
        return self._pending_review_count, self._review_file

    # True if the reason of Rules 3.4d/3.4e requires a stated impact/reason/explanation
    @staticmethod
    def _requires_explanation(category, sub_category) -> bool:
        try:
            if category == TechnicalReason.POTENTIALLY_UNDETECTABLE.value:
                return PotentiallyUndetectabilityReason.from_str(sub_category) in REASONS_REQUIRING_EXPLANATION
            if category == TechnicalReason.STRUCTURALLY_UNDETECTABLE.value:
                return StructuralUndetectabilityReason.from_str(sub_category) in REASONS_REQUIRING_EXPLANATION
        except ValueError:
            pass
        return False

    def analyze(self):
        print("[Analyzer::analyze] Analyzing JSON files...")

        # (target, golden_log, defect_log, detection_status, fixed_category, measurements)
        triage_queue = []

        simulation_files = [f for f in os.listdir(self._simulation_results_dir) if f.endswith(".json") and f != "golden_report.json"]

        cmp_dict = {var: {"value": None} for var in self._cmp_vars}

        try:
            with open(self._golden_report_file, "r", encoding="utf-8") as gs_file:
                gs_file_content = gs_file.read()
        except Exception as e:
            raise Exception(f"[Analyzer::analyze] Unable to access golden report file: {e}")

        for var in self._cmp_vars:
            extracted_val = self._extract_metric_value(gs_file_content, var)
            if extracted_val is not None:
                cmp_dict[var]["value"] = extracted_val
                if var in self._test_limits:
                    # absolute limits declared in the manifest
                    cmp_dict[var]["lower_limit"] = float(self._test_limits[var]["lower"])
                    cmp_dict[var]["upper_limit"] = float(self._test_limits[var]["upper"])
                    if not (cmp_dict[var]["lower_limit"] <= extracted_val <= cmp_dict[var]["upper_limit"]):
                        raise Exception(f"[Analyzer::analyze] FATAL ERROR: the golden value of '{var}' ({extracted_val}) is outside the limits declared in test_limits: the defect-free circuit would fail the test")
                    continue
                delta = abs(extracted_val) * (self._tolerance_limit / 100.0)
                if delta == 0.0:
                    delta = 1e-12

                cmp_dict[var]["lower_limit"] = extracted_val - delta
                cmp_dict[var]["upper_limit"] = extracted_val + delta
            else:
                print(f"[Analyzer::analyze] Warning: metric '{var}' was not found in nominal golden simulation output and has been ignored")

        # Without any reference metric every defect would end up "undetected" without warning
        active_vars = [v for v in self._cmp_vars if cmp_dict[v]["value"] is not None]
        if not active_vars:
            raise Exception("[Analyzer::analyze] FATAL ERROR: none of the metrics in cmp_vars was found in the golden simulation. Without test limits the detection status cannot be determined (Rule 3.3a)")

        for simulation_file in simulation_files:
            file_path = self._simulation_results_dir / simulation_file
            with open(file_path, "r", encoding="utf-8") as f:
                content = json.load(f)
            text_res = content.get("simulation_result", "") or ""
            target_defect = content["target"]
            if target_defect not in self._defect_universe_dict:
                print(f"[Analyzer::analyze] Warning: {simulation_file} refers to {target_defect}, which is not in the current defect universe. Ignored")
                continue
            record = self._defect_universe_dict[target_defect].get_record()

            # Simulation never attempted (due to injection failure): the status stays "unsimulated" (Rule 3.3f, Note 1)
            if content.get("simulation_attempted") is False:
                record.set_technical_reason(f"Simulation not attempted: {content.get('error', 'unknown error')}")
                continue

            fixed_reason = None
            if content.get("timeout_limit_exceeded", False):
                fixed_reason = TechnicalReason.COMPUTER_ISSUE
            elif content.get("simulation_error", False) or text_res.startswith("[SIMULATION ERROR]"):
                if re.search(r"time\s*-?\s*out|timed\s+out", text_res, re.IGNORECASE):
                    fixed_reason = TechnicalReason.COMPUTER_ISSUE
                else:
                    fixed_reason = TechnicalReason.SIMULATOR_ISSUE
            else:
                is_detected = False
                missing_vars = []
                for var in active_vars:
                    f_value = self._extract_metric_value(text_res, var)
                    if f_value is None:
                        missing_vars.append(var)
                    elif f_value < cmp_dict[var]["lower_limit"] or f_value > cmp_dict[var]["upper_limit"]:
                        is_detected = True
                        break

                if is_detected:
                    record.set_detection_status(DetectionStatus.DETECTED)
                    continue
                if missing_vars:
                    # ngspice does not raise an exception on convergence failures: "run" ends, the .measure has no value and the log contains the solver error
                    if self._SIMULATOR_FAILURE_PATTERN.search(text_res):
                        fixed_reason = TechnicalReason.SIMULATOR_ISSUE
                    else:
                        fixed_reason = TechnicalReason.TEST_ISSUE

            if fixed_reason is not None:
                # The reason of the "unknown" is deterministic: it is not delegated to the LLM
                record.set_detection_status(DetectionStatus.UNKNOWN)
                record.set_undetectability_reason(fixed_reason.value)
                record.set_technical_reason(self._UNKNOWN_REASON_TEXT[fixed_reason])
                triage_queue.append((target_defect, gs_file_content, text_res, DetectionStatus.UNKNOWN.value, fixed_reason.value, self._format_measurements(text_res, cmp_dict, active_vars)))
            else:
                record.set_detection_status(DetectionStatus.UNDETECTED)
                triage_queue.append((target_defect, gs_file_content, text_res, DetectionStatus.UNDETECTED.value, None, self._format_measurements(text_res, cmp_dict, active_vars)))

        # A defect is skipped only if a triage file exists and it refers to the same defect (fingerprint).
        # The timeouts (computer_issue) are not sent to the LLM to save time: the cause is certain and the log, interrupted, contains nothing to diagnose
        to_be_processed = [d for d in triage_queue if d[4] != TechnicalReason.COMPUTER_ISSUE.value and self._load_valid_triage(d[0]) is None]

        # Start parallel LLM triage on undetected / unknown runs
        if len(to_be_processed) > 0:
            print(
                f"[Analyzer::analyze] Found {len(to_be_processed)} undetected/unknown defects. Preparing parallel triage...")
            self._llm_manager.start_llama_server()
            workers_num = self._llm_manager.get_parallel_workers()
            server_url = "http://127.0.0.1:11434/completion"

            try:
                self._run_parallel_triage(to_be_processed, workers_num, server_url)
            finally:
                self._llm_manager.stop_llama_server()

        # Reviews made in the CSV file of the previous run
        self._sync_review_file()

        failed_triage = 0
        proposals_pending = 0
        auto_rejected = 0
        review_rows = []
        for target, _, _, status, fixed_category, _ in triage_queue:
            if fixed_category == TechnicalReason.COMPUTER_ISSUE.value:
                continue           # Reason and explanation already set. Triage not needed
            data = self._load_valid_triage(target)
            if data is None:
                failed_triage += 1
                continue
            record = self._defect_universe_dict[target].get_record()
            record.set_suggested_remediation(data.get("suggested_remediation"))
            llm_reason = data.get("technical_reason") or ""
            review = str(data.get("review_status", "unreviewed")).lower()
            if data.get("reviewer_note"):
                llm_reason = f"{llm_reason} [Reviewer note: {data['reviewer_note']}]".strip()
            # The text below comes from the LLM: marked in the record together with the review state
            record.set_llm_provenance(True, review)

            if status == DetectionStatus.UNKNOWN.value:
                # the reason stays the fixed one; the LLM only provides the explanation
                record.set_technical_reason(f"{self._UNKNOWN_REASON_TEXT[TechnicalReason(fixed_category)]}. LLM diagnosis: {llm_reason}")
                continue

            category = data.get("category")
            sub_category = data.get("undetectability_category")
            explanation = data.get("category_explanation") or ""
            # The engineer can supply (or replace) the explanation in reviewer_note
            reviewer_note = (data.get("reviewer_note") or "").strip()
            effective_explanation = explanation.strip() or reviewer_note

            # "undetected" = the simulation COMPLETED with every value inside the limits.
            # A simulator/computer/test category means the LLM described a failure that did not happen ("the simulation produced no result").
            # That text is not reviewed (only potentially/structurally proposals reach llm_review.csv) and would contradict, in the Coverage Details, the status determined by the tool (Rule 3.3f): it is replaced by the tool text.
            # Deterministic check on a fact known to the tool, not a judgement on the diagnosis
            if category in (TechnicalReason.SIMULATOR_ISSUE.value, TechnicalReason.COMPUTER_ISSUE.value, TechnicalReason.TEST_ISSUE.value):
                auto_rejected += 1
                record.set_llm_provenance(False, "rejected_by_tool")
                record.set_undetectability_reason(TechnicalReason.WITHIN_TOLERANCE.value)
                record.set_technical_reason(f"Simulation completed and every measured value is inside the pass limits. LLM diagnosis discarded by the tool: it reported a simulation failure (category '{category}') that did not occur")
                record.set_suggested_remediation(None)
                continue

            if category in (TechnicalReason.POTENTIALLY_UNDETECTABLE.value, TechnicalReason.STRUCTURALLY_UNDETECTABLE.value) and review != "rejected":
                # Reason incompatible with the injected defect is discarded automatically, even if "confirmed"
                problem = self._inapplicable_reason(target, sub_category)
                if problem:
                    auto_rejected += 1
                    record.set_llm_provenance(True, "rejected_by_tool")
                    record.set_undetectability_reason(TechnicalReason.WITHIN_TOLERANCE.value)
                    record.set_technical_reason(f"[LLM proposal rejected by the tool: {category} / {sub_category}: {problem}] {llm_reason}".strip())
                    continue
                # Rules 3.4d/3.4e: for TEST_ACCESS, DISALLOWED_STIMULUS and OTHER the impact/reason/explanation "shall be stated".
                # The decision stays with the engineer, but a confirmation without it is not applied (the record would not be compliant): the proposal goes back to the review file
                missing_explanation = self._requires_explanation(category, sub_category) and not effective_explanation
                if missing_explanation and (review == "confirmed" or self._accept_unreviewed):
                    print(f"[Analyzer::analyze] Warning: {target}: '{sub_category}' requires a stated explanation (Rules 3.4d/3.4e): "
                          f"classification not applied, write it in reviewer_note")
                if (review == "confirmed" or self._accept_unreviewed) and not missing_explanation:
                    try:
                        if review != "confirmed":
                            record.set_llm_provenance(True, "accepted_without_review")      # manifest flag
                        record.set_undetectability_reason(category, sub_category)
                        record.set_category_explanation(effective_explanation)
                        record.set_technical_reason(f"{explanation} {llm_reason}".strip())
                        continue
                    except ValueError as e:
                        print(f"[Analyzer::analyze] Warning: {target}: classification not compliant with Rules 3.4d/3.4e ({e}); kept as a proposal")
                # unreviewed proposal: the defect stays "undetected", the proposal stays visible
                proposals_pending += 1
                record.set_llm_provenance(True, "unreviewed", f"{category} / {sub_category}")
                record.set_technical_reason(f"[LLM proposal not reviewed: {category} / {sub_category}] {explanation} {llm_reason}".strip())
                rec_info = self._defect_universe_dict[target].get_info()["defect_record"]
                review_rows.append({
                    "defect_id": target,
                    "instance": rec_info.get("instance_name"),
                    "defect_type": str(rec_info.get("type")),
                    "element": rec_info.get("component_category"),
                    "description": self._describe_defect(self._defect_universe_dict[target]),
                    "proposed_category": category,
                    "proposed_reason": sub_category,
                    # The reviewer sees right away that the explanation is required and missing
                    "category_explanation": explanation if not missing_explanation else
                        "MISSING - required by Rules 3.4d/3.4e: write it in reviewer_note to confirm",
                    "llm_technical_reason": llm_reason,
                    "review_status": "",
                    "reviewer_note": "",
                })
            else:
                record.set_undetectability_reason(TechnicalReason.WITHIN_TOLERANCE.value)
                record.set_technical_reason(llm_reason)

        if failed_triage:
            print(f"\n[Analyzer::analyze] Warning: LLM triage failed for {failed_triage} undetected/unknown defects\n")
        if auto_rejected:
            print(f"[Analyzer::analyze] {auto_rejected} LLM classifications discarded because incompatible with the injected defect (Rules 3.4d/3.4e)")
        # Review file: only the proposals still pending
        self._pending_review_count = len(review_rows)
        self._write_review_file(review_rows)
        if proposals_pending:
            print(f"[Analyzer::analyze] {proposals_pending} 'potentially/structurally undetectable' proposals await review in {self._review_file}")

        print("[Analyzer::analyze] Analysis concluded")
