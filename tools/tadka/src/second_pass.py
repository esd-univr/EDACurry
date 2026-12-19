# Second pass of a campaign: a declared group of defects takes its detection status from a second simulation that uses
# another simulation entry point, i.e. the same test with other simulator settings.
#
# Two situations call for it. A defect model can be sensitive to a setting that the rest of the circuit needs: a shunt
# conductance on every node, added to make the defect-free circuit converge, also loads the floating gate of an open
# gate defect and decides its voltage (IEEE Std 2427-2025, Annexes C.2.2, D.2, D.6: no such aid on that node). And a
# simulation that the solver abandons can often be completed with another integration method or other accuracy
# settings (Annex C.2.3); the standard asks to say whether an unknown status comes from the simulator, the computer or
# the test (Recommendation 3.3m), which is also what tells which simulations are worth running again.
#
# The manifest declares the second pass (key "second_pass"): the second entry point, which defects it applies to (by
# defect model, by cause of an unknown status in the first pass, or both) and why. The tool then
# - simulates the defect-free circuit and the selected defects with the second entry point, in a results folder of its
#   own, with its own signature, resume and restart (campaign_store.py);
# - gives every selected defect the status found in the second pass, also when the first pass had a status for it: a
#   defect is selected because the first settings are not trusted for it, or gave nothing;
# - compares each result with the defect-free simulation of the same pass;
# - records in the Defect Coverage Details the pass each status comes from, why the defect was selected and what the
#   first pass had found, and states in the Summary the two entry points, the lines in which they differ, the
#   selection and its outcome.
# The measurements and their limits belong to the manifest and are the same for both passes.

import difflib
from pathlib import Path
from typing import Optional

from .campaign_store import CampaignError

MANIFEST_KEY = "second_pass"
RESULTS_DIR_NAME = "simulation_results_second_pass"
RESTART_OPTION = "--restart-second-pass"
UNKNOWN_CAUSES = ("simulator", "computer", "test")
_KEYS = ("entry_point", "reason", "defect_models", "unknown_causes", "timeout_s")


class SecondPassError(CampaignError):
    """The declaration of the second pass in the manifest cannot be used."""


class SecondPassConfig:
    """The second pass as the manifest declares it."""

    def __init__(self, entry_point : Path, reason : str, defect_models : list, unknown_causes : list, timeout_s : Optional[float]):
        self.entry_point = Path(entry_point)
        self.reason = reason
        self.defect_models = list(defect_models)
        self.unknown_causes = list(unknown_causes)
        self.timeout_s = timeout_s

    # Reads and checks manifest["second_pass"]; None when the manifest has no second pass. content_dir: workspace
    # folder of the DUT, where the entry points are; first_entry_point: the entry point of the first pass.
    @classmethod
    def from_manifest(cls, manifest : dict, content_dir : Path | str, first_entry_point : Path | str) -> Optional["SecondPassConfig"]:
        data = manifest.get(MANIFEST_KEY)
        if data is None:
            return None

        def fail(text : str):
            raise SecondPassError(f"[SecondPass] Manifest key '{MANIFEST_KEY}': {text}")

        if not isinstance(data, dict):
            fail("it must be an object with the keys 'entry_point', 'reason' and at least one of 'defect_models', 'unknown_causes'")
        unexpected = sorted(set(data) - set(_KEYS))
        if unexpected:
            fail(f"unexpected keys {unexpected}; the keys are {list(_KEYS)}")
        name = data.get("entry_point")
        if not isinstance(name, str) or not name.strip():
            fail("'entry_point' must name the entry point file of the second pass, in the workspace folder of the DUT")
        entry_point = Path(content_dir) / name
        if not entry_point.is_file():
            fail(f"entry point '{name}' not found in {content_dir}")
        if entry_point.resolve() == Path(first_entry_point).resolve():
            fail(f"'entry_point' is the entry point of the first pass ({name}): a second pass needs another one")
        reason = data.get("reason")
        if not isinstance(reason, str) or not reason.strip():
            fail("'reason' must say why these defects are simulated with other settings: the Defect Coverage Summary prints it")
        models = data.get("defect_models", [])
        causes = data.get("unknown_causes", [])
        for key, value in (("defect_models", models), ("unknown_causes", causes)):
            if not isinstance(value, list) or not all(isinstance(item, str) and item for item in value):
                fail(f"'{key}' must be a list of names")
        wrong = [cause for cause in causes if cause not in UNKNOWN_CAUSES]
        if wrong:
            fail(f"'unknown_causes' holds {wrong}; the causes of an unknown status are {list(UNKNOWN_CAUSES)}")
        if not models and not causes:
            fail("it selects no defect: give 'defect_models' (names of defect models), 'unknown_causes' (causes of an unknown "
                 "status in the first pass), or both")
        timeout = data.get("timeout_s")
        if timeout is not None:
            if isinstance(timeout, bool) or not isinstance(timeout, (int, float)) or timeout <= 0:
                fail("'timeout_s' must be a positive number of seconds (without it the time-out of the command line is used)")
        return cls(entry_point, " ".join(reason.split()), models, causes, timeout)

    # Time-out of the second pass, given the one of the command line
    def timeout(self, default):
        return self.timeout_s if self.timeout_s is not None else default

    def describe(self) -> dict:
        return {"entry_point_file": str(self.entry_point), "reason": self.reason, "defect_models": list(self.defect_models),
                "unknown_causes": list(self.unknown_causes), "timeout_s": self.timeout_s}


# The defects of the second pass: {defect id: why}. "model:<name>" for a defect whose model is listed, otherwise
# "unknown:<cause>" for a defect whose first simulation gave no result for a listed cause. first_pass_outcomes:
# {defect id: {"status": ..., "cause": ...}} as Analyzer.first_pass_outcomes() gives it. A defect whose simulation could
# not be attempted in the first pass is not selected for that: the first pass tries it again by itself.
def select_defects(defect_universe, first_pass_outcomes : dict, config : SecondPassConfig) -> dict:
    selection = {}
    for defect in defect_universe:
        record = defect.get_info()["defect_record"]
        identifier = record["id"]
        if str(record.get("model_name")) in config.defect_models:
            selection[identifier] = f"model:{record.get('model_name')}"
            continue
        outcome = first_pass_outcomes.get(identifier) or {}
        if outcome.get("status") == "unknown" and outcome.get("cause") in config.unknown_causes:
            selection[identifier] = f"unknown:{outcome['cause']}"
    return selection


# Names of the listed defect models that no defect of the universe uses (a misspelt name would silently select nothing)
def unused_models(defect_universe, config : SecondPassConfig) -> list:
    present = {str(defect.get_info()["defect_record"].get("model_name")) for defect in defect_universe}
    return [name for name in config.defect_models if name not in present]


# The statements in which two entry points differ, without comments and blank lines: {"only_first": [...],
# "only_second": [...]}. The Summary prints them, so that what "other simulator settings" means is read from the
# files and not only from the reason given in the manifest.
def entry_point_differences(first : Path | str, second : Path | str) -> dict:
    def statements(path):
        with open(path, "r", encoding="utf-8", errors="ignore") as f:
            lines = [" ".join(line.split()) for line in f]
        return [line for line in lines if line and not line.startswith("*")]

    a, b = statements(first), statements(second)
    only_first, only_second = [], []
    for line in difflib.unified_diff(a, b, n=0, lineterm=""):
        if line.startswith(("---", "+++", "@@")):
            continue
        if line.startswith("-"):
            only_first.append(line[1:])
        elif line.startswith("+"):
            only_second.append(line[1:])
    return {"only_first": only_first, "only_second": only_second}
