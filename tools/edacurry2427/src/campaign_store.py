# This module keeps the results of a campaign on disk: one JSON file per defect, written as soon as its simulation ends,
# the report of the defect-free (golden) simulation, and the campaign metadata with the signature of what determines the
# results. A detection status decides a coverage figure, so a stored result is reused only if it provably belongs to
# the campaign being run (IEEE Std 2427-2025, Rules 3.3a, 3.3d and 3.3f).
# It does not depend on EDACurry nor on ngspice.

import hashlib
import json
import os
import re
import subprocess
import time
from enum import Enum
from pathlib import Path
from typing import Iterable, Optional

try:
    import fcntl
except ImportError:                                 # not available on Windows: the campaign runs without the lock
    fcntl = None


GOLDEN_REPORT_NAME = "golden_report.json"
GOLDEN_TARGET = "golden simulation"
# The metadata live in a subfolder of the results folder, so that they travel with the results they describe (an archived
# folder keeps them) without being taken for a defect result: the analyzer and the scripts that read a campaign treat
# every "*.json" directly inside the results folder, except the golden report, as the result of one defect.
CAMPAIGN_META_SUBDIR = "campaign"
CAMPAIGN_META_NAME = "campaign_meta.json"
CAMPAIGN_LOCK_NAME = "campaign.lock"
GOLDEN_FAILURE_LOG_NAME = "golden_failure_log.txt"
META_FORMAT = 1

# Attributes of a defect model that do not change what is simulated (weights and their bookkeeping, analysis results)
_NON_SIMULATION_ATTRIBUTES = {"_weight", "_collapsed", "_merged", "_z_w_j", "_0_w_j", "_record"}
# Fields of a defect record that say what is injected and where
_RECORD_SIMULATION_FIELDS = ("id", "component_category", "type", "instance_name", "node_terminals", "model_name", "multiplier")


class CampaignError(Exception):
    """A condition that stops the campaign with a message for the user (no traceback needed)."""


class GoldenSimulationError(CampaignError):
    """The defect-free simulation gave no valid reference."""


class SignatureMismatchError(CampaignError):
    """The stored results belong to another campaign, or their origin cannot be proven."""


class IntegrityError(CampaignError):
    """The stored results do not cover the defects of the campaign one to one."""


class NothingSimulatedError(CampaignError):
    """No simulation of the campaign could be started: there is nothing to report on."""


class CampaignInterrupted(CampaignError):
    """The campaign was stopped on request before its end; the results written so far are valid."""


def now_iso() -> str:
    return time.strftime("%Y-%m-%dT%H:%M:%S%z")


def format_hms(seconds : float) -> str:
    seconds = int(max(0, seconds))
    return f"{seconds // 3600}:{(seconds % 3600) // 60:02d}:{seconds % 60:02d}"


def sha256_text(text : str) -> str:
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def sha256_file(path : Path | str) -> str:
    digest = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            digest.update(block)
    return digest.hexdigest()


# Value of a measurement in a simulation log, read as the analyzer reads it (same expression as Analyzer._extract_metric_value)
def extract_metric_value(log_content : str, var_name : str) -> Optional[float]:
    pattern = rf"{re.escape(var_name)}\s*(?:=|\s)\s*([+-]?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)"
    match = re.search(pattern, log_content or "")
    if match:
        return float(match.group(1))
    return None


# Atomic write: a reader, or a run that resumes after an interruption, never finds a truncated file. The temporary name
# does not end in ".json", so it is never taken for a result.
def write_json_atomic(path : Path | str, data) -> None:
    path = Path(path)
    tmp = path.with_name(f".{path.name}.part")
    with open(tmp, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=4, default=str)
        f.flush()
        os.fsync(f.fileno())
    os.replace(tmp, path)


# ======================================================================================================================
# CAMPAIGN SIGNATURE
# ======================================================================================================================

# Plain, reproducible form of a value: no object addresses, enumerations by value
def _canonical(value):
    if value is None or isinstance(value, (bool, int, float, str)):
        return value
    if isinstance(value, Enum):
        return str(value.value)
    if isinstance(value, dict):
        return {str(k): _canonical(v) for k, v in sorted(value.items(), key=lambda item: str(item[0]))}
    if isinstance(value, (list, tuple)):
        return [_canonical(v) for v in value]
    if isinstance(value, (set, frozenset)):
        return sorted(str(_canonical(v)) for v in value)
    if isinstance(value, Path):
        return str(value)
    return f"<{type(value).__name__}>"


# What a defect injects and where: the state of its model (nodes, resistances, parameter and values) and the fields of
# its record that identify the element. Weights and analysis results are left out: they do not change the simulation.
def describe_defect(defect) -> dict:
    info = defect.get_info()
    record = info.get("defect_record", {}) or {}
    state = {name: _canonical(value) for name, value in vars(defect).items() if name not in _NON_SIMULATION_ATTRIBUTES}
    model = {name: _canonical(value) for name, value in info.items() if name != "defect_record"}
    return {
        "class": type(defect).__name__,
        "record": {name: _canonical(record.get(name)) for name in _RECORD_SIMULATION_FIELDS},
        "model": model,
        "state": state,
    }


def defect_id(defect) -> str:
    return str(defect.get_info()["defect_record"]["id"])


# Digest of the defect list, independent of the order in which the defects are simulated
def defects_digest(defects : Iterable) -> str:
    entries = []
    for defect in defects:
        description = json.dumps(describe_defect(defect), sort_keys=True, ensure_ascii=True)
        entries.append((defect_id(defect), hashlib.sha256(description.encode("utf-8")).hexdigest()))
    digest = hashlib.sha256()
    for identifier, entry_digest in sorted(entries):
        digest.update(f"{identifier}:{entry_digest}\n".encode("utf-8"))
    return digest.hexdigest()


_INCLUDE_RE = re.compile(r"""^\s*\.(include|inc|lib)\s+(?:"([^"]*)"|'([^']*)'|(\S+))(.*)$""", re.IGNORECASE)


# Files read by the simulator through the entry point: the entry point itself and, recursively, every file named by an
# include or library statement. The include of the netlist under test stands for the netlist the defects are injected
# into (the campaign replaces that line), so that file is read in its place. Returns {name: sha256}, with names relative
# to the folder of the entry point; a file that cannot be read is recorded as such.
def simulation_files(entry_point : Path | str, raw_circuit_filename : str, circuit_path : Path | str) -> dict:
    entry_point = Path(entry_point).resolve()
    base_dir = entry_point.parent
    circuit_path = Path(circuit_path).resolve()
    raw_circuit = (base_dir / str(raw_circuit_filename)).resolve()
    files = {}

    def name_of(path : Path) -> str:
        return os.path.relpath(path, base_dir).replace(os.sep, "/")

    def visit(path : Path, label : str):
        if label in files:
            return
        try:
            files[label] = sha256_file(path)
            with open(path, "r", encoding="utf-8", errors="ignore") as f:
                lines = f.readlines()
        except OSError:
            files[label] = "<unreadable>"
            return
        for line in lines:
            match = _INCLUDE_RE.match(line)
            if not match:
                continue
            statement = match.group(1).lower()
            target = match.group(2) or match.group(3) or match.group(4) or ""
            rest = match.group(5).split("$")[0].split(";")[0].strip()
            # ".lib name" alone opens a section inside a library file; ".lib file name" reads one
            if statement == "lib" and not rest:
                continue
            if not target:
                continue
            included = Path(target)
            if not included.is_absolute():
                # relative to the including file first, then to the folder the simulator runs in
                candidate = (path.parent / included).resolve()
                included = candidate if candidate.exists() else (base_dir / included).resolve()
            else:
                included = included.resolve()
            if included == raw_circuit:
                visit(circuit_path, f"<netlist under test> {circuit_path.name}")
            else:
                visit(included, name_of(included))

    visit(entry_point, name_of(entry_point))
    # The netlist is part of the campaign even if the entry point names it in a form this scan does not recognize
    visit(circuit_path, f"<netlist under test> {circuit_path.name}")
    return files


# Signature of what determines the simulation results of a campaign. The time-out is deliberately not part of it: a
# run with a longer time-out continues the same campaign and re-simulates only the defects that timed out.
# Returns (signature, inputs): the inputs are stored with the signature, so that a mismatch can be explained.
def campaign_signature(defects : Iterable, circuit_path : Path | str, golden_netlist : str, entry_point : Path | str,
                       raw_circuit_filename : str, simulator_commands : list, dialect : str,
                       simulator_version : Optional[str]) -> tuple:
    defects = list(defects)
    inputs = {
        "defects": defects_digest(defects),
        "defect_count": len(defects),
        "golden_netlist": sha256_text(golden_netlist or ""),
        "files": simulation_files(entry_point, raw_circuit_filename, circuit_path),
        "simulator_commands": [f"{when}: {command}" for when, command in simulator_commands],
        "dialect": str(dialect).lower(),
        "simulator": simulator_version or "unknown",
    }
    signature = sha256_text(json.dumps(inputs, sort_keys=True, ensure_ascii=True))
    return signature, inputs


_INPUT_DESCRIPTIONS = {
    "defects": "the list of defects to simulate (ids, elements, nodes, models or parameter values)",
    "defect_count": "the number of defects to simulate",
    "golden_netlist": "the defect-free netlist written for the simulator",
    "simulator_commands": "the simulator settings that the tool sends",
    "dialect": "the dialect",
    "simulator": "the simulator version",
}


# Human-readable list of the differences between the inputs of two signatures
def describe_signature_difference(stored : dict, current : dict) -> list:
    differences = []
    stored, current = stored or {}, current or {}
    for key, description in _INPUT_DESCRIPTIONS.items():
        if stored.get(key) != current.get(key):
            detail = ""
            if key in ("defect_count", "dialect", "simulator", "simulator_commands"):
                detail = f" (stored: {stored.get(key)}; now: {current.get(key)})"
            differences.append(f"{description}{detail}")
    stored_files, current_files = stored.get("files") or {}, current.get("files") or {}
    for name in sorted(set(stored_files) | set(current_files)):
        if name not in current_files:
            differences.append(f"file no longer read by the simulation: {name}")
        elif name not in stored_files:
            differences.append(f"file not read by the stored campaign: {name}")
        elif stored_files[name] != current_files[name]:
            differences.append(f"file changed: {name}")
    return differences or ["the signature (inputs not recorded)"]


# Revision of the tool, if it runs from a git checkout: commit, plus "-dirty" when tracked files are modified
def tool_revision(tool_dir : Path | str) -> Optional[str]:
    try:
        head = subprocess.run(["git", "-C", str(tool_dir), "rev-parse", "HEAD"], capture_output=True, text=True, timeout=10)
        if head.returncode != 0 or not head.stdout.strip():
            return None
        status = subprocess.run(["git", "-C", str(tool_dir), "status", "--porcelain", "--untracked-files=no"],
                                capture_output=True, text=True, timeout=30)
        dirty = "-dirty" if status.returncode == 0 and status.stdout.strip() else ""
        return head.stdout.strip() + dirty
    except Exception:
        return None


# Digest of the Python sources of the tool: tells two runs of a modified ("dirty") checkout apart
def tool_sources_digest(tool_dir : Path | str) -> Optional[str]:
    try:
        digest = hashlib.sha256()
        tool_dir = Path(tool_dir)
        for path in sorted(list(tool_dir.glob("*.py")) + list((tool_dir / "src").glob("*.py"))):
            digest.update(path.name.encode("utf-8"))
            digest.update(path.read_bytes())
        return digest.hexdigest()
    except Exception:
        return None


# ======================================================================================================================
# RESULTS ON DISK
# ======================================================================================================================

# The campaign metadata of a results folder, or None. Reads the subfolder used by this module and, failing that, a file
# placed directly in the results folder.
def load_campaign_meta(results_dir : Path | str) -> Optional[dict]:
    results_dir = Path(results_dir)
    for path in (results_dir / CAMPAIGN_META_SUBDIR / CAMPAIGN_META_NAME, results_dir / CAMPAIGN_META_NAME):
        if path.exists():
            try:
                with open(path, "r", encoding="utf-8") as f:
                    data = json.load(f)
                if isinstance(data, dict) and "signature" in data:
                    return data
            except (OSError, ValueError):
                return None
    return None


def _sample(items : list) -> str:
    return ", ".join(items[:20]) + (", ..." if len(items) > 20 else "")


class CampaignStore:

    # restart_option: the command-line option that archives this folder, named in the messages that tell the user how
    # to start again (the results of a second pass have their own option, so that the first pass is not thrown away)
    def __init__(self, results_dir : Path | str, restart_option : str = "--restart"):
        if results_dir is None:
            raise ValueError("[CampaignStore] Initialization error: no results directory has been provided")
        self._dir = Path(results_dir)
        self._restart_option = restart_option
        self._lock_file = None
        self.meta = None

    # ------------------------------------------------------------------------------------------------------ paths
    @property
    def results_dir(self) -> Path:
        return self._dir

    @property
    def meta_dir(self) -> Path:
        return self._dir / CAMPAIGN_META_SUBDIR

    @property
    def meta_path(self) -> Path:
        return self.meta_dir / CAMPAIGN_META_NAME

    @property
    def golden_path(self) -> Path:
        return self._dir / GOLDEN_REPORT_NAME

    @property
    def golden_failure_log_path(self) -> Path:
        return self.meta_dir / GOLDEN_FAILURE_LOG_NAME

    def result_path(self, identifier : str) -> Path:
        return self._dir / f"{identifier}.json"

    # ------------------------------------------------------------------------------------------------------- lock
    # One campaign at a time on a results folder: two would overwrite each other's temporary netlists and results.
    # The lock belongs to the process and is released by the system when it ends, however it ends.
    def lock(self) -> None:
        if fcntl is None or self._lock_file is not None:
            return
        self.meta_dir.mkdir(parents=True, exist_ok=True)
        lock_file = open(self.meta_dir / CAMPAIGN_LOCK_NAME, "a+")
        try:
            fcntl.flock(lock_file.fileno(), fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            lock_file.seek(0)
            owner = lock_file.read().strip() or "unknown"
            lock_file.close()
            raise CampaignError(f"[CampaignStore] Another campaign (process {owner}) is running on {self._dir}: "
                                f"wait for its end or stop it before starting a new one")
        lock_file.seek(0)
        lock_file.truncate()
        lock_file.write(str(os.getpid()))
        lock_file.flush()
        self._lock_file = lock_file

    def unlock(self) -> None:
        if self._lock_file is not None:
            try:
                self._lock_file.close()
            finally:
                self._lock_file = None

    # ---------------------------------------------------------------------------------------------------- contents
    # Identifiers of the stored defect results
    def stored_ids(self) -> set:
        if not self._dir.exists():
            return set()
        return {name[:-5] for name in os.listdir(self._dir)
                if name.endswith(".json") and name != GOLDEN_REPORT_NAME and not name.startswith(".")}

    def has_results(self) -> bool:
        return bool(self.stored_ids()) or self.golden_path.exists()

    def read_meta(self) -> Optional[dict]:
        self.meta = load_campaign_meta(self._dir)
        return self.meta

    def write_meta(self) -> None:
        self.meta_dir.mkdir(parents=True, exist_ok=True)
        write_json_atomic(self.meta_path, self.meta)

    # Stored result of a defect, or None if it is missing or unusable (unreadable file, another target)
    def load_result(self, identifier : str) -> Optional[dict]:
        try:
            with open(self.result_path(identifier), "r", encoding="utf-8") as f:
                content = json.load(f)
        except (OSError, ValueError):
            return None
        if not isinstance(content, dict) or content.get("target") != identifier or "simulation_result" not in content:
            return None
        return content

    def write_result(self, result : dict) -> None:
        write_json_atomic(self.result_path(result["target"]), result)

    def load_golden(self) -> Optional[dict]:
        try:
            with open(self.golden_path, "r", encoding="utf-8") as f:
                content = json.load(f)
        except (OSError, ValueError):
            return None
        return content if isinstance(content, dict) else None

    def write_golden(self, result : dict) -> None:
        write_json_atomic(self.golden_path, result)

    def remove_partial_files(self) -> None:
        if not self._dir.exists():
            return
        for name in os.listdir(self._dir):
            if name.endswith(".part"):
                try:
                    os.remove(self._dir / name)
                except OSError:
                    pass

    # ------------------------------------------------------------------------------------------------------ archive
    # Move the whole results folder aside under a time-stamped name and start an empty one. Nothing is deleted.
    def archive(self) -> Optional[Path]:
        if not self._dir.exists() or not (self.has_results() or load_campaign_meta(self._dir) is not None):
            return None
        stamp = time.strftime("%Y%m%d-%H%M%S")
        target = self._dir.with_name(f"{self._dir.name}_archived_{stamp}")
        counter = 1
        while target.exists():
            counter += 1
            target = self._dir.with_name(f"{self._dir.name}_archived_{stamp}_{counter}")
        self.unlock()
        os.rename(self._dir, target)
        self._dir.mkdir(parents=True, exist_ok=True)
        self.meta = None
        return target

    # ------------------------------------------------------------------------------------------------------ opening
    # Decide what to do with the results already in the folder. Returns "new" (empty folder, or archived on request) or
    # "resumed" (same signature: the stored results belong to this campaign). Anything else stops the campaign: results
    # of another campaign, or of unknown origin, are neither reused nor deleted without an explicit request.
    def open(self, signature : str, inputs : dict, restart : bool = False) -> tuple:
        self._dir.mkdir(parents=True, exist_ok=True)
        self.lock()
        try:
            return self._open_locked(signature, inputs, restart)
        except BaseException:
            self.unlock()
            raise

    def _open_locked(self, signature : str, inputs : dict, restart : bool) -> tuple:
        archived = None
        if restart:
            archived = self.archive()
            self.lock()
        self.remove_partial_files()
        meta = self.read_meta()
        if meta is not None and meta.get("signature") != signature and not self.has_results():
            # A campaign that stopped before its first result (e.g. on its golden simulation): there is nothing to
            # reuse nor to protect, so the corrected campaign simply starts
            meta = None
        if meta is None:
            if self.has_results():
                raise SignatureMismatchError(
                    f"[CampaignStore] {self._dir} holds simulation results without campaign metadata: they cannot be "
                    f"shown to belong to this campaign (same defects, netlist, testbench, models and simulator), so they "
                    f"are not reused. Nothing has been deleted. Run again with {self._restart_option} to archive that folder under a "
                    f"time-stamped name and simulate its defects from the beginning.")
            state = "new"
            self.meta = {
                "format": META_FORMAT,
                "signature": signature,
                "signature_inputs": inputs,
                "restarted_from": str(archived.name) if archived else None,
                "sessions": [],
            }
        elif meta.get("signature") != signature:
            differences = describe_signature_difference(meta.get("signature_inputs"), inputs)
            raise SignatureMismatchError(
                f"[CampaignStore] The results stored in {self._dir} belong to a different campaign. What changed:\n"
                + "".join(f"  - {difference}\n" for difference in differences)
                + f"They are not reused and nothing has been deleted. Run again with {self._restart_option} to archive that folder "
                  f"under a time-stamped name and simulate its defects from the beginning; triage and review files "
                  f"derived from the stored results are not touched and have to be checked by hand.")
        else:
            state = "resumed"
        return state, archived

    # ---------------------------------------------------------------------------------------------------- integrity
    # A result file whose name is not the id of a defect of the campaign comes from somewhere else: the analysis would
    # read it as a result. Checked before simulating, so that the campaign does not stop on it at the end.
    def check_no_foreign_results(self, identifiers : Iterable) -> None:
        extra = sorted(self.stored_ids() - set(identifiers))
        if extra:
            raise IntegrityError(f"[CampaignStore] {len(extra)} result files in {self._dir} belong to no defect of this "
                                 f"campaign ({_sample(extra)}). Move them away, or run again with {self._restart_option} to archive the "
                                 f"folder and simulate its defects from the beginning.")

    # Every defect of the campaign has exactly one result file, and no file belongs to another defect. A result may
    # say that the simulation was not attempted: that is a stated outcome, not a missing one.
    # universe: when the campaign simulates a selection of a larger defect list (a second pass), the ids of the whole
    # list: a result of a defect that is in the list but no longer in the selection is not foreign, it is just not used.
    def check_integrity(self, identifiers : Iterable, universe : Iterable = None) -> None:
        expected = set(identifiers)
        missing = sorted(expected - self.stored_ids())

        self.check_no_foreign_results(expected if universe is None else set(universe))
        if missing:
            raise IntegrityError(f"[CampaignStore] No result for {len(missing)} of {len(expected)} defects ({_sample(missing)}). "
                                 f"The stored results are kept: run the same command again to simulate the missing ones.")
        if not self.golden_path.exists():
            raise IntegrityError(f"[CampaignStore] The report of the defect-free simulation is missing in {self._dir}. "
                                 f"Run the same command again to simulate it.")
