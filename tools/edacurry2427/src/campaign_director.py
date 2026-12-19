# @author: Christian Checchetti (chris22checchetti@gmail.com)
# This module is responsible to drive the whole campaign. It analyses the system to find the number of CPU cores and \
# create a pool of process corresponding to that specific count.
# Every process instantiates a simulator engine and it takes a defect from the universe, performs the injection and run \
# the simulation, parallelizing the whole work
#
# A detection status decides a coverage figure, so it must come from a simulation that really ran against a valid
# defect-free reference (IEEE Std 2427-2025, Rules 3.3a, 3.3d, 3.3f). For this reason:
# - the director knows which defect each worker process is running, so a worker that stops (watchdog, crash of the
#   simulator library, error while injecting) gives a stated outcome for that defect and the campaign goes on;
# - a time-out is decided by the watchdog of the simulator only, which measures the real duration of each simulation;
# - the defect-free (golden) simulation is checked before any defect is simulated;
# - every result is written as soon as its simulation ends, and a stored result is reused only if the signature of
#   the campaign is the same (see campaign_store.py).

from .simulator_engine import SimulatorEngine
from .injector import Injector
from .models import DefectModel
from .campaign_store import (CampaignStore, CampaignError, GoldenSimulationError, SignatureMismatchError,
                             IntegrityError, CampaignInterrupted, NothingSimulatedError, GOLDEN_TARGET, campaign_signature, defect_id as _id_of,
                             extract_metric_value, format_hms, now_iso, tool_revision, tool_sources_digest)
import os
import shutil
import sys
import signal
import atexit
import threading
import time
import traceback
import collections
import multiprocessing as mp
from multiprocessing import connection as mp_connection
from pathlib import Path
from typing import List
edacurry_exec_path = Path(__file__).resolve().parent.parent.parent.parent/"build"
sys.path.append(str(edacurry_exec_path))
import edacurry

# The dashboard is optional: without Textual, or without a terminal, the campaign runs headless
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


# Temporary files of one simulation, written next to the entry point (names starting with @)
def _simulation_tmp_files(target_prefix : str, circuit_path : str | Path, entry_point_filename : str | Path) -> tuple:
    entry_point = Path(entry_point_filename)
    netlist = str(entry_point.parent / f"@{target_prefix}_{Path(circuit_path).name}")
    entry = str(entry_point.with_name(f"@{target_prefix}_{entry_point.name}"))
    return netlist, entry


# Inject the defect and write the two temporary files of its simulation: the defected netlist and an entry point that
# includes it in place of the netlist under test. Returns the name of that entry point. Any failure raises: nothing is
# simulated for the defect.
def _prepare_defect_simulation(defect : DefectModel, circuit_path : str | Path, netlist_output_dir : str | Path, raw_circuit_filename : Path | str, entry_point_filename : str | Path) -> str:

    defect_id = defect.get_info()["defect_record"]["id"]

    injector = Injector(circuit_path, netlist_output_dir)

    ngspice_netlist, warnings = injector.inject_defect(defect)
    if not ngspice_netlist:
        raise Exception("[CampaignDirector::execute_simulation] Unable to generate defected ngspice compatible netlist")

    if warnings:
        print("[CampaignDirector::execute_simulation] Warnings from EDACurry ngspice backend:\n")
        for warning in warnings:
            print(warning)
        print("\n")

    # Save the defected netlist next to the entry point, as a temporary file (name starting with @). Building its name by
    # replacing the original file name inside the netlist path wrote over the netlist itself whenever that name did not
    # occur in the path (e.g. a translated or renamed netlist).
    # The entry point is renamed only in its file name: replacing its stem in the whole path also renamed a directory
    # with the same name.
    defected_netlist, defected_entry_point_filename = _simulation_tmp_files(defect_id, circuit_path, entry_point_filename)
    try:
        with open (defected_netlist, "w") as file:
            print(f"[CampaignDirector::execute_simulation] Writing {defected_netlist}...")
            file.write(ngspice_netlist)
            print(f"[CampaignDirector::execute_simulation] Defected netlist has been successfully saved\n")
    except Exception as e:
        raise Exception(f"[CampaignDirector::execute_simulation] Unable to write defected ngspice compatible netlist: {e}")

    # Change entry point file by generating a new one (temp file) and including the defected file generated below
    entry_point_content = None
    try:
        with open(entry_point_filename, "r") as file:
            entry_point_content = file.readlines()
    except Exception as e:
        raise Exception(f"[CampaignDirector::execute_simulation] Unable to read {entry_point_filename}: {e}")
    if not entry_point_content:
        raise Exception(f"[CampaignDirector::execute_simulation] Unable to access entry point file content")

    index = 0
    replaced = False
    while index < len(entry_point_content):
        line = "".join(entry_point_content[index].split())
        if f'.include"{raw_circuit_filename}"' in line or f'.inc"{raw_circuit_filename}"' in line:
            line = f'.include "{defected_netlist}"\n'
            entry_point_content[index] = line
            replaced = True
            break
        index += 1
    # Without the substitution the defect-free circuit would be simulated and the defect reported as undetected.
    if not replaced:
        raise Exception(f"[CampaignDirector::execute_simulation] {entry_point_filename} does not include \"{raw_circuit_filename}\": "
                        f"the defected netlist cannot be simulated")

    try:
        with open (defected_entry_point_filename, "w") as file:
            file.writelines(entry_point_content)
    except Exception as e:
        raise Exception(f"[CampaignDirector::execute_simulation] Unable write the new entry point for the simulation: {e}")

    return defected_entry_point_filename


# Top-level worker function to avoid pickling/spawn issues with instance methods.
# The campaign of this module runs _campaign_worker below; this function is kept, with the same arguments and return
# value, for drivers that submit it to their own process pool.
def _execute_simulation(slot_id: int, log_queue: mp.Queue, defect : DefectModel, ngspice_path: Path | str, circuit_path : str | Path, netlist_output_dir : str | Path, raw_circuit_filename : Path | str, entry_point_filename : str | Path, tmp_log_dir : Path | str, timeout : float, dialect : str) -> List:

    # Direct all prints in this worker execution to the UI log queue for the assigned core slot
    stream = WorkerStdoutStream(slot_id, log_queue)
    sys.stdout = stream
    sys.stderr = stream

    # Clear previous output from this UI slot before starting a new run
    log_queue.put((slot_id, "__CLEAR__"))

    # Set working directory for the worker process
    working_path = Path(entry_point_filename).parent.resolve()
    os.chdir(working_path)

    defect_id = defect.get_info()["defect_record"]["id"]
    tmp_log_file = f"{tmp_log_dir}/{defect_id}_log.txt"

    print(f"[CampaignDirector::execute_simulation] Starting defect simulation @{defect_id}...\n")

    simulator_engine = SimulatorEngine(ngspice_path, tmp_log_file, timeout)

    defected_entry_point_filename = _prepare_defect_simulation(defect, circuit_path, netlist_output_dir, raw_circuit_filename, entry_point_filename)

    try:
        simulation_result = simulator_engine.simulate(defected_entry_point_filename, dialect)
        print(f"\n[CampaignDirector::execute_simulation] Simulation @{defect_id} completed successfully\n")
        return simulation_result
    except Exception as e:
        print(f"\n\nDebug: exception in simulation: {e}\n\n")
        return f"[SIMULATION ERROR] Unable to execute simulation @{defect_id}: {e}"


# A worker must not outlive the campaign nor react to the keyboard by itself.
def _isolate_worker(parent_pid : int):
    # Ctrl-C reaches every process of the terminal: only the director handles it, and stops the workers. A worker that
    # reacted on its own could hand back the log of an interrupted simulation as if it were a result.
    try:
        signal.pthread_sigmask(signal.SIG_BLOCK, {signal.SIGINT})
    except (AttributeError, ValueError, OSError):
        pass
    # If the director is killed, the system stops the worker too (Linux): no simulation of an abandoned campaign keeps
    # running and writing the temporary files that a resumed campaign uses.
    try:
        import ctypes
        libc = ctypes.CDLL("libc.so.6", use_errno=True)
        libc.prctl(1, int(signal.SIGKILL), 0, 0, 0)        # PR_SET_PDEATHSIG
        if os.getppid() != parent_pid:
            os._exit(1)
    except Exception:
        pass


# Nothing a headless worker prints (Python, EDACurry or the simulator library) may reach the output of the campaign
def _silence_worker_output():
    devnull = os.open(os.devnull, os.O_WRONLY)
    os.dup2(devnull, 1)
    os.dup2(devnull, 2)
    sys.stdout = open(os.devnull, "w")
    sys.stderr = sys.stdout


# Worker process of the campaign. It receives one task at a time, (target, defect or None, entry point or None, log
# file, time-out), and tells the director each step, so that the director always knows what was being done if the
# process stops: "received", then "simulating" once injection and files are done and the simulator starts, then "done"
# with the log. An error before the simulator starts is "not_attempted": no simulation ran for that defect.
def _campaign_worker(slot_id : int, conn, log_queue, parent_pid : int, ngspice_path : Path | str, circuit_path : str | Path, netlist_output_dir : str | Path, raw_circuit_filename : Path | str, entry_point_filename : str | Path, dialect : str):
    try:
        _isolate_worker(parent_pid)
        # One thread per simulation: parallelism comes from the workers (see SimulatorEngine.tool_commands)
        os.environ["OMP_NUM_THREADS"] = "1"
        if log_queue is not None:
            # Direct all prints in this worker to the UI log queue for the assigned core slot
            stream = WorkerStdoutStream(slot_id, log_queue)
            sys.stdout = stream
            sys.stderr = stream
        else:
            _silence_worker_output()

        # Set working directory for the worker process
        os.chdir(Path(entry_point_filename).parent.resolve())
        conn.send(("ready", os.getpid()))

        while True:
            try:
                task = conn.recv()
            except (EOFError, OSError):
                return
            if task is None:
                return
            target, defect, entry_point, tmp_log_file, timeout = task
            conn.send(("received", target))
            if log_queue is not None:
                # Clear previous output from this UI slot before starting a new run
                log_queue.put((slot_id, "__CLEAR__"))
            print(f"[CampaignDirector::campaign_worker] Starting simulation @{target}...\n")

            try:
                if defect is not None:
                    entry_point = _prepare_defect_simulation(defect, circuit_path, netlist_output_dir, raw_circuit_filename, entry_point_filename)
                # EDACurry is imported by this module before the simulator library is loaded here: in the opposite
                # order the two libraries clash and the netlist parser crashes.
                simulator_engine = SimulatorEngine(ngspice_path, tmp_log_file, timeout)
            except Exception as e:
                conn.send(("not_attempted", target, f"{type(e).__name__}: {e}".strip(), traceback.format_exc()))
                continue

            conn.send(("simulating", target))
            started = time.monotonic()
            try:
                simulation_result = simulator_engine.simulate(entry_point, dialect)
                duration = simulator_engine.last_duration or (time.monotonic() - started)
                conn.send(("done", target, simulation_result, bool(simulator_engine.fatal_exit), duration))
                print(f"\n[CampaignDirector::campaign_worker] Simulation @{target} completed\n")
            except Exception as e:
                # The simulator started: this is a simulation that gave no result, with whatever it logged
                text = f"[SIMULATION ERROR] Unable to execute simulation @{target}: {e}\n{simulator_engine.get_log()}"
                conn.send(("done", target, text, True, time.monotonic() - started))
            if simulator_engine.fatal_exit:
                # After a controlled exit the state of the library is unreliable: a fresh process takes the next defect
                conn.send(("exiting", "simulator exit"))
                return
    except BaseException:
        try:
            conn.send(("crashed", traceback.format_exc()))
        except Exception:
            pass
        raise


# Child process that loads the simulator library only to read its version and where it was loaded from
def _version_worker(conn, ngspice_path : Path | str):
    version, library = None, None
    try:
        _silence_worker_output()
        engine = SimulatorEngine(ngspice_path, os.devnull, 60)
        version = engine.get_version()
        try:
            with open("/proc/self/maps", "r") as maps:
                for line in maps:
                    if "ngspice" in line.rsplit("/", 1)[-1]:
                        library = line.split(None, 5)[-1].strip()
                        break
        except OSError:
            pass
    except Exception:
        pass
    conn.send((version, library))


# Version of the ngspice library and the file it is loaded from, read in a child process so that the library is never
# loaded in the director itself. (None, None) if it cannot be loaded.
def query_ngspice_version(ngspice_path : Path | str, wait : float = 60.0) -> tuple:
    ctx = mp.get_context("spawn")
    receiver, sender = ctx.Pipe(duplex=False)
    process = ctx.Process(target=_version_worker, args=(sender, ngspice_path), daemon=True)
    process.start()
    sender.close()
    answer = (None, None)
    try:
        if receiver.poll(wait):
            answer = receiver.recv()
    except (EOFError, OSError):
        pass
    process.join(5)
    if process.is_alive():
        process.kill()
        process.join()
    receiver.close()
    return answer


if App is not None:

    class SimulationDashboard(App):
        # Textual dashboard for per-process terminal output separation
        CSS = """
        Grid {
            grid-size: 2;
            grid-gutter: 1;
            padding: 1;
        }
        RichLog {
            border: round green;
            height: 100%;
        }
        """

        def __init__(self, cpu_count: int, log_queue: mp.Queue):
            super().__init__()
            self._cpu_count = cpu_count
            self._log_queue = log_queue
            self._logs = {}
            # Functions set by the campaign and read here, on the UI thread: the current status text, and whether the
            # campaign has ended. A title set from the campaign thread did not always reach the screen, and advanced
            # only in the order in which the defects had been submitted.
            self.progress_text = None
            self.finished = None

        def compose(self) -> ComposeResult:
            yield Header(show_clock=True)
            with Grid():
                for i in range(self._cpu_count):
                    log_widget = RichLog(highlight=True, markup=False, wrap=True)
                    log_widget.border_title = f"Worker Core #{i}"
                    self._logs[i] = log_widget
                    yield log_widget
            yield Footer()

        def on_mount(self) -> None:
            # Check for new messages from workers every 50ms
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

            if self.progress_text is not None:
                text = self.progress_text()
                if text != self.title:
                    self.title = text
            # Terminate the UI on completion
            if self.finished is not None and self.finished():
                self.exit()

else:
    SimulationDashboard = None


class SystemScanner:
    _cpu_count : int = None                 # CPU cores

    def __init__(self):
        self._cpu_count = os.cpu_count()
        if self._cpu_count is None:
            raise ValueError("[SystemScanner] Initialization error: unable to determine the number of CPU cores")

    def get_cpu_count(self):
        return self._cpu_count


# Signals that stop a process from outside (a user, a shutdown, the out-of-memory killer): a worker ended by one of them,
# without the time-out log of its watchdog, says nothing about the defect it was simulating
_STOP_SIGNALS = {getattr(signal, name) for name in ("SIGTERM", "SIGINT", "SIGHUP", "SIGQUIT", "SIGKILL") if hasattr(signal, name)}


# One simulation to run: a defect to inject, or an entry point to simulate as it is (the golden simulation)
class _Task:
    def __init__(self, target : str, defect, entry_point, log_file : Path):
        self.target = target
        self.defect = defect
        self.entry_point = entry_point
        self.log_file = Path(log_file)
        self.restarts = 0                   # times the task was given again after its worker was stopped


# A worker process as the director sees it
class _Worker:
    def __init__(self, slot : int, process, conn):
        self.slot = slot
        self.process = process
        self.conn = conn
        self.state = "starting"             # starting -> idle <-> busy; exiting (it said it will stop); dead
        self.task = None
        self.phase = None                   # assigned -> preparing -> simulating
        self.simulating_since = None
        self.crash_text = None


def outcome_text(simulated : int, incomplete : int, timeouts : int, crashes : int, not_attempted : int) -> str:
    return (f"{simulated} simulated, {incomplete} of them without all the compared measurements, {timeouts} time-outs, "
            f"{crashes} simulator crashes, {not_attempted} not simulated")


# Counters of a campaign, for the dashboard title and the headless progress lines
class _Progress:
    def __init__(self, total : int, reused : int = 0):
        self.total = total
        self.reused = reused
        self.completed = 0                  # simulations that ran to their end
        self.incomplete = 0                 # of which: without a value for one or more of the compared measurements
        self.timeouts = 0
        self.simulation_errors = 0
        self.not_attempted = 0
        self.started = time.monotonic()

    def record(self, result : dict):
        if result.get("simulation_attempted") is False:
            self.not_attempted += 1
        elif result.get("timeout_limit_exceeded"):
            self.timeouts += 1
        elif result.get("simulation_error"):
            self.simulation_errors += 1
        else:
            self.completed += 1
            if result.get("incomplete"):
                self.incomplete += 1

    @property
    def simulated_now(self) -> int:
        return self.completed + self.timeouts + self.simulation_errors + self.not_attempted

    @property
    def processed(self) -> int:
        return self.reused + self.simulated_now

    def elapsed(self) -> float:
        return time.monotonic() - self.started

    def title(self) -> str:
        return f"Campaign Status: {min(self.processed, self.total)}/{self.total} processed"

    # The outcomes of the simulations of this run. A simulation that the solver abandons (e.g. "timestep too small")
    # ends normally for the simulator library: it is counted as simulated, and among those without all the compared
    # measurements, which the analysis will report as unknown. A crash is a simulator process that died.
    def outcome_text(self) -> str:
        return outcome_text(self.completed, self.incomplete, self.timeouts, self.simulation_errors, self.not_attempted)

    def line(self, running : int) -> str:
        text = (f"{self.processed}/{self.total} defects processed ({self.outcome_text()}")
        if self.reused:
            text += f", {self.reused} reused"
        text += f"), {running} running, elapsed {format_hms(self.elapsed())}"
        left = self.total - self.processed
        if self.simulated_now > 0 and left > 0:
            text += f", about {format_hms(self.elapsed() / self.simulated_now * left)} left"
        return text


class CampaignDirector:
    _defect_universe : List[DefectModel]
    _ngspice_path : Path | str
    _circuit_path : str | Path
    _netlist_dir : Path | str
    _raw_circuit_filename : Path | str
    _entry_point_filename : Path | str
    _tmp_log_dir : Path | str
    _cpu_count : int
    _manager : mp.Manager
    _dashboard_app : SimulationDashboard

    # results_dir: folder of the per-defect result files; with it every result is written as soon as it arrives.
    # cmp_vars: measurements compared by the test; the golden simulation must produce at least one of them.
    # workers: number of worker processes (default: one per CPU core). headless: no dashboard, plain progress lines
    # (default: automatic, when there is no terminal). progress_interval: seconds between two progress lines.
    # selection: the defects of the universe that run() simulates (default: all of them). The second pass of a campaign
    # uses it: its signature covers the whole universe, its results only the selected defects.
    # restart_option: the command-line option that archives the results folder, for the messages to the user.
    def __init__(self, defect_universe : List[DefectModel], ngspice_path : Path | str, circuit_path : str | Path, netlist_dir : str | Path, raw_circuit_filename : Path | str, entry_point_filename : Path | str, tmp_log_dir : Path | str,
                 results_dir : Path | str = None, cmp_vars : List[str] = None, workers : int = None, headless : bool = None, progress_interval : float = 30.0,
                 selection : List[DefectModel] = None, restart_option : str = "--restart"):
        print("[CampaignDirector] Initializing campaign director...")
        if defect_universe is None:
            raise ValueError("[CampaignDirector] Initialization error: no defect universe has been provided")
        self._defect_universe = defect_universe
        if ngspice_path is None:
            raise ValueError("[CampaignDirector] Initialization error: no path for ngspice library has been provided")
        self._ngspice_path = ngspice_path
        if circuit_path is None:
            raise ValueError("[CampaignDirector] Initialization error: no netlist has been provided")
        self._circuit_path = circuit_path
        if netlist_dir is None:
            raise ValueError("[CampaignDirector] Initialization error: no ngspice netlist output directory has been provided")
        self._netlist_dir = netlist_dir
        if raw_circuit_filename is None:
            raise ValueError("[CampaignDirector] Initialization error: no netlist filename has been provided")
        self._raw_circuit_filename = raw_circuit_filename
        if entry_point_filename is None:
            raise ValueError("[CampaignDirector] Initialization error: no entry point filename has been provided")
        self._entry_point_filename = entry_point_filename
        if tmp_log_dir is None:
            raise ValueError("[CampaignDirector] Initialization error: no log directory for divergent simulations has been provided")
        self._tmp_log_dir = tmp_log_dir
        self._cpu_count = SystemScanner().get_cpu_count()
        if self._cpu_count is None:
            raise ValueError("[CampaignDirector] Initialization error: unable to initialize process pool")
        if workers is not None and int(workers) < 1:
            raise ValueError("[CampaignDirector] Initialization error: the number of workers must be at least 1")
        self._worker_count = int(workers) if workers is not None else self._cpu_count
        self._results_dir = Path(results_dir).resolve() if results_dir is not None else None
        self._cmp_vars = list(cmp_vars) if cmp_vars else []
        # Compared measurements that the golden simulation produces: a defect simulation without one of them is
        # counted apart in the progress lines. Until a golden simulation is known, all of them.
        self._compared_vars = list(self._cmp_vars)
        self._selection = list(selection) if selection is not None else None
        self._restart_option = restart_option
        self.headless = self._decide_headless(headless)
        self._progress_interval = float(progress_interval)
        self._manager = None
        self._dashboard_app = None
        self._store = None
        self._workers = []
        self._startup_failures = 0
        self._stopping = threading.Event()
        self._handlers_installed = False
        self._print_progress = self.headless
        self._last_progress_line = 0.0
        self._campaign_meta = None
        self._backstop_margin = None            # seconds; None: 30 s or a quarter of the time-out, whichever is longer
        self._interrupted_by = None             # signal that asked to stop the campaign, if any

    # The dashboard needs Textual and an interactive terminal; otherwise the campaign runs headless (batch, nohup, logs)
    @staticmethod
    def _decide_headless(requested) -> bool:
        if requested:
            return True
        if SimulationDashboard is None:
            return True
        try:
            return not (sys.stdout.isatty() and sys.stdin.isatty())
        except Exception:
            return True

    # Metadata of the last campaign run by run(), as stored on disk (signature, time-out, simulator version, counts)
    def get_campaign_meta(self):
        return self._campaign_meta

    def _clean_tmp_files(self, remove_logs_dir):
        # Cleaning tmp files generated during the analysis
        # Every tmp file starts with @
        print("[CampaignDirector::clean_tmp_files] Cleaning up temporary files...")
        # The temporary files are written next to the entry point; the folder above the logs is where earlier
        # versions looked for them
        dut_dirs = []
        for candidate in (Path(self._entry_point_filename).parent, Path(self._tmp_log_dir).parent):
            if candidate not in dut_dirs and candidate.is_dir():
                dut_dirs.append(candidate)
        for dut_dir in dut_dirs:
            for content in os.scandir(dut_dir):
                if content.is_file() and content.name.startswith("@"):
                    try:
                        os.remove(content)
                        print(f"[CampaignDirector::clean_tmp_files] {content.name} successfully removed")
                    except Exception as e:
                        print(f"[CampaignDirector::clean_tmp_files] Unable to remove {content.name}: {e}\n")
        print("[CampaignDirector::clean_tmp_files] Temporary files have been removed\n")
        # Cleaning up tmp_logs dir
        try:
            if remove_logs_dir and Path(self._tmp_log_dir).exists():
                print("[CampaignDirector::clean_tmp_files] Cleaning up temporary logs directory...")
                shutil.rmtree(self._tmp_log_dir)
                print(f"[CampaignDirector::clean_tmp_files] {self._tmp_log_dir} successfully removed")
        except Exception as e:
            print(f"[CampaignDirector::clean_tmp_files] Unable to remove {self._tmp_log_dir}: {e}\n")

    # Stop every worker process. graceful: tell the idle ones to end, as at the normal end of a campaign.
    def _stop_workers(self, graceful : bool = False):
        workers, self._workers = self._workers, []
        for worker in workers:
            if graceful and worker.task is None and worker.process.is_alive():
                try:
                    worker.conn.send(None)
                except Exception:
                    pass
            elif worker.process.is_alive():
                worker.process.terminate()
        deadline = time.monotonic() + 3.0
        for worker in workers:
            worker.process.join(max(0.0, deadline - time.monotonic()))
            if worker.process.is_alive():
                worker.process.kill()
                worker.process.join()
            try:
                worker.conn.close()
            except Exception:
                pass

    def _cleanup(self):
        # Shutdown executor and terminate all running child processes immediately.
        # From here on nothing is recorded: a worker stopped by this cleanup must not become the result of a defect.
        self._stopping.set()
        had_work = bool(self._workers) or self._manager is not None
        self._stop_workers()
        if self._manager is not None:
            try:
                self._manager.shutdown()
            except Exception:
                pass
            self._manager = None
        # Clean tmp files
        if had_work:
            self._clean_tmp_files(True)

    def _signal_handler(self, signum, frame):
        # Handle termination signals and force shutdown. The results written so far stay on disk.
        # Only what is safe at any point of the program is done here. Nothing is printed: the signal may arrive in the
        # middle of a print. Further signals are ignored: whoever stops a process group sends the signal twice to its
        # leader, and the second one would interrupt the shutdown. The exit raised here unwinds the campaign, which
        # stops its workers, removes the temporary files and closes the campaign metadata on its way out.
        for stop_signal in (signal.SIGINT, signal.SIGTERM):
            try:
                signal.signal(stop_signal, signal.SIG_IGN)
            except (ValueError, OSError):
                pass
        self._interrupted_by = signum
        self._stopping.set()
        sys.exit(1)

    # Register cleanup and signal handlers in the main execution flow
    def _install_handlers(self):
        if self._handlers_installed:
            return
        self._handlers_installed = True
        atexit.register(self._cleanup)
        try:
            signal.signal(signal.SIGINT, self._signal_handler)
            signal.signal(signal.SIGTERM, self._signal_handler)
        except ValueError:
            # Avoid crashing if invoked in a sub-thread
            pass

    def _check_stop(self):
        if self._stopping.is_set():
            raise CampaignInterrupted("[CampaignDirector] Campaign interrupted: the results written so far are kept")

    def _say(self, text : str):
        # Plain progress line: no cursor movement nor colours, one line per message, safe for nohup and log files
        if self._print_progress:
            print(f"[CampaignDirector] {text}", flush=True)

    # ==================================================================================================================
    # SCHEDULER
    # ==================================================================================================================

    def _spawn_worker(self, ctx, slot : int, log_queue, dialect : str) -> _Worker:
        director_conn, worker_conn = ctx.Pipe(duplex=True)
        process = ctx.Process(
            target=_campaign_worker,
            args=(slot, worker_conn, log_queue, os.getpid(), self._ngspice_path, self._circuit_path, self._netlist_dir,
                  self._raw_circuit_filename, self._entry_point_filename, dialect),
            daemon=True,
        )
        process.start()
        worker_conn.close()
        return _Worker(slot, process, director_conn)

    @staticmethod
    def _exit_description(process) -> str:
        code = process.exitcode
        if code is None:
            return "still running"
        if code < 0:
            try:
                return f"signal {signal.Signals(-code).name}"
            except ValueError:
                return f"signal {-code}"
        return f"exit code {code}"

    @staticmethod
    def _read_log(path : Path):
        try:
            with open(path, "r", encoding="utf-8", errors="ignore") as f:
                return f.read()
        except OSError:
            return None

    @staticmethod
    def _make_result(target : str, timed_out : bool, text : str, timeout, attempted : bool = True,
                     simulation_error : bool = False, duration = None, error : str = None, **extra) -> dict:
        # "target", "timeout_limit_exceeded" and "simulation_result" are the keys every reader of a result knows; the
        # others add what happened. simulation_attempted false: nothing was simulated for the defect (error while
        # injecting or writing its files), so it stays unsimulated and is not an "unknown" (Rule 3.3f, NOTES 1 and 2).
        # simulation_error true: the simulator started and stopped without completing.
        result = {
            "target": target,
            "timeout_limit_exceeded": bool(timed_out),
            "simulation_result": text if text is not None else "",
            "simulation_attempted": bool(attempted),
            "simulation_error": bool(simulation_error),
            "timeout_s": timeout,
            "duration_s": round(float(duration), 3) if duration is not None else None,
        }
        if error:
            result["error"] = error
        result.update({name: value for name, value in extra.items() if value is not None})
        return result

    def _remove_task_tmp_files(self, task : _Task):
        # The two temporary files of a defect are of no use once its result is known
        if task.defect is None:
            return
        for name in _simulation_tmp_files(task.target, self._circuit_path, self._entry_point_filename):
            try:
                os.remove(name)
            except OSError:
                pass

    def _finish_task(self, worker : _Worker, result : dict, on_result):
        task = worker.task
        worker.task = None
        worker.phase = None
        worker.simulating_since = None
        if worker.state == "busy":
            worker.state = "idle"
        self._remove_task_tmp_files(task)
        on_result(result)

    # Read what a worker has sent
    def _drain_worker(self, worker : _Worker, timeout, on_result):
        while True:
            try:
                if not worker.conn.poll():
                    return
                message = worker.conn.recv()
            except (EOFError, OSError, ValueError):
                return
            kind = message[0]
            if kind == "ready":
                self._startup_failures = 0
                if worker.state == "starting":
                    worker.state = "idle"
            elif kind == "received":
                worker.phase = "preparing"
            elif kind == "simulating":
                worker.phase = "simulating"
                worker.simulating_since = time.monotonic()
            elif kind == "done" and worker.task is not None and worker.task.target == message[1]:
                _, target, text, simulation_error, duration = message
                self._finish_task(worker, self._make_result(target, False, text, timeout, simulation_error=simulation_error, duration=duration,
                                                            worker_restarts=worker.task.restarts or None), on_result)
            elif kind == "not_attempted" and worker.task is not None and worker.task.target == message[1]:
                _, target, error, details = message
                self._finish_task(worker, self._make_result(target, False, "", timeout, attempted=False, error=error, error_details=details,
                                                            worker_restarts=worker.task.restarts or None), on_result)
            elif kind == "exiting":
                worker.state = "exiting"
            elif kind == "crashed":
                worker.crash_text = message[1]

    # A worker process has ended. Whatever it was doing gets a stated outcome; the campaign goes on.
    def _handle_worker_end(self, worker : _Worker, pending, timeout, on_result):
        worker.process.join(1)
        how = self._exit_description(worker.process)
        try:
            worker.conn.close()
        except Exception:
            pass
        worker.state = "dead"
        task = worker.task
        if task is None:
            return
        log_text = self._read_log(task.log_file)
        last_line = log_text.rstrip().rsplit("\n", 1)[-1] if log_text else ""
        code = worker.process.exitcode
        stopped_from_outside = code is not None and code < 0 and -code in _STOP_SIGNALS
        restarts = task.restarts or None
        if last_line.startswith(SimulatorEngine.TIMEOUT_MARKER):
            # The watchdog saved the partial log and stopped the process: a time-out, judged by the watchdog alone on
            # the real duration of this simulation
            result = self._make_result(task.target, True, log_text, timeout, duration=timeout, worker_restarts=restarts)
        elif (worker.phase == "assigned" or stopped_from_outside) and task.restarts < 2:
            # The process stopped before it took the task (e.g. it was leaving after a simulator exit), or something
            # outside the campaign stopped it: neither is an outcome of this defect, so another worker takes it. If the
            # whole campaign is being stopped, the director stops too and the defect simply has no result yet.
            task.restarts += 1
            worker.task = None
            self._remove_task_tmp_files(task)
            pending.appendleft(task)
            return
        elif worker.phase == "simulating":
            # The simulator had started: a simulation was attempted and gave no result
            text = (f"[SIMULATION ERROR] The simulator process stopped unexpectedly ({how}) while simulating @{task.target}: "
                    f"the simulation gave no result.")
            if log_text:
                text += "\n" + log_text
            duration = time.monotonic() - worker.simulating_since if worker.simulating_since else None
            result = self._make_result(task.target, False, text, timeout, simulation_error=True, duration=duration, error=f"simulator process stopped ({how})", worker_exit=how, worker_restarts=restarts)
        else:
            error = f"The worker process stopped unexpectedly ({how}) before the simulation of @{task.target} started"
            result = self._make_result(task.target, False, "", timeout, attempted=False, error=error, error_details=worker.crash_text, worker_exit=how, worker_restarts=restarts)
        self._finish_task(worker, result, on_result)

    # Run the tasks on the worker processes and call on_result(result) for each, as soon as it is known. The director
    # gives one task at a time to each worker, so it always knows which defect a process that stops was working on.
    def _run_tasks(self, tasks : list, timeout, dialect : str, workers : int, on_result, log_queue = None, on_tick = None):
        if not tasks:
            return
        ctx = mp.get_context("spawn")
        os.makedirs(self._tmp_log_dir, exist_ok=True)
        pending = collections.deque(tasks)
        count = max(1, min(int(workers), len(tasks)))
        # Last resort if a watchdog does not fire (it never should): measured, like the watchdog, from the real start
        # of the simulation, with a wide margin so that the watchdog always comes first
        margin = self._backstop_margin if self._backstop_margin is not None else max(30.0, 0.25 * float(timeout))
        backstop = float(timeout) + margin
        self._startup_failures = 0
        self._workers = [self._spawn_worker(ctx, slot, log_queue, dialect) for slot in range(count)]
        completed_normally = False
        try:
            while pending or any(worker.task is not None for worker in self._workers):
                self._check_stop()
                for index, worker in enumerate(self._workers):
                    if worker.state == "dead" and pending:
                        self._workers[index] = worker = self._spawn_worker(ctx, worker.slot, log_queue, dialect)
                    if worker.state == "idle" and pending:
                        task = pending.popleft()
                        # A log left by an earlier run would be read as the time-out of this simulation
                        try:
                            os.remove(task.log_file)
                        except OSError:
                            pass
                        try:
                            worker.conn.send((task.target, task.defect, task.entry_point, str(task.log_file), timeout))
                        except (OSError, ValueError):
                            pending.appendleft(task)
                            continue
                        worker.task = task
                        worker.state = "busy"
                        worker.phase = "assigned"

                waitables = []
                for worker in self._workers:
                    if worker.state != "dead":
                        waitables.append(worker.conn)
                        waitables.append(worker.process.sentinel)
                if waitables:
                    mp_connection.wait(waitables, timeout=0.5)
                else:
                    time.sleep(0.1)

                for worker in self._workers:
                    if worker.state == "dead":
                        continue
                    self._drain_worker(worker, timeout, on_result)
                    if not worker.process.is_alive():
                        self._drain_worker(worker, timeout, on_result)
                        # A process stopped by an interruption of the campaign is not an outcome
                        self._check_stop()
                        if worker.state == "starting":
                            self._startup_failures += 1
                            if self._startup_failures >= 3:
                                raise CampaignError(f"[CampaignDirector] The worker processes cannot start ({self._exit_description(worker.process)}"
                                                    f"{': ' + worker.crash_text.strip().splitlines()[-1] if worker.crash_text else ''}). Campaign stopped")
                        self._handle_worker_end(worker, pending, timeout, on_result)
                    elif worker.phase == "simulating" and time.monotonic() - worker.simulating_since > backstop:
                        task = worker.task
                        worker.process.kill()
                        worker.process.join()
                        text = (self._read_log(task.log_file) or "") + f"\n{SimulatorEngine.TIMEOUT_MARKER} {timeout} seconds timeout exceeded."
                        result = self._make_result(task.target, True, text, timeout, duration=time.monotonic() - worker.simulating_since,
                                                   timeout_source="director: the simulator watchdog did not stop the simulation")
                        self._finish_task(worker, result, on_result)
                        self._handle_worker_end(worker, pending, timeout, on_result)
                if on_tick is not None:
                    on_tick()
            completed_normally = True
        finally:
            self._stop_workers(graceful=completed_normally)

    # ==================================================================================================================
    # CAMPAIGN
    # ==================================================================================================================

    def _execute_campaign_tasks(self, defects : list, timeout: float, dialect : str, report_holder: dict, error_holder: list, log_queue: mp.Queue, progress : _Progress, keep_results : bool = True):
        # Routine that runs the simulations of the defects: in a worker thread while Textual handles the UI, or directly
        # in headless mode
        try:
            tasks = [_Task(_id_of(defect), defect, None, Path(self._tmp_log_dir) / f"{_id_of(defect)}_log.txt") for defect in defects]
            last_printed = [None]

            def on_result(result):
                # Written at once: an interrupted campaign keeps every simulation already done
                if self._store is not None:
                    self._store.write_result(result)
                summary = self._summarize(result)
                report_holder[result["target"]] = result if keep_results else summary
                progress.record(summary)
                if result.get("simulation_attempted") is False:
                    self._say(f"{result['target']}: not simulated ({result.get('error')})")
                elif result.get("timeout_limit_exceeded"):
                    self._say(f"{result['target']}: time-out after {result.get('timeout_s')} s")
                elif result.get("simulation_error"):
                    self._say(f"{result['target']}: the simulator stopped without a result ({result.get('error') or 'see the log in the result file'})")
                elif summary.get("incomplete"):
                    self._say(f"{result['target']}: simulation ended without all the compared measurements (the solver gave up, "
                              f"or a measurement failed: see the log in the result file)")

            def on_tick():
                since_last = time.monotonic() - self._last_progress_line
                if not self._print_progress or since_last < self._progress_interval:
                    return
                # Nothing new: one line every five minutes shows that the campaign is alive
                if progress.processed == last_printed[0] and since_last < max(self._progress_interval, 300.0):
                    return
                last_printed[0] = progress.processed
                self._last_progress_line = time.monotonic()
                self._say(progress.line(sum(1 for worker in self._workers if worker.task is not None)))

            self._run_tasks(tasks, timeout, dialect, self._worker_count, on_result, log_queue, on_tick)
        except BaseException as e:
            error_holder.append(e)

    # Simulate the defects (default: the whole universe) and return their results, in the order of the defects. With a
    # results folder each result is also written as soon as it arrives; keep_results false then returns the results
    # without their logs, which stay on disk only (the logs of a large campaign do not fit in memory).
    # report: a dictionary to fill with the results by defect id as they arrive (it keeps them if the campaign stops).
    def run_campaign(self, timeout : int, dialect : str, defects : List[DefectModel] = None, reused : int = 0, keep_results : bool = True, report : dict = None):
        print("[CampaignDirector::run_campaign] Running campaign...")
        defects = list(self._defect_universe if defects is None else defects)
        report = {} if report is None else report
        errors = []
        self._stopping.clear()
        self._install_handlers()
        if self._results_dir is not None and self._store is None:
            self._store = CampaignStore(self._results_dir)
            self._results_dir.mkdir(parents=True, exist_ok=True)

        # Stale files of an interrupted run: temporary netlists, and logs that would be read as time-outs
        self._clean_tmp_files(True)

        progress = _Progress(len(defects) + reused, reused)
        workers = max(1, min(self._worker_count, len(defects))) if defects else 0
        self._last_progress_line = time.monotonic()
        self._print_progress = self.headless

        if not defects:
            print("[CampaignDirector::run_campaign] No defect to simulate")
        elif self.headless:
            self._say(f"simulating {len(defects)} defects on {workers} worker processes, one simulator thread each, time-out {timeout} s (headless)")
            self._execute_campaign_tasks(defects, timeout, dialect, report, errors, None, progress, keep_results)
        else:
            ctx = mp.get_context("spawn")
            self._manager = ctx.Manager()
            log_queue = self._manager.Queue()

            self._dashboard_app = SimulationDashboard(
                cpu_count=workers,
                log_queue=log_queue
            )
            self._dashboard_app.title = progress.title()
            self._dashboard_app.progress_text = progress.title

            # Run the simulations in background thread to let Textual own the main event loop
            campaign_thread = threading.Thread(
                target=self._execute_campaign_tasks,
                args=(defects, timeout, dialect, report, errors, log_queue, progress, keep_results),
                daemon=True
            )
            self._dashboard_app.finished = lambda: not campaign_thread.is_alive()
            campaign_thread.start()

            # Start Textual UI (blocking on main thread)
            try:
                self._dashboard_app.run()
            except BaseException:
                # Without its dashboard this run is over: stop the simulations too
                self._stopping.set()
                campaign_thread.join()
                raise
            finally:
                self._dashboard_app = None
            if campaign_thread.is_alive():
                # The dashboard was closed before the end: the campaign goes on with plain progress lines
                self._print_progress = True
                self._say("dashboard closed: the campaign continues (an interruption keeps the results written so far)")
            campaign_thread.join()

            self._manager.shutdown()
            self._manager = None

        if errors:
            if isinstance(errors[0], (SystemExit, CampaignInterrupted)):
                print(f"\n[CampaignDirector] Interrupted{f' by signal {self._interrupted_by}' if self._interrupted_by else ''}. "
                      f"Processes terminated; the {len(report)} results of this run are on disk", flush=True)
            else:
                print(f"[CampaignDirector::run_campaign] An error occurred during campaign: {errors[0]}")
            self._clean_tmp_files(True)
            raise errors[0]

        if defects and self._print_progress:
            self._say(f"campaign completed in {format_hms(progress.elapsed())}: {progress.outcome_text()}")
        print("[CampaignDirector::run_campaign] Campaign completed\n")

        self._clean_tmp_files(True)

        return [report[_id_of(defect)] for defect in defects if _id_of(defect) in report]


    # ==================================================================================================================
    # GOLDEN SIMULATION
    # ==================================================================================================================

    # ngspice netlist of the defect-free circuit
    def _golden_netlist(self, circuit : edacurry.Circuit) -> str:
        ngspice_netlist, warnings = edacurry.write_ngspice(circuit)
        if not ngspice_netlist:
            raise Exception("[CampaignDirector::run_golden_simulation] Unable to generate defected ngspice compatible netlist")

        if warnings:
            print("[CampaignDirector::run_golden_simulation] Warnings from EDACurry ngspice backend:\n")
            for warning in warnings:
                print(warning)
            print("\n")
        return ngspice_netlist

    # Why a golden report cannot be the reference of a campaign, or None if it can. The detection of every defect
    # compares its measurements with those of this simulation: a golden run that failed, timed out or measured nothing
    # would leave every defect undetected, or unknown, without any of them having been tested (Rules 3.3a, 3.3d, 3.3f).
    def _golden_problem(self, report : dict):
        if not isinstance(report, dict):
            return "it gave no report"
        if report.get("simulation_attempted") is False:
            return f"it could not be started ({report.get('error')})"
        if report.get("timeout_limit_exceeded"):
            return f"it exceeded the time-out of {report.get('timeout_s', '?')} s"
        if report.get("simulation_error"):
            return f"the simulator stopped without completing it ({report.get('error') or 'fatal error of the simulator'})"
        text = report.get("simulation_result") or ""
        if not text.strip():
            return "its log is empty"
        if self._cmp_vars and not any(extract_metric_value(text, var) is not None for var in self._cmp_vars):
            return f"none of the compared measurements ({', '.join(self._cmp_vars)}) is in its output"
        return None

    def _golden_missing_measures(self, report : dict) -> list:
        text = report.get("simulation_result") or ""
        return [var for var in self._cmp_vars if extract_metric_value(text, var) is None]

    # Execute a golden simulation to extract data from the defect-free netlist.
    # It raises GoldenSimulationError, with the last lines of the log, if the simulation gives no valid reference.
    def run_golden_simulation(self, circuit : edacurry.Circuit, timeout : int, dialect : str):

        print("[CampaignDirector::run_golden_simulation] Running golden simulation...")
        return self._simulate_golden(self._golden_netlist(circuit), timeout, dialect)

    # Write the two temporary files of the golden simulation: the defect-free netlist and an entry point that includes it
    # in place of the netlist under test. Returns the name of that entry point.
    def _write_golden_files(self, ngspice_netlist : str) -> str:

        # Temporary file next to the entry point (see _prepare_defect_simulation).
        circuit_path, entry_point = _simulation_tmp_files("golden_simulation", self._circuit_path, self._entry_point_filename)
        try:
            with open(circuit_path, "w") as f:
                f.write(ngspice_netlist)
        except Exception as e:
            raise Exception(f"[CampaignDirector::run_golden_simulation] Unable to write the entry point for the golden simulation: {e}\n")

        entry_point_content = None
        try:
            with open(self._entry_point_filename, "r") as file:
                entry_point_content = file.readlines()
        except Exception as e:
            raise Exception(f"[CampaignDirector::run_golden_simulation] Unable to read {self._entry_point_filename}: {e}")
        if not entry_point_content:
            raise Exception(f"[CampaignDirector::run_golden_simulation] Unable to access entry point file content")

        index = 0
        replaced = False
        while index < len(entry_point_content):
            line = "".join(entry_point_content[index].split())
            if f'.include"{self._raw_circuit_filename}"' in line or f'.inc"{self._raw_circuit_filename}"' in line:
                line = f'.include "{circuit_path}"\n'
                entry_point_content[index] = line
                replaced = True
                break
            index += 1
        if not replaced:
            raise Exception(f"[CampaignDirector::run_golden_simulation] {self._entry_point_filename} does not include "
                            f"\"{self._raw_circuit_filename}\": the golden simulation would not use the netlist under test")

        try:
            with open(entry_point, "w") as file:
                file.writelines(entry_point_content)
        except Exception as e:
            raise Exception(f"[CampaignDirector::run_golden_simulation] Unable write the new entry point for the golden simulation: {e}")
        return entry_point

    def _simulate_golden(self, ngspice_netlist : str, timeout : int, dialect : str):

        entry_point = self._write_golden_files(ngspice_netlist)

        # The golden simulation runs in a worker process like every defect: its watchdog then stops that process and
        # not the tool, and the director can say what happened. The worker sets its own working directory, so the
        # director does not change the working directory of the tool any more.
        tmp_log_file = Path(self._tmp_log_dir) / "golden_simulation_log.txt"
        reports = []
        self._stopping.clear()
        self._install_handlers()
        try:
            self._run_tasks([_Task(GOLDEN_TARGET, None, entry_point, tmp_log_file)], timeout, dialect, 1, reports.append)
        finally:
            self._clean_tmp_files(False)
        res = reports[0] if reports else None

        problem = self._golden_problem(res)
        if problem:
            log_text = (res or {}).get("simulation_result") or ""
            details = (res or {}).get("error_details")
            if details:
                log_text = f"{log_text}\n{details}" if log_text else details
            saved = ""
            if self._store is not None and log_text:
                try:
                    self._store.meta_dir.mkdir(parents=True, exist_ok=True)
                    with open(self._store.golden_failure_log_path, "w", encoding="utf-8") as f:
                        f.write(log_text)
                    saved = f"\nFull log: {self._store.golden_failure_log_path}"
                except OSError:
                    pass
            tail = "\n".join(log_text.splitlines()[-30:])
            raise GoldenSimulationError(
                f"[CampaignDirector::run_golden_simulation] FATAL ERROR: the defect-free (golden) simulation gave no valid reference: {problem}. "
                f"No defect has been simulated: without that reference no detection status can be assigned. "
                f"Last lines of its log:\n{tail}{saved}")
        return res


    # ==================================================================================================================
    # WHOLE CAMPAIGN ON DISK: SIGNATURE, GOLDEN, RESUME, INTEGRITY
    # ==================================================================================================================

    # Run the campaign in the results folder: golden simulation, then every defect that has no usable stored result,
    # each result written as it arrives. Stored results are reused only if the campaign signature is the same; with
    # another signature the campaign stops, unless restart is set: then the old folder is archived and the campaign
    # starts again. A stored time-out is simulated again when the time-out is now longer; a defect whose simulation
    # could not be attempted is tried again. Raises CampaignError with a message for the user.
    # Returns the campaign metadata (also written in the results folder).
    def run(self, circuit : edacurry.Circuit, timeout : int, dialect : str, restart : bool = False) -> dict:
        if self._results_dir is None:
            raise ValueError("[CampaignDirector::run] No results directory has been provided")
        print("[CampaignDirector::run] Preparing campaign...")
        self._install_handlers()
        store = CampaignStore(self._results_dir, self._restart_option)
        self._store = store
        identifiers = [_id_of(defect) for defect in self._defect_universe]
        if len(set(identifiers)) != len(identifiers):
            raise CampaignError("[CampaignDirector::run] Two defects have the same id: their results would overwrite each other")
        # A campaign may simulate a selection of its defect list (second pass). The signature still covers the whole
        # list: the selection can then change from one run to the next (e.g. more defects without a result in the first
        # pass) and the results already stored for it stay valid.
        selected = list(self._defect_universe if self._selection is None else self._selection)
        selected_ids = [_id_of(defect) for defect in selected]
        if self._selection is not None and (set(selected_ids) - set(identifiers) or len(set(selected_ids)) != len(selected_ids)):
            raise CampaignError("[CampaignDirector::run] The selection holds a defect twice, or a defect that is not in the defect universe")

        golden_netlist = self._golden_netlist(circuit)
        ngspice_version, ngspice_library = query_ngspice_version(self._ngspice_path)
        tool_dir = Path(__file__).resolve().parent.parent
        revision = tool_revision(tool_dir)
        sources = tool_sources_digest(tool_dir)
        signature, inputs = campaign_signature(self._defect_universe, self._circuit_path, golden_netlist, self._entry_point_filename,
                                               self._raw_circuit_filename, SimulatorEngine.tool_commands(dialect), dialect, ngspice_version)
        state, archived = store.open(signature, inputs, restart)
        meta = store.meta
        if archived is not None:
            print(f"[CampaignDirector::run] {self._restart_option}: the previous results have been moved to {archived}. Triage and review files derived "
                  f"from them (e.g. in the output folder) have not been touched and may no longer match the new campaign", flush=True)
        try:
            store.check_no_foreign_results(identifiers)
        except BaseException:
            store.unlock()
            raise

        previous_timeout = meta.get("timeout_s")
        if state == "resumed":
            print(f"[CampaignDirector::run] Resuming the campaign stored in {store.results_dir} (same signature {signature[:12]})", flush=True)
            first = (meta.get("sessions") or [{}])[0]
            if first.get("tool_sources_sha256") not in (None, sources) or first.get("tool_revision") not in (None, revision):
                print("[CampaignDirector::run] WARNING: the tool has changed since this campaign was started "
                      f"(revision {first.get('tool_revision')}, sources {str(first.get('tool_sources_sha256'))[:12]} then; "
                      f"revision {revision}, sources {str(sources)[:12]} now): the stored results come from the earlier version", flush=True)
        else:
            print(f"[CampaignDirector::run] New campaign in {store.results_dir} (signature {signature[:12]})", flush=True)
            meta["started"] = now_iso()

        session = {
            "started": now_iso(),
            "ended": None,
            "status": "running",
            "timeout_s": timeout,
            "workers": self._worker_count,
            "headless": self.headless,
            "tool_revision": revision,
            "tool_sources_sha256": sources,
            "ngspice_version": ngspice_version,
        }
        meta.setdefault("sessions", []).append(session)
        meta.update({
            "status": "running",
            "ended": None,
            "dialect": str(dialect),
            "timeout_s": timeout,
            "ngspice_version": ngspice_version,
            "ngspice_library": ngspice_library or str(self._ngspice_path),
            "workers": self._worker_count,
            "threads_per_worker": 1,
            "tool_revision": revision,
            "selection": None if self._selection is None else {"defects": len(selected_ids), "of": len(identifiers)},
        })
        store.write_meta()
        self._campaign_meta = meta

        index = {}
        new_results = {}
        try:
            # ---- golden simulation: a valid defect-free reference comes before any defect
            golden = store.load_golden()
            golden_reused = golden is not None and self._golden_problem(golden) is None
            if golden_reused:
                print("[CampaignDirector::run] Golden report of this campaign found: reused", flush=True)
            else:
                print("[CampaignDirector::run] Running golden simulation on defect-free netlist...", flush=True)
                golden = self._simulate_golden(golden_netlist, timeout, dialect)
                store.write_golden(golden)
                print(f"[CampaignDirector::run] Golden simulation completed in {golden.get('duration_s')} s", flush=True)
            missing_measures = self._golden_missing_measures(golden)
            if missing_measures:
                print(f"[CampaignDirector::run] WARNING: the golden simulation does not produce {', '.join(missing_measures)}: "
                      f"no defect can be detected through these measurements", flush=True)
            meta["golden"] = {"reused": golden_reused, "duration_s": golden.get("duration_s"), "timeout_s": golden.get("timeout_s"),
                              "missing_measures": missing_measures}
            self._compared_vars = [var for var in self._cmp_vars if var not in missing_measures] or list(self._cmp_vars)
            store.write_meta()

            # ---- which defects still need a simulation
            stored_ids = store.stored_ids()
            to_run = []
            rerun = {"timeout": 0, "not_attempted": 0, "unusable": 0}
            for defect, identifier in zip(selected, selected_ids):
                stored = store.load_result(identifier) if identifier in stored_ids else None
                if stored is None:
                    if identifier in stored_ids:
                        rerun["unusable"] += 1
                    to_run.append(defect)
                elif stored.get("simulation_attempted") is False:
                    # Nothing was simulated: the cause may be gone (a full disk, a file that was missing)
                    rerun["not_attempted"] += 1
                    to_run.append(defect)
                elif stored.get("timeout_limit_exceeded") and self._longer_timeout(timeout, stored.get("timeout_s", previous_timeout)):
                    # Run with a longer time-out: only the simulations that the shorter one stopped
                    rerun["timeout"] += 1
                    to_run.append(defect)
                else:
                    index[identifier] = self._summarize(stored)
            reused = len(selected_ids) - len(to_run)
            session.update({"reused": reused, "to_simulate": len(to_run), "rerun_timeouts": rerun["timeout"],
                            "rerun_not_attempted": rerun["not_attempted"], "rerun_unusable": rerun["unusable"]})
            if self._selection is not None:
                print(f"[CampaignDirector::run] Selection of {len(selected_ids)} of the {len(identifiers)} defects of the universe", flush=True)
            print(f"[CampaignDirector::run] {len(selected_ids)} defects: {reused} stored results reused, {len(to_run)} to simulate "
                  f"({rerun['timeout']} time-outs again with the longer time-out of {timeout} s, {rerun['not_attempted']} not simulated before, "
                  f"{rerun['unusable']} unusable result files)", flush=True)
            store.write_meta()

            # ---- the simulations, each result written as it arrives
            self.run_campaign(timeout, dialect, defects=to_run, reused=reused, keep_results=False, report=new_results)

            # ---- integrity before the analysis: one result per defect, nothing else
            store.check_integrity(selected_ids, universe=identifiers)

            # ---- a campaign in which no simulation could be started has tested nothing. Every defect would be
            # "unsimulated" and a report would state a coverage of 0 % for a circuit that was never simulated with a
            # defect: a failure that hits every defect (the injection, the temporary files, the simulator library) is
            # a fault of the run, to be corrected, not a result (Rules 3.3a, 3.3f).
            outcomes = dict(index)
            outcomes.update(new_results)
            if selected_ids and all((outcomes.get(identifier) or {}).get("simulation_attempted") is False for identifier in selected_ids):
                first = outcomes[selected_ids[0]]
                raise NothingSimulatedError(
                    f"[CampaignDirector::run] FATAL ERROR: none of the {len(selected_ids)} defects could be simulated: every "
                    f"simulation failed before the simulator started. First error (@{selected_ids[0]}): {first.get('error')}\n"
                    f"No report is produced. The result files say why for each defect and are kept in {store.results_dir}: "
                    f"correct the cause and run the same command again (defects that were not simulated are tried again).")
            session["status"] = "complete"
        except (CampaignInterrupted, KeyboardInterrupt, SystemExit):
            session["status"] = "interrupted"
            raise
        except BaseException:
            session["status"] = "failed"
            raise
        finally:
            # The results of this run count also when it stops before its end: they are on disk
            index.update(new_results)
            session["ended"] = now_iso()
            session["simulated"] = len(new_results)
            meta["status"] = session["status"]
            meta["ended"] = session["ended"]
            meta["counts"] = self._count_results(selected_ids, index)
            try:
                store.write_meta()
            finally:
                store.unlock()

        counts = meta["counts"]
        print(f"[CampaignDirector::run] {counts['results']}/{counts['defects']} results found. OK to proceed "
              f"({outcome_text(counts['simulated'], counts['incomplete'], counts['timeouts'], counts['simulation_errors'], counts['not_attempted'])})\n", flush=True)
        return meta

    # A result without its log, plus what the log says about the compared measurements ("incomplete": the simulation
    # ran to its end, for the simulator library, without a value for one or more of them)
    def _summarize(self, result : dict) -> dict:
        summary = self._summary(result)
        incomplete = False
        if result.get("simulation_attempted") is not False and not result.get("timeout_limit_exceeded") and not result.get("simulation_error"):
            text = result.get("simulation_result") or ""
            if not isinstance(text, str):
                text = str(text)
            incomplete = any(extract_metric_value(text, var) is None for var in self._compared_vars)
        summary["incomplete"] = incomplete
        return summary

    # A result without its log
    @staticmethod
    def _summary(result : dict) -> dict:
        return {key: value for key, value in result.items() if key not in ("simulation_result", "error_details")}

    @staticmethod
    def _longer_timeout(timeout, stored_timeout) -> bool:
        try:
            return float(timeout) > float(stored_timeout)
        except (TypeError, ValueError):
            return False

    @staticmethod
    def _count_results(identifiers : list, index : dict) -> dict:
        counts = {"defects": len(identifiers), "results": 0, "simulated": 0, "incomplete": 0, "timeouts": 0, "simulation_errors": 0, "not_attempted": 0}
        for identifier in identifiers:
            result = index.get(identifier)
            if result is None:
                continue
            counts["results"] += 1
            if result.get("simulation_attempted") is False:
                counts["not_attempted"] += 1
            elif result.get("timeout_limit_exceeded"):
                counts["timeouts"] += 1
            elif result.get("simulation_error"):
                counts["simulation_errors"] += 1
            else:
                counts["simulated"] += 1
                counts["incomplete"] += bool(result.get("incomplete"))
        return counts
