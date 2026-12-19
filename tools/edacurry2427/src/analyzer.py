# @author: Christian Checchetti (chris22checchetti@gmail.com)
# Analyzer aim is to analyze simulation reports and establish if a defect is detected or not according to the specified tolerance limit

from typing import List, Optional, Dict, Any
from .models import DefectModel
from .utility import DetectionStatus
from .injector import Injector
from .llm_manager import LlmManager
from . import review
from pathlib import Path
import os
import re
import json
import time
import shutil
import textwrap
import signal
import atexit
import threading
import multiprocessing as mp
import requests
import sys
import collections
from .campaign_store import load_campaign_meta
from .second_pass import entry_point_differences

# The dashboard is optional: without Textual, or without a terminal, the triage runs with plain progress lines
try:
    from textual.app import App, ComposeResult
    from textual.containers import Grid
    from textual.widgets import Header, Footer, RichLog
except ImportError:
    App = None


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


if App is not None:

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

else:
    TriageDashboard = None


# ======================================================================================================================
# CAUSE OF AN UNKNOWN STATUS (Recommendation 3.3m)
# ======================================================================================================================

# Messages with which ngspice says that it gave up on an analysis. ngspice does not raise an error for them: "run"
# returns, the measurements are missing and the log holds the message. A warning alone (e.g. a singular matrix from
# which the solver recovers) is not in the list: only messages of an analysis that stopped.
_SIMULATOR_ABORT_PATTERNS = [
    r"time\s*-?\s*step too small",
    r"(?<!warning: )singular matrix",
    r"matrix is singular",
    r"no convergence",
    r"convergence (?:problem|failure)",
    r"iteration limit reached",
    r"gmin stepping failed",
    r"source stepping failed",
    r"(?:transient|dc)\s+(?:solution|analysis|op|operating\s+point)\s+failed",
    r"FATAL ERROR: ngspice",
    r"doAnalyses:",
    r"simulation\(s\) aborted",
]
_SIMULATOR_ABORT = re.compile("|".join(_SIMULATOR_ABORT_PATTERNS), re.IGNORECASE)
# The watchdog of SimulatorEngine and, in general, a job that ran out of time or was killed by the system
_TIMEOUT_PATTERN = re.compile(r"(\d+(?:\.\d+)?) seconds timeout exceeded|time\s*-?\s*out|timed\s+out", re.IGNORECASE)
# A result written in place of a log because the worker raised an error
_JOB_ERROR_PATTERN = re.compile(r"\[SIMULATION ERROR\]|\[DRIVER\] worker error", re.IGNORECASE)
# ngspice on a measurement that produced no value
_MEASURE_FAILED = re.compile(r"\.meas(?:ure)?\b[^\n]*\bfailed", re.IGNORECASE)


def _log_line(text: str, match) -> str:
    """The line of the log around a match, without the stream name that the engine puts in front, shortened."""
    start = text.rfind("\n", 0, match.start()) + 1
    end = text.find("\n", match.end())
    line = text[start:end if end >= 0 else len(text)].strip()
    line = re.sub(r"^(?:stderr|stdout)\s+", "", line)
    return line if len(line) <= 200 else line[:197] + "..."


def classify_unknown(content: dict, missing_vars: list) -> tuple:
    """Cause of an unknown status and the evidence for it, from a saved result: ("simulator" | "computer" | "test",
    detail). Follows the NOTE of Recommendation 3.3m and Annex C of IEEE Std 2427-2025: a solver that gives up
    (convergence, time step, singular matrix) is a simulator problem; a run stopped by the watchdog or a job that died
    without a log is a computer problem; a simulation that completed without one of the measurements is a test
    problem. 'content' is the saved result, 'missing_vars' the compared variables without a value in its log."""
    text = content.get("simulation_result") or ""
    if not isinstance(text, str):
        text = json.dumps(text)
    if content.get("timeout_limit_exceeded", False):
        seconds = re.search(r"(\d+(?:\.\d+)?) seconds timeout exceeded", text)
        return "computer", (f"simulation stopped by the watchdog after {seconds.group(1)} s" if seconds
                            else "simulation stopped by the watchdog (time-out)")
    abort = None
    for pattern in _SIMULATOR_ABORT_PATTERNS:      # in order: the first patterns say more than "aborted"
        abort = re.search(pattern, text, re.IGNORECASE)
        if abort:
            break
    job_error = _JOB_ERROR_PATTERN.search(text) or (re.search(r"\S", text) if content.get("simulation_error") else None)
    if job_error and not abort:
        # No log of the simulator: the job ended on an error of the tool or of the machine (Annex C.1.5)
        kind = "time-out" if _TIMEOUT_PATTERN.search(text) else "the simulation job ended without a result"
        return "computer", f"{kind}: {_log_line(text, job_error)}"
    if abort:
        return "simulator", f"simulator message: {_log_line(text, abort)}"
    if not text.strip():
        return "computer", "the saved result has no simulation log"
    failed = _MEASURE_FAILED.search(text)
    detail = f"simulation completed without a value for {', '.join(missing_vars) if missing_vars else 'a compared variable'}"
    if failed:
        detail += f" ({_log_line(text, failed)})"
    return "test", detail


# ======================================================================================================================
# LLM TRIAGE
# ======================================================================================================================

def build_triage_prompt(request: dict, golden_simulation: str, defect_simulation: str, circuit_netlist_content: str,
                        entry_point_content: str) -> str:
    """Prompt for one defect. The status, the cause of an unknown and the limits are facts computed by the tool and are
    given as such: the model explains them and, for an undetected defect, may propose a classification with a reason
    code of Rules 3.4d and 3.4e. 'request' is an entry of the triage queue (see Analyzer._triage_request)."""
    defect_info = request["defect_info"]
    defect_id = defect_info["defect_record"]["id"]
    status = request["status"]
    unknown_cause = request.get("unknown_cause")

    # Prompt structure: System instructions specifying role, constraints and output schema
    system_content = f"""You are an expert in analog IC design, SPICE simulation engines (ngspice), and the IEEE Std 2427-2025 defect modeling standard.
    A tool has simulated one injected circuit defect and has ALREADY decided its detection status from the measured values and the test limits.
    Your role is to explain that result and, for an undetected defect, to PROPOSE a classification that an engineer will review. You never change the status.

    STRICT INSTRUCTIONS:
    1. Output Format:
        - Output EXCLUSIVELY a single valid JSON object.
        - Do NOT wrap in markdown code blocks (no ```json or ```).
        - Do NOT output any introductory text, explanation, or conversational closing.
        - Text Encoding: Use raw plain ASCII text only. NEVER use LaTeX math mode, subscripts, superscripts, backslashes, or Unicode formatting for variable/node names (e.g., always write "v_bg_val" or "xi79.net011", never $v_{{bg\\_val}}$).

    2. Status "unknown" (the simulation was attempted and gave no result):
        - The tool has determined the cause from the run and gives it as FIXED_CAUSE: simulator (the solver gave up: convergence, timestep too small, singular matrix), computer (wall-clock timeout, killed or failed job) or test (the simulation completed but a .MEAS produced no value).
        - Set "category" to the matching value: "simulator_issue", "computer_issue" or "test_issue". Do not choose another one.
        - Set "reason_code" to null and explain in "technical_reason" what in the log shows the failure.

    3. Status "undetected" (the simulation completed and every measured value is inside its test limits). Choose exactly ONE category:
        - "within_tolerance": the DEFAULT. The effect of the defect on the monitored outputs stays inside the test limits, also when the test keeps the device inactive (e.g., power-down, sleep, reset, or clamp transistors during the active functional test). Use it whenever another allowed stimulus or measurement could detect the defect.
        - A category below, ONLY with one reason_code of its closed list, written exactly as listed:
{textwrap.indent(review.describe_reason_lists(), "          ")}
        - "structurally_undetectable" means that the structure of the circuit rules out every test for the defect. "potentially_undetectable" means that the defect is likely to escape every practical test.
        - A device that is off during the measurement window is NOT a reason by itself: if another allowed operating mode would expose the defect, the category is "within_tolerance".
        - Write in "category_explanation" the facts of THIS circuit that support the reason (which nodes, which elements, which access); it is mandatory where the list says REQUIRED.

    4. Evidence:
        - Use only the netlist, the testbench, the logs and the values under "TEST LIMITS AND MEASURED VALUES". Those limits and values are computed by the tool: do not recompute or change them.
        - If a node voltage or a current is not in the logs, say that it is not available. Do not invent it.

    5. Remediation Constraints:
        - For completed simulations where defect is undetected, DO NOT suggest SPICE solver options tuning (e.g., gmin stepping, itl1, itl4, reltol, abstol, or transient timestep reduction).
        - If "structurally_undetectable", no test change can detect the defect: write "None" and, if any, the design change that would make it detectable.
        - If "potentially_undetectable", propose the test access or measurement that could detect the defect, if any.
        - If "within_tolerance", propose tighter limits, test stimuli that exercise an inactive state (e.g., toggling power-down/disable pins), IDDQ / quiescent current monitoring, or probing internal bias nodes."""

    fixed_cause = unknown_cause if status == "unknown" else "none (the status is not unknown)"
    if status == "unknown" and request.get("unknown_detail"):
        fixed_cause += f" - evidence found by the tool: {request['unknown_detail']}"

    # Prompt user content: status and values decided by the tool, Circuit Topology, Top Entry Point, Defect Metadata, Golden Run & Defect Run
    user_content = f"""Explain the following analog circuit defect run.

    --- DETECTION STATUS (decided by the tool) ---
    STATUS: {status}
    FIXED_CAUSE: {fixed_cause}

    --- TEST LIMITS AND MEASURED VALUES (computed by the tool) ---
    {request.get("measurements") or "not available"}

    --- SIMULATOR ENTRY POINT (TOP-LEVEL TESTBENCH) ---
    {entry_point_content}

    --- CIRCUIT NETLIST TOPOLOGY ---
    {circuit_netlist_content}

    --- DEFECT METADATA (IEEE STD 2427) ---
    {json.dumps(defect_info, indent=2, default=str)}

    --- NOMINAL GOLDEN SIMULATION LOG ---
    {golden_simulation}

    --- DEFECTIVE SIMULATION LOG ---
    {defect_simulation}

    --- DIAGNOSTIC WORKFLOW ---
    1. Trace the affected device's terminal voltages during the .MEAS measurement window (check gate, drain, source, and control signals like disable/enable).
    2. Determine if the instance is actively conducting or cut off / disabled.
    3. Select the category according to the system instructions for the given STATUS.

    --- REQUIRED JSON OUTPUT SCHEMA ---
    {{
        "defect_id": "{defect_id}",
        "circuit_state_analysis": "<Brief deduction: verify terminal voltages/currents during the .MEAS window and confirm if instance is conducting or cut off/inactive>",
        "category": "simulator_issue" | "computer_issue" | "test_issue" | "structurally_undetectable" | "potentially_undetectable" | "within_tolerance",
        "reason_code": null | "<one code of the list of the chosen category>",
        "category_explanation": "<facts of this circuit that support the reason_code; empty for the other categories>",
        "technical_reason": "<Concise physical breakdown explaining why simulation halted or why the defect was not detected>",
        "suggested_remediation": "<Actionable circuit or testbench remediation adhering to system prompt rules>"
    }}"""

    return f"""<|im_start|>system
        {system_content}<|im_end|>
        <|im_start|>user
        {user_content}<|im_end|>
        <|im_start|>assistant
        """


def run_triage_request(request: dict, golden_simulation: str, defect_simulation: str, circuit_netlist_content: str,
                       entry_point_content: str, triage_output_dir: str | Path, ask) -> Optional[dict]:
    """Triage of one defect: builds the prompt, gets the answer with 'ask' (prompt -> text, or (text, model name)),
    and saves it as a triage file marked as written by the LLM. Returns the saved content, or None if nothing was
    saved. A file that an engineer wrote is never replaced."""
    defect_id = request["defect_info"]["defect_record"]["id"]
    prompt = build_triage_prompt(request, golden_simulation, defect_simulation, circuit_netlist_content, entry_point_content)
    answer = ask(prompt)
    model = None
    if isinstance(answer, tuple):
        answer, model = answer

    try:
        parsed = review.parse_llm_answer(answer)
    except ValueError as e:
        print(f"[Analyzer::llm_triage] Warning: answer for @{defect_id} not usable: {e}\n")
        return None
    triage = review.make_llm_triage(parsed, defect_id, request["status"], request.get("unknown_cause"),
                                    request["fingerprint"], model)
    print(f"[Analyzer::llm_triage] Successfully parsed JSON diagnosis for @{defect_id}:\n")
    triage_output = json.dumps(triage, indent=4)
    print(triage_output, "\n")

    # Save triage output into triage output folder
    filename = Path(triage_output_dir) / f"triage@{defect_id}.json"
    if filename.exists():
        try:
            with open(filename, "r", encoding="utf-8") as f:
                replaceable = review.label_source(json.load(f)) == "llm"
        except Exception:
            replaceable = False
        if not replaceable:
            print(f"[Analyzer::execute_triage_worker] {filename} is not an answer of the LLM: left as it is\n")
            return None
    print(f"[Analyzer::execute_triage_worker] Writing {filename}...")
    try:
        with open(filename, "w", encoding="utf-8") as f:
            f.write(triage_output)
        print(f"[Analyzer::execute_triage_worker] Done\n\n\n")
    except Exception as e:
        print(f"[Analyzer::execute_triage_worker] Unable to write {filename}: {e}\n")
        return None
    return triage


def _execute_triage_worker(
        slot_id: int,
        log_queue: mp.Queue,
        request: dict,
        golden_simulation: str,
        defect_simulation: str,
        circuit_netlist_content: str,
        entry_point_content: str,
        triage_output_dir: str | Path,
        llama_server_url: str
    ) -> None:
    # Redirect worker stdout and stderr to the dedicated Textual UI panel
    stream = WorkerStdoutStream(slot_id, log_queue)
    sys.stdout = stream
    sys.stderr = stream

    #log_queue.put((slot_id, "__CLEAR__"))
    defect_id = request["defect_info"]["defect_record"]["id"]
    print(f"[Analyzer::llm_triage] Starting diagnostic workflow for defect @{defect_id}...\n")

    def ask_llama_server(triage_prompt: str):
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
        body = res.json()
        print(f"[Analyzer::llm_triage] Response received for defect @{defect_id}.")
        # llama-server reports the model file it serves: only its name goes into the triage file
        model = body.get("model")
        return body.get("content", ""), (Path(str(model)).name if model else None)

    try:
        run_triage_request(request, golden_simulation, defect_simulation, circuit_netlist_content,
                           entry_point_content, triage_output_dir, ask_llama_server)
    except Exception as e:
        print(f"[Analyzer::llm_triage] Error during triage execution for @{defect_id}: {e}\n")


# Keys of the Defect Universe Details that the Defect Coverage Details repeat for each defect, next to the keys of its
# record: what the defect is applied to (terminals, scope of an open, parameters of a parametric defect) and, for a
# collapsed defect, the defects it stands for. With them a status can be traced to its defect without the id alone.
COVERAGE_DETAIL_KEYS = ("terminals", "terminal_index", "open_scope", "parameters", "collapsed_from")


def build_coverage_details(defect_universe, instance_paths: dict = None) -> dict:
    """Content of defect_coverage_details.json: {defect id: record}. Every key of the defect record keeps its name and
    its place; the keys of COVERAGE_DETAIL_KEYS follow (null when they do not apply to the defect), then 'note' when
    the universe attached one and, for a hierarchical DUT, 'instance_path' besides the name of the per-instance
    subcircuit copy."""
    details = {}
    for defect in defect_universe:
        info = defect.get_info()
        record = dict(info["defect_record"])
        for key in COVERAGE_DETAIL_KEYS:
            record[key] = info.get(key)
        if info.get("note"):
            record["note"] = info["note"]
        if instance_paths:
            copy_name, _, element = str(record["instance_name"]).partition(".")
            if element and copy_name in instance_paths:
                record["instance_path"] = f"{instance_paths[copy_name]}.{element}"
        details[record["id"]] = record
    return details


def _id_order(defect_id: str):
    """Sort key that puts D2 before D10."""
    match = re.match(r"([A-Za-z_]*)(\d+)$", str(defect_id))
    return (match.group(1), int(match.group(2))) if match else (str(defect_id), -1)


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
    _dashboard_app: Optional[object]

    def __init__(self, defect_universe, tolerance_limit, cmp_vars, simulation_results_dir, github_token, circuit_path,
                 entry_point_path, netlist_dir, output_dir, llm_triage=True, test_limits=None,
                 accept_unreviewed_llm_classification=False, llm_backend=None, instance_paths=None, headless=None):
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
        self._entry_point_path = Path(entry_point_path)
        with open(entry_point_path, "r", encoding="utf-8", errors="ignore") as f:
            self._entry_point_content = f.read()

        if netlist_dir is None:
            raise ValueError("[Analyzer] Initialization error: Missing netlist_dir directory")
        self._netlist_dir = Path(netlist_dir)

        if output_dir is None:
            raise ValueError("[Analyzer] Initialization error: Missing output_dir directory")
        self._output_dir = Path(output_dir)
        self._triage_output_dir = Path(output_dir)/"llm_triage"
        # Proposals of the LLM and the decisions of the reviewer on them (see review.py)
        self._review_file = Path(output_dir)/review.REVIEW_FILE_NAME
        self._universe_details_file = Path(output_dir)/"defect_universe_details.json"
        print("[Analyzer] Creating llm triage output directory...")
        os.makedirs(self._triage_output_dir, exist_ok=True)
        print("[Analyzer] Done\n")

        # LLM manager is created lazily, only if triage is enabled and needed (CPU-only hosts can disable it)
        self._llm_triage = llm_triage
        # Optional absolute test limits {var: {"lower": x, "upper": y}}; vars without limits use golden +/- tolerance
        self._test_limits = test_limits or {}
        self._github_token = github_token
        self._llm_manager = None
        # Manifest key accept_unreviewed_llm_classification. False (default): a potentially/structurally undetectable
        # classification proposed by the LLM enters the records only after a person confirmed it in the review file.
        # True: it enters them at once, each record says so and the Summary declares it.
        self._accept_unreviewed = bool(accept_unreviewed_llm_classification)
        # Other way to reach an LLM: a function prompt -> answer text, or (answer text, model name). When given, the
        # requests are served by it one at a time, without llama-server, token and dashboard. The tests use it with
        # canned answers.
        self._llm_backend = llm_backend
        # Hierarchical DUT: instance path of every per-instance subcircuit copy (see hierarchy.py), to name the
        # elements in the review file as the designer knows them
        self._instance_paths = instance_paths or {}
        # True: the LLM triage runs without the dashboard, with plain progress lines (batch, nohup, logs). None: decided
        # when the triage starts, from the presence of a terminal, as the campaign director does.
        self._headless = headless

        self._pool = None
        self._manager = None
        self._dashboard_app = None
        # Second pass of the campaign, when the manifest declares one (see set_second_pass)
        self._second_pass = None

        # Facts of the last analysis for the Defect Coverage Summary (see get_analysis_info)
        self._analysis_info = {}

    # Hierarchical name of the element of a defect, e.g. XI83.XI7.M1 for M1 in the copy of the cell of XI83.XI7
    def _instance_path(self, instance_name) -> str:
        copy_name, _, element = str(instance_name).partition(".")
        if element and copy_name in self._instance_paths:
            return f"{self._instance_paths[copy_name]}.{element}"
        return str(instance_name)

    def _extract_metric_value(self, log_content: str, var_name: str) -> Optional[float]:
        pattern = rf"{re.escape(var_name)}\s*(?:=|\s)\s*([+-]?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)"
        match = re.search(pattern, log_content)
        if match:
            return float(match.group(1))
        return None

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

    def _execute_triage_tasks(self, triage_requests: list, workers_num: int, llama_server_url: str, log_queue: mp.Queue):
        try:
            total_items = len(triage_requests)
            completed_count = 0

            async_results = [
                (
                    request["target"],
                    self._pool.apply_async(
                        _execute_triage_worker,
                        (
                            idx % workers_num,
                            log_queue,
                            request,
                            request["golden_log"],
                            request["defect_log"],
                            self._circuit_netlist_content,
                            request.get("entry_point_content") or self._entry_point_content,
                            self._triage_output_dir,
                            llama_server_url
                        ),
                    ),
                )
                for idx, request in enumerate(triage_requests)
            ]

            for target, async_res in async_results:
                try:
                    async_res.get()
                except Exception as e:
                    log_queue.put((0, f"[Analyzer] An error occurred while analyzing {target}: {e}"))
                finally:
                    completed_count += 1
                    if self._dashboard_app:
                        self._dashboard_app.title = f"LLM Triage Status: {completed_count}/{total_items} processed"
                    else:
                        # Without the dashboard: what went wrong in the workers, and one plain line per defect
                        self._print_worker_problems(log_queue)
                        print(f"[Analyzer] LLM triage: {completed_count}/{total_items} processed (@{target})", flush=True)

        finally:
            if self._dashboard_app:
                self._dashboard_app.call_from_thread(self._dashboard_app.exit)

    # The workers print everything to the queue of the dashboard. Without a dashboard only the lines that report a
    # problem are shown (the answers are in the triage files).
    @staticmethod
    def _print_worker_problems(log_queue) -> None:
        while not log_queue.empty():
            try:
                _, message = log_queue.get_nowait()
            except Exception:
                break
            if re.search(r"error|warning|not usable|unable|left as it is", str(message), re.IGNORECASE):
                print(f"[Analyzer] LLM triage worker: {' '.join(str(message).split())}", flush=True)

    # The dashboard needs Textual and an interactive terminal; otherwise the triage runs headless
    def _triage_headless(self) -> bool:
        if self._headless or TriageDashboard is None:
            return True
        if self._headless is False:
            return False
        try:
            return not (sys.stdout.isatty() and sys.stdin.isatty())
        except Exception:
            return True

    def _run_parallel_triage(self, triage_requests: list, workers_num: int, llama_server_url: str) -> None:
        print(f"[Analyzer::analyze] Starting parallel triage across {workers_num} workers...")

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

        if self._triage_headless():
            # No terminal to draw on (batch run, nohup, output to a file): same work, plain progress lines
            self._dashboard_app = None
            print(f"[Analyzer] LLM triage of {len(triage_requests)} defects on {workers_num} workers, without the dashboard "
                  f"(headless)", flush=True)
            try:
                self._execute_triage_tasks(triage_requests, workers_num, llama_server_url, log_queue)
                self._print_worker_problems(log_queue)
            finally:
                self._pool.terminate()
                self._pool.join()
                self._pool = None
                self._manager.shutdown()
                self._manager = None
            return

        self._dashboard_app = TriageDashboard(
            workers_count=workers_num,
            log_queue=log_queue
        )
        self._dashboard_app.title = f"LLM Triage Status: 0/{len(triage_requests)} processed"

        triage_thread = threading.Thread(
            target=self._execute_triage_tasks,
            args=(triage_requests, workers_num, llama_server_url, log_queue),
            daemon=True
        )
        triage_thread.start()

        # Start Textual UI (blocking on main thread)
        self._dashboard_app.run()

        triage_thread.join()

        self._pool.terminate()
        self._pool.join()
        self._manager.shutdown()

    # ------------------------------------------------------------------------------------------------------------------
    # Detection status
    # ------------------------------------------------------------------------------------------------------------------

    # Test limits of every compared variable, from the golden report: absolute limits of the manifest (either side may
    # be missing), otherwise golden value +/- tolerance. Without a golden value for at least one variable there is no
    # test to pass or fail: the analysis stops instead of calling every defect undetected.
    def _load_limits(self) -> tuple:
        gs_file_content, cmp_dict, compared, ignored, golden_outside_limits = self._limits_from(self._golden_report_file)
        self._analysis_info["compared_vars"] = compared
        self._analysis_info["ignored_vars"] = ignored
        self._analysis_info["golden_outside_limits"] = golden_outside_limits
        return gs_file_content, cmp_dict

    # The limits from one golden report: (its text, {variable: value and limits}, variables with a golden value, variables
    # without one, variables whose golden value is outside its absolute limits). 'what' names the simulation in messages.
    def _limits_from(self, golden_report_file, what: str = "nominal", quiet: bool = False) -> tuple:
        try:
            with open(golden_report_file, "r") as gs_file:
                gs_file_content = gs_file.read()
        except Exception as e:
            raise Exception(f"[Analyzer::analyze] Unable to access golden report file: {e}")

        cmp_dict = {var: {"value": None} for var in self._cmp_vars}
        golden_outside_limits = []
        for var in self._cmp_vars:
            extracted_val = self._extract_metric_value(gs_file_content, var)
            if extracted_val is not None:
                cmp_dict[var]["value"] = extracted_val
                if var in self._test_limits:
                    # Absolute test limits (e.g. from the specification or the benchmark checker)
                    lim = self._test_limits[var] or {}
                    lo, hi = lim.get("lower"), lim.get("upper")
                    cmp_dict[var]["lower_limit"] = float(lo) if lo is not None else float("-inf")
                    cmp_dict[var]["upper_limit"] = float(hi) if hi is not None else float("inf")
                    if not (cmp_dict[var]["lower_limit"] <= extracted_val <= cmp_dict[var]["upper_limit"]):
                        golden_outside_limits.append(var)
                        if not quiet:
                            print(f"[Analyzer::analyze] WARNING: defect-free circuit ({what} golden simulation) fails the test on '{var}' ({extracted_val}); detection would be meaningless")
                else:
                    delta = abs(extracted_val) * (self._tolerance_limit / 100.0)
                    if delta == 0.0:
                        delta = 1e-12

                    cmp_dict[var]["lower_limit"] = extracted_val - delta
                    cmp_dict[var]["upper_limit"] = extracted_val + delta
            elif not quiet:
                print(f"[Analyzer::analyze] Warning: metric '{var}' was not found in {what} golden simulation output and has been ignored")

        compared = [var for var in self._cmp_vars if cmp_dict[var]["value"] is not None]
        if not compared:
            raise Exception(
                f"[Analyzer::analyze] FATAL ERROR: none of the compared variables ({', '.join(self._cmp_vars) or 'none given'}) "
                f"has a value in the golden report {golden_report_file}. Without a defect-free reference no defect "
                f"can be called detected or undetected (Rule 3.3d): check the golden simulation and the names in cmp_vars")
        return gs_file_content, cmp_dict, compared, [var for var in self._cmp_vars if var not in compared], golden_outside_limits

    # Values computed by the tool for the prompt of the LLM, so that it does not have to derive them
    def _format_measurements(self, text_res: str, cmp_dict: dict) -> str:
        lines = []
        for var in self._analysis_info["compared_vars"]:
            measured = self._extract_metric_value(text_res, var)
            lo, hi = cmp_dict[var]["lower_limit"], cmp_dict[var]["upper_limit"]
            lines.append(f"{var}: defect-free = {cmp_dict[var]['value']:.6e}, pass limits = "
                         f"[{'-inf' if lo == float('-inf') else f'{lo:.6e}'}, {'+inf' if hi == float('inf') else f'{hi:.6e}'}], "
                         f"defective run = {f'{measured:.6e}' if measured is not None else 'no value'}")
        return "\n    ".join(lines)

    # Entry of the triage queue: what the LLM is told about one defect
    def _triage_request(self, target: str, status: str, golden_log: str, defect_log: str, cmp_dict: dict) -> dict:
        defect = self._defect_universe_dict[target]
        info = defect.get_info()
        return {
            "target": target,
            "defect_info": info,
            "status": status,
            "unknown_cause": info["defect_record"].get("unknown_cause"),
            "unknown_detail": info["defect_record"].get("unknown_detail"),
            # The values and the logs are only needed to ask the LLM
            "measurements": self._format_measurements(defect_log, cmp_dict) if self._llm_triage else "",
            "fingerprint": review.defect_fingerprint(info),
            "golden_log": golden_log if self._llm_triage else "",
            "defect_log": defect_log if self._llm_triage else "",
        }

    # A saved result, or None if the file cannot be read as one
    @staticmethod
    def _read_result(path) -> Optional[dict]:
        try:
            with open(path, "r") as f:
                content = json.load(f)
        except Exception:
            return None
        return content if isinstance(content, dict) and "target" in content else None

    # What one saved result says against the limits of its pass: (outcome, missing variables, log). Outcome:
    # "not_attempted" (the campaign could not start the simulation), "detected", "undetected", or "unknown" (the
    # simulation was attempted and did not give every value: Rule 3.3f, Annex C.1.6).
    def _evaluate_result(self, content: dict, cmp_dict: dict, compared_vars: list) -> tuple:
        text_res = content.get("simulation_result", "") or ""
        if not isinstance(text_res, str):
            text_res = json.dumps(text_res)
        if content.get("simulation_attempted") is False:
            return "not_attempted", [], text_res
        if content.get("timeout_limit_exceeded", False) or content.get("simulation_error", False):
            return "unknown", list(compared_vars), text_res
        missing_vars = []
        for var in self._cmp_vars:
            if cmp_dict[var]["value"] is None:
                continue
            f_value = self._extract_metric_value(text_res, var)
            if f_value is None:
                # measurement failed or simulation aborted: no result => unknown (Rule 3.3f, Annex C.1.6)
                missing_vars.append(var)
                continue
            if f_value < cmp_dict[var]["lower_limit"] or f_value > cmp_dict[var]["upper_limit"]:
                return "detected", missing_vars, text_res
        return ("unknown" if missing_vars else "undetected"), missing_vars, text_res

    # Outcome of the first pass for every defect that has a result, without touching the records:
    # {defect id: {"status": "detected" | "undetected" | "unknown" | "not_attempted", "cause": cause of an unknown}}.
    # The second pass of a campaign selects its defects from it (see second_pass.py).
    def first_pass_outcomes(self) -> dict:
        _, cmp_dict, compared_vars, _, _ = self._limits_from(self._golden_report_file, quiet=True)
        outcomes = {}
        for identifier in self._defect_universe_dict:
            content = self._read_result(self._simulation_results_dir / f"{identifier}.json")
            if content is None or content.get("target") != identifier:
                continue
            status, missing_vars, _ = self._evaluate_result(content, cmp_dict, compared_vars)
            outcomes[identifier] = {"status": status,
                                    "cause": classify_unknown(content, missing_vars)[0] if status == "unknown" else None}
        return outcomes

    # Declares the second pass of the campaign to the analysis. selection: {defect id: why}, the defects whose status
    # comes from the second pass (second_pass.select_defects); results_dir: folder of their results and of the
    # defect-free simulation of the second pass (not read when the selection is empty); entry_point_path: the second
    # entry point; description: what the manifest declares (SecondPassConfig.describe), for the Summary.
    def set_second_pass(self, results_dir, selection: dict, entry_point_path, description: dict = None) -> None:
        with open(entry_point_path, "r", encoding="utf-8", errors="ignore") as f:
            entry_point_content = f.read()
        self._second_pass = {
            "results_dir": Path(results_dir),
            "selection": dict(selection),
            "entry_point_path": Path(entry_point_path),
            "entry_point_content": entry_point_content,
            "description": dict(description or {}),
        }

    # Reads the saved results and sets the status of every defect that has one. Returns the triage queue: the
    # undetected and the unknown defects, with what the tool established about each. A defect selected for the second
    # pass takes its status from the result of that pass, compared with the defect-free simulation of that pass.
    def _classify_results(self, gs_file_content: str, cmp_dict: dict) -> list:
        triage_requests = []
        ignored_results = []
        not_attempted = 0
        # Time-out with which each stored result was simulated (key timeout_s of the result). A run of the campaign
        # with a longer time-out simulates again only the time-outs of the run before, so one campaign can hold
        # results obtained with different time-outs: the Summary states them from here, not from the last run.
        result_timeouts = collections.Counter()
        compared_vars = self._analysis_info["compared_vars"]
        second = self._second_pass if self._second_pass and self._second_pass["selection"] else None
        second_timeouts = collections.Counter()
        first_statuses = {}
        if second is not None:
            second_golden_file = second["results_dir"] / "golden_report.json"
            second_golden, second_cmp_dict, second_compared, _, second_outside = self._limits_from(second_golden_file, what="second pass")
            if second_compared != compared_vars:
                raise Exception(
                    f"[Analyzer::analyze] FATAL ERROR: the defect-free simulation of the second pass ({second_golden_file}) gives a "
                    f"value for {', '.join(second_compared) or 'no compared variable'}, that of the first pass for "
                    f"{', '.join(compared_vars)}: the two passes would not apply the same test. Check the second entry point")
        simulation_files = sorted(f for f in os.listdir(self._simulation_results_dir) if f.endswith(".json") and f != "golden_report.json")

        for simulation_file in simulation_files:
            file_path = self._simulation_results_dir / simulation_file
            try:
                with open(file_path, "r") as f:
                    content = json.load(f)
            except Exception as e:
                print(f"[Analyzer::analyze] Warning: unable to read {file_path}: {e}. Ignored")
                ignored_results.append(simulation_file)
                continue
            # Files of the campaign that are not results of a defect (e.g. campaign_meta.json)
            if not isinstance(content, dict) or "target" not in content:
                continue
            target_defect = content["target"]
            # A result of another universe (e.g. the netlist changed after the campaign) says nothing about this one
            if target_defect not in self._defect_universe_dict:
                ignored_results.append(simulation_file)
                continue
            record = self._defect_universe_dict[target_defect].get_record()

            simulation_pass, golden_log, limits, timeouts = 1, gs_file_content, cmp_dict, result_timeouts
            second_reason, first_status = None, None
            if second is not None and target_defect in second["selection"]:
                # What the first pass found is kept in the record, next to the status of the second pass
                first_status, first_missing, _ = self._evaluate_result(content, cmp_dict, compared_vars)
                if first_status == "unknown":
                    first_status = f"unknown ({classify_unknown(content, first_missing)[0]})"
                elif first_status == "not_attempted":
                    first_status = "unsimulated"
                first_statuses[target_defect] = first_status
                second_file = second["results_dir"] / f"{target_defect}.json"
                content = self._read_result(second_file)
                if content is None or content.get("target") != target_defect:
                    raise Exception(f"[Analyzer::analyze] FATAL ERROR: no usable result of the second pass for @{target_defect} "
                                    f"({second_file}). Run the tool again to simulate it")
                simulation_pass, golden_log, limits, timeouts = 2, second_golden, second_cmp_dict, second_timeouts
                second_reason = second["selection"][target_defect]

            outcome, missing_vars, text_res = self._evaluate_result(content, limits, compared_vars)

            # The campaign could not start the simulation (injection or I/O error): the defect was not simulated, and
            # keeps the default status (Rule 3.3f, NOTE 2). "Unknown" is for attempted simulations (NOTE 1).
            if outcome == "not_attempted":
                error = content.get("error") or content.get("error_text") or text_res or "no error text in the result"
                record.set_unsimulated_detail(f"simulation not attempted: {' '.join(str(error).split())[:300]}")
                not_attempted += 1
                continue

            record.set_simulation_pass(simulation_pass, second_reason, first_status)
            if content.get("timeout_s") is not None:
                timeouts[str(content["timeout_s"])] += 1

            request = None
            if outcome == "detected":
                record.set_detection_status(DetectionStatus.DETECTED)
            elif outcome == "unknown":
                record.set_detection_status(DetectionStatus.UNKNOWN)
                # The tool states the cause of every unknown (Recommendation 3.3m), with or without the LLM
                cause, detail = classify_unknown(content, missing_vars)
                record.set_unknown_cause(cause, detail)
                request = self._triage_request(target_defect, "unknown", golden_log, text_res, limits)
            else:
                record.set_detection_status(DetectionStatus.UNDETECTED)
                request = self._triage_request(target_defect, "undetected", golden_log, text_res, limits)
            if request is not None:
                if simulation_pass == 2:
                    request["entry_point_content"] = second["entry_point_content"]
                triage_requests.append(request)

        if ignored_results:
            print(f"[Analyzer::analyze] Warning: {len(ignored_results)} result files are unreadable or refer to defects that are "
                  f"not in the current defect universe and have been ignored (e.g. {', '.join(ignored_results[:5])})")
        if not_attempted:
            print(f"[Analyzer::analyze] Warning: {not_attempted} defects were not simulated (the campaign could not start "
                  f"their simulation): their status stays 'unsimulated'")
        self._analysis_info["ignored_results"] = len(ignored_results)
        self._analysis_info["not_attempted"] = not_attempted
        self._analysis_info["result_timeouts"] = dict(result_timeouts)

        # Facts of the second pass for the Summary: what was declared, how many defects it covers and why, and what it
        # changed with respect to the first pass ("<first pass> -> <second pass>": count, per kind of selection)
        if self._second_pass is not None:
            declared = self._second_pass
            info = dict(declared["description"])
            info.update({
                "entry_point_file": str(declared["entry_point_path"]),
                "selected": len(declared["selection"]),
                "by_reason": dict(collections.Counter(declared["selection"].values())),
                "differences": entry_point_differences(self._entry_point_path, declared["entry_point_path"]),
            })
            if second is not None:
                transitions = {"model": collections.Counter(), "unknown": collections.Counter()}
                for identifier, reason in second["selection"].items():
                    final = str(self._defect_universe_dict[identifier].get_record().get_detection_status())
                    transitions[reason.split(":", 1)[0]][f"{first_statuses.get(identifier, 'no result')} -> {final}"] += 1
                info.update({
                    "results_dir": str(second["results_dir"]),
                    "result_timeouts": dict(second_timeouts),
                    "transitions": {kind: dict(counter) for kind, counter in transitions.items()},
                    "golden_outside_limits": second_outside,
                    "campaign_meta": load_campaign_meta(second["results_dir"]),
                })
            self._analysis_info["second_pass"] = info
        return triage_requests

    # ------------------------------------------------------------------------------------------------------------------
    # Triage files
    # ------------------------------------------------------------------------------------------------------------------

    def _read_triage_file(self, path: Path, quiet: bool = False) -> Optional[dict]:
        try:
            with open(path, "r", encoding="utf-8-sig") as f:
                data = json.load(f)
        except Exception as e:
            if not quiet:
                print(f"[Analyzer::analyze] Warning: unable to read {path}: {e}. Fix or remove the file; it is ignored for now")
            return None
        if not isinstance(data, dict):
            if not quiet:
                print(f"[Analyzer::analyze] Warning: {path} is not a JSON object. Ignored")
            return None
        return data

    # The triage files by defect: {defect id: (file name, content)}, content None for a file that cannot be read.
    # The tool writes triage@<id>.json; a label in a file with another name counts through its 'defect_id', as it
    # always did. With several files for one defect, the label of an engineer comes before an answer of the LLM.
    def _index_triage_files(self, quiet: bool = False) -> dict:
        index = {}
        names = sorted(f for f in os.listdir(self._triage_output_dir) if f.endswith(".json"))
        for name in names:
            file_id = name[len("triage@"):-len(".json")] if name.startswith("triage@") else None
            data = self._read_triage_file(self._triage_output_dir / name, quiet)
            if data is None:
                if file_id is not None:
                    index.setdefault(file_id, (name, None))
                continue
            defect_id = str(data.get("defect_id") or file_id or "")
            if not defect_id or (file_id is not None and defect_id != file_id):
                if not quiet:
                    print(f"[Analyzer::analyze] Warning: {name} holds a label for '{defect_id}': file name and content "
                          f"disagree, or no defect is named. Ignored")
                continue
            if defect_id in index and index[defect_id][1] is not None:
                kept_name, kept = index[defect_id]
                if review.label_source(kept) == "engineer" or review.label_source(data) != "engineer":
                    if not quiet:
                        print(f"[Analyzer::analyze] Warning: {name} and {kept_name} are both about {defect_id}: {kept_name} is used")
                    continue
                if not quiet:
                    print(f"[Analyzer::analyze] Warning: {name} and {kept_name} are both about {defect_id}: {name} is used")
            index[defect_id] = (name, data)
        return index

    # True if the LLM has to be asked about this defect: nothing was ever written for it, or what is there is an answer
    # of the LLM about another defect or another status. A file written by an engineer, or one that cannot be read, is
    # never replaced.
    def _needs_llm(self, request: dict, index: dict) -> bool:
        # A run stopped by the watchdog has nothing to analyse: the cause is known and the log is cut
        if request["status"] == "unknown" and request["unknown_cause"] == "computer":
            return False
        if request["target"] not in index:
            return True
        name, data = index[request["target"]]
        if data is None or name != f"triage@{request['target']}.json":
            return False
        outcome = review.evaluate_label(data, request["defect_info"], request["status"],
                                        self._instance_path(request["defect_info"]["defect_record"]["instance_name"]))
        return outcome.source == "llm" and outcome.action == "stale"

    def _run_llm_triage(self, triage_requests: list) -> None:
        self._analysis_info["llm_triage"] = bool(self._llm_triage)
        self._analysis_info["llm_triage_skipped"] = None
        if not self._llm_triage:
            return
        index = self._index_triage_files(quiet=True)       # the warnings come when the files are applied
        to_be_processed = [request for request in triage_requests if self._needs_llm(request, index)]
        if not to_be_processed:
            return

        if self._llm_backend is not None:
            print(f"[Analyzer::analyze] Found {len(to_be_processed)} undetected/unknown defects. Asking the given LLM backend...")
            for request in to_be_processed:
                try:
                    run_triage_request(request, request["golden_log"], request["defect_log"], self._circuit_netlist_content,
                                       request.get("entry_point_content") or self._entry_point_content, self._triage_output_dir,
                                       self._llm_backend)
                except Exception as e:
                    print(f"[Analyzer::llm_triage] Error during triage execution for @{request['target']}: {e}\n")
            return

        # The LLM is optional: without the token that its installation needs, the analysis goes on without triage
        if not self._github_token:
            reason = (f"LLM triage is enabled but no GitHub token was given: {len(to_be_processed)} undetected/unknown "
                      f"defects were not sent to the LLM")
            print(f"[Analyzer::analyze] WARNING: {reason}. Add 'github_token' to the manifest and run the analysis again, "
                  f"or set 'llm_triage' to false")
            self._analysis_info["llm_triage_skipped"] = reason
            return

        # Start parallel LLM triage on undetected / unknown runs
        if self._llm_manager is None:
            self._llm_manager = LlmManager(self._github_token)
        print(
            f"[Analyzer::analyze] Found {len(to_be_processed)} undetected/unknown defects. Preparing parallel triage...")
        self._llm_manager.start_llama_server()
        workers_num = self._llm_manager.get_parallel_workers()
        # The manager starts llama-server on its usual port; a manager that serves elsewhere says where
        server_url = getattr(self._llm_manager, "server_url", None) or "http://127.0.0.1:11434/completion"

        try:
            self._run_parallel_triage(to_be_processed, workers_num, server_url)
        finally:
            self._llm_manager.stop_llama_server()

    # An applied potentially/structurally undetectable label: the defect leaves the detectable defect coverage
    def _apply_undetectable(self, record, outcome, explanation: str):
        record.set_undetectability_reason(outcome.category)
        record.set_reason_code(outcome.reason_code, explanation)
        record.set_technical_reason(outcome.technical_reason)
        record.set_suggested_remediation(outcome.suggested_remediation)

    # Applies the triage files to the records, each according to who wrote it (see review.evaluate_label), and brings
    # the review file up to date. Never changes a detection status or the cause of an unknown.
    def _apply_labels(self) -> None:
        counts = {"applied": 0, "explanatory": 0, "pending_review": 0, "rejected": 0, "rejected_by_tool": 0,
                  "not_applied": 0, "stale": 0}
        proposals = []          # (defect id, outcome, fingerprint of the proposal)
        unknown_ids = []
        by_id_only = []         # labels of an engineer that name their defect by its id alone
        by_id_only_applied = 0

        index = self._index_triage_files()
        for defect_id in sorted(index, key=_id_order):
            file, data = index[defect_id]
            if data is None:
                continue
            if defect_id not in self._defect_universe_dict:
                unknown_ids.append(defect_id)
                continue
            defect = self._defect_universe_dict[defect_id]
            record = defect.get_record()
            info = defect.get_info()
            status = str(record.get_detection_status())
            source_text = str(data.get("source") or "").strip().lower()
            if source_text and not source_text.startswith(("engineer", "llm")):
                print(f"[Analyzer::analyze] Warning: {file}: source '{data.get('source')}' is neither 'engineer' nor 'llm': "
                      f"treated as an answer of the LLM, which needs a review")

            outcome = review.evaluate_label(data, info, status, self._instance_path(info["defect_record"]["instance_name"]))
            is_llm = outcome.source == "llm"
            # The ids are serial numbers: they move when the defect universe changes (another netlist, another
            # version of the tool). A label that also names its element is checked against it (review.evaluate_label);
            # one that does not keeps working, and is counted.
            if not is_llm and not review.names_its_defect(data):
                by_id_only.append(defect_id)
                by_id_only_applied += outcome.action == "apply"

            if outcome.action == "apply":
                self._apply_undetectable(record, outcome, outcome.explanation)
                record.set_label_info(outcome.source, "applied")
                counts["applied"] += 1

            elif outcome.action == "explain":
                # Explanatory text for an undetected or unknown defect. The category field keeps its meaning: within
                # tolerance for an undetected defect; for an unknown one, the cause that the TOOL determined.
                note = None
                if status == "unknown":
                    tool_category = review.CAUSE_CATEGORY[record.get_unknown_cause()]
                    if outcome.category != tool_category:
                        note = (f"the triage file says '{outcome.category}'; the cause determined by the tool from the run "
                                f"is '{record.get_unknown_cause()}'")
                    record.set_undetectability_reason(tool_category)
                else:
                    record.set_undetectability_reason(outcome.category)
                record.set_technical_reason(outcome.technical_reason)
                record.set_suggested_remediation(outcome.suggested_remediation)
                record.set_label_info(outcome.source, "explanatory", note)
                if is_llm:
                    record.set_llm_provenance(True, "unreviewed")
                counts["explanatory"] += 1

            elif outcome.action == "propose":
                fingerprint = review.proposal_fingerprint(review.defect_fingerprint(info), outcome.category,
                                                          outcome.reason_code, outcome.explanation, outcome.technical_reason)
                proposals.append((defect_id, outcome, fingerprint))

            elif outcome.action == "reject":
                print(f"[Analyzer::analyze] Warning: label of {defect_id} discarded by the tool: {outcome.note}")
                record.set_label_info(outcome.source, "rejected_by_tool", outcome.note)
                if is_llm:
                    record.set_llm_provenance(False, "rejected_by_tool")
                counts["rejected_by_tool"] += 1

            elif outcome.action == "stale":
                print(f"[Analyzer::analyze] Warning: triage file of {defect_id} ignored: {outcome.note}")
                record.set_label_info(outcome.source, "stale", outcome.note)
                counts["stale"] += 1

            else:
                print(f"[Analyzer::analyze] Warning: label of {defect_id} not applied: {outcome.note}")
                record.set_label_info(outcome.source, "not_applied", outcome.note)
                if is_llm:
                    record.set_llm_provenance(False, "rejected_by_tool")
                counts["not_applied"] += 1

        if unknown_ids:
            print(f"[Analyzer::analyze] Warning: {len(unknown_ids)} triage files refer to defects that are not in the current "
                  f"defect universe and have been ignored (e.g. {', '.join(unknown_ids[:5])})")

        if by_id_only:
            print(f"[Analyzer::analyze] WARNING: {len(by_id_only)} labels written by an engineer identify their defect by its "
                  f"id only (e.g. {', '.join(by_id_only[:5])}). The ids change when the defect universe changes: check that "
                  f"each label still describes its defect, and add \"instance_name\" (optionally \"defect_type\" and "
                  f"\"terminals\") to the label, so that the tool ignores it if its id moves to another defect")
        self._analysis_info["labels_by_id_only"] = len(by_id_only)
        self._analysis_info["labels_by_id_only_applied"] = by_id_only_applied

        self._review_proposals(proposals, counts)
        self._analysis_info["label_counts"] = counts
        self._analysis_info["ignored_triage_files"] = len(unknown_ids)

    # Proposals of the LLM against the decisions in the review file. A decision counts only for the proposal that the
    # reviewer saw: the row and the current proposal must have the same fingerprint, which covers the defect (not its
    # id) and the text of the proposal.
    def _review_proposals(self, proposals: list, counts: dict) -> None:
        old_rows, delimiter = [], ";"
        if self._review_file.exists():
            try:
                old_rows, delimiter = review.read_review_file(self._review_file)
            except Exception as e:
                # Not rewritten: the decisions in it must not be lost because of a reading problem
                raise Exception(f"[Analyzer::analyze] Unable to read the review file {self._review_file}: {e}. "
                                f"Fix the file (or move it away) and run the analysis again")
            if old_rows and "proposal_fingerprint" not in old_rows[0]:
                print(f"[Analyzer::analyze] WARNING: {self._review_file} has no 'proposal_fingerprint' column: none of its "
                      f"decisions can be applied. The file is kept as {self._review_file.stem}.previous.csv")
        # Rows in which the reviewer wrote something, by fingerprint
        decisions = {}
        for row in old_rows:
            fingerprint = row.get("proposal_fingerprint", "").lower()
            if fingerprint and (row.get("review_status") or row.get("reviewer") or row.get("reviewer_note")):
                if fingerprint in decisions:
                    if decisions[fingerprint].get("review_status", "").lower() != row.get("review_status", "").lower():
                        print(f"[Analyzer::analyze] Warning: {self._review_file.name} has two rows with different decisions for "
                              f"{row.get('defect_id')}: the first one is used")
                    continue
                decisions[fingerprint] = row

        current = {fingerprint for _, _, fingerprint in proposals}
        stale_rows = [row for row in old_rows if row.get("review_status") and row.get("proposal_fingerprint", "").lower() not in current]
        stale_by_id = {row.get("defect_id"): row for row in stale_rows}
        for row in stale_rows:
            print(f"[Analyzer::analyze] Warning: decision '{row.get('review_status')}' on {row.get('defect_id')} in "
                  f"{self._review_file.name} not applied: no current proposal of the LLM matches it (the proposal or the "
                  f"defect changed since the review)")

        rows = []
        accepted_without_review = 0
        unnamed_confirmations = 0
        for defect_id, outcome, fingerprint in proposals:
            defect = self._defect_universe_dict[defect_id]
            record = defect.get_record()
            info = defect.get_info()["defect_record"]
            row = decisions.get(fingerprint, {})
            decision_text = row.get("review_status", "")
            decision = decision_text.lower()
            reviewer = row.get("reviewer", "")
            reviewer_note = row.get("reviewer_note", "")
            rule = review.RULE_OF_CATEGORY[outcome.category]
            # The reviewer can state in the note the explanation that the LLM did not give
            explanation = outcome.explanation or reviewer_note
            missing_explanation = outcome.explanation_required and not explanation
            tool_note = ""

            if decision == "rejected":
                # The defect stays detectable; the note of the reviewer is kept with the record
                record.set_label_info("llm", "rejected", f"LLM proposal {outcome.category} / {outcome.reason_code} rejected in the review")
                record.set_llm_provenance(False, "rejected")
                record.set_review(reviewer, reviewer_note)
                counts["rejected"] += 1
            elif (decision == "confirmed" or (decision == "" and self._accept_unreviewed)) and not missing_explanation:
                self._apply_undetectable(record, outcome, explanation)
                record.set_label_info("llm", "applied")
                if decision == "confirmed":
                    record.set_llm_provenance(True, "confirmed")
                    record.set_review(reviewer, reviewer_note)
                    unnamed_confirmations += not reviewer
                else:
                    # Applied on the word of the LLM alone: marked, counted, and declared in the Summary
                    record.set_llm_provenance(True, "accepted_without_review")
                    accepted_without_review += 1
                    tool_note = "applied without review (accept_unreviewed_llm_classification)"
                counts["applied"] += 1
            else:
                # Still a proposal: the defect counts as detectable (Rule 3.4c applies to listed defects only)
                if missing_explanation:
                    tool_note = (f"reason {outcome.reason_code} needs a stated explanation (Rule {rule}): "
                                 f"write it in reviewer_note to confirm")
                    if decision == "confirmed":
                        print(f"[Analyzer::analyze] Warning: {defect_id} is confirmed in {self._review_file.name}, but reason "
                              f"{outcome.reason_code} needs a stated explanation (Rule {rule}) and none is given: not applied")
                elif decision and decision not in review.REVIEW_DECISIONS:
                    tool_note = f"review_status '{decision_text}' not recognised: write confirmed or rejected"
                    print(f"[Analyzer::analyze] Warning: review_status '{decision_text}' of {defect_id} in "
                          f"{self._review_file.name} is not recognised (use 'confirmed' or 'rejected'): not applied")
                elif defect_id in stale_by_id:
                    tool_note = (f"a previous decision ('{stale_by_id[defect_id].get('review_status')}') was about another "
                                 f"proposal or defect and was not applied: review again")
                record.set_pending_llm_proposal({
                    "category": outcome.category,
                    "reason_code": outcome.reason_code,
                    "category_explanation": outcome.explanation or None,
                    "technical_reason": outcome.technical_reason,
                    "suggested_remediation": outcome.suggested_remediation,
                    "model": outcome.model,
                    "proposal_fingerprint": fingerprint,
                })
                record.set_label_info("llm", "pending_review", tool_note or None)
                record.set_llm_provenance(True, "unreviewed")
                counts["pending_review"] += 1

            rows.append({
                "defect_id": defect_id,
                "instance": self._instance_path(info.get("instance_name")),
                "element": info.get("component_category"),
                "defect_type": str(info.get("type")),
                "model": info.get("model_name"),
                "nodes": " ".join(str(node) for node in (info.get("node_terminals") or [])),
                "proposed_category": outcome.category,
                "reason_code": outcome.reason_code,
                "category_explanation": outcome.explanation,
                "technical_reason": outcome.technical_reason,
                # A decision whose fingerprint still matches is carried over as the reviewer wrote it
                "review_status": decision if decision in review.REVIEW_DECISIONS else decision_text,
                "reviewer": reviewer,
                "reviewer_note": reviewer_note,
                "tool_note": tool_note,
                "proposal_fingerprint": fingerprint,
            })

        if unnamed_confirmations:
            print(f"[Analyzer::analyze] Warning: {unnamed_confirmations} confirmations in {self._review_file.name} have no name "
                  f"in the 'reviewer' column")
        written = False
        if rows or self._review_file.exists():
            written = review.write_review_file(self._review_file, rows, delimiter)
        self._analysis_info["review_file"] = str(self._review_file)
        self._analysis_info["review_file_exists"] = self._review_file.exists()
        self._analysis_info["review_file_rewritten"] = written
        self._analysis_info["pending_proposals"] = counts["pending_review"]
        self._analysis_info["accepted_without_review"] = accepted_without_review
        self._analysis_info["stale_review_rows"] = len(stale_rows)
        if counts["pending_review"]:
            print(f"\n[Analyzer::analyze] {counts['pending_review']} potentially/structurally undetectable classifications proposed by "
                  f"the LLM await review in {self._review_file}: write 'confirmed' or 'rejected' in the review_status column "
                  f"and run the analysis again. Until then these defects count as detectable\n")
        if accepted_without_review:
            print(f"[Analyzer::analyze] WARNING: {accepted_without_review} classifications proposed by the LLM were applied without "
                  f"review (accept_unreviewed_llm_classification is true)")

    # Potentially / structurally undetectable flags in the Defect Universe Details (Recommendation 3.1s), from the
    # labels that were applied: those of an engineer and the confirmed ones. A proposal under review sets no flag.
    def _annotate_universe_details(self) -> None:
        self._analysis_info["universe_details_file"] = str(self._universe_details_file)
        self._analysis_info["universe_details_annotated"] = False
        if not self._universe_details_file.exists():
            print(f"[Analyzer::analyze] Warning: {self._universe_details_file} not found: the potentially/structurally "
                  f"undetectable flags (Recommendation 3.1s) have not been written")
            return
        labels = {}
        for defect_id, defect in self._defect_universe_dict.items():
            record = defect.get_info()["defect_record"]
            if record.get("undetectability_reason") in review.UNDETECTABLE_CATEGORIES:
                labels[str(defect_id)] = (record["undetectability_reason"], record.get("reason_code"), record.get("category_explanation"))
        try:
            flagged = review.annotate_universe_details(self._universe_details_file, labels)
        except Exception as e:
            print(f"[Analyzer::analyze] Warning: unable to update {self._universe_details_file}: {e}")
            return
        self._analysis_info["universe_details_annotated"] = True
        print(f"[Analyzer::analyze] {self._universe_details_file.name} updated: {flagged} defects flagged as potentially or "
              f"structurally undetectable")

    # What the campaign recorded about itself (time-out, simulator version, ...), if it wrote the file
    def _load_campaign_meta(self) -> Optional[dict]:
        # The campaign director keeps them in a subfolder of the results (see campaign_store.py)
        meta = load_campaign_meta(self._simulation_results_dir)
        if meta is not None:
            return meta
        # A file written by another driver, next to the results or to the outputs
        for folder in (self._simulation_results_dir, self._output_dir):
            path = folder / "campaign_meta.json"
            if path.exists():
                try:
                    with open(path, "r") as f:
                        meta = json.load(f)
                    return meta if isinstance(meta, dict) else None
                except Exception:
                    return None
        return None

    # Facts of the last analysis that the Defect Coverage Summary reports and that are not in the defect records:
    # the files used, the variables really compared, the review file and the proposals waiting in it.
    def get_analysis_info(self) -> dict:
        return dict(self._analysis_info)

    def analyze(self):
        print("[Analyzer::analyze] Analyzing JSON files...")

        self._analysis_info = {
            "netlist_file": str(self._circuit_path),
            "entry_point_file": str(self._entry_point_path),
            "accept_unreviewed_llm_classification": self._accept_unreviewed,
            "campaign_meta": self._load_campaign_meta(),
        }
        # Same result when the same universe is analysed again (e.g. after a review)
        for defect in self._defect_universe_dict.values():
            defect.get_record().reset_analysis()

        gs_file_content, cmp_dict = self._load_limits()
        triage_requests = self._classify_results(gs_file_content, cmp_dict)

        # LLM triage of the undetected / unknown runs that have no triage file yet
        self._run_llm_triage(triage_requests)

        # Adjust record info
        self._apply_labels()
        self._annotate_universe_details()

        without_text = sum(1 for request in triage_requests
                           if self._defect_universe_dict[request["target"]].get_info()["defect_record"]["label_status"] is None)
        if without_text and self._llm_triage:
            print(f"\n[Analyzer::analyze] Warning: {without_text} undetected/unknown defects have no triage text\n")

        print("[Analyzer::analyze] Analysis concluded")
