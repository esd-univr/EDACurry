# Triage labels: who wrote them, when they may be applied, and the review by a person of what an LLM proposes.
#
# A defect counts as potentially or structurally undetectable only with a justification, or when it can be shown from the
# structure of the circuit (definitions of IEEE Std 2427-2025, 2.1), and Rules 3.4d and 3.4e ask, for each such defect,
# for a reason taken from a closed list (some reasons with a stated explanation). Such a defect leaves numerator and
# denominator of the detectable defect coverage (Rule 3.4c), so this module decides what may leave them:
#   - a label written by an engineer is applied, if it carries a reason of the lists and the explanation where required;
#   - an answer of the LLM is a proposal, written to output/llm_review.csv, and is applied only after a person wrote
#     "confirmed" next to it (or with the manifest switch accept_unreviewed_llm_classification, which the Summary declares);
#   - a label that contradicts what the tool knows about the defect (its status, its type) is discarded.
# Everything here is plain Python without the simulator, the LLM or the user interface, so that it can be tested alone.

import csv
import hashlib
import io
import json
import re
import shutil
from dataclasses import dataclass
from pathlib import Path
from typing import Optional


# ======================================================================================================================
# CATEGORIES AND REASON CODES
# ======================================================================================================================

POTENTIALLY_UNDETECTABLE = "potentially_undetectable"
STRUCTURALLY_UNDETECTABLE = "structurally_undetectable"
WITHIN_TOLERANCE = "within_tolerance"
UNDETECTABLE_CATEGORIES = (POTENTIALLY_UNDETECTABLE, STRUCTURALLY_UNDETECTABLE)

# Categories of a triage file that describe a failed run, and the cause of unknown that each one names (Rec. 3.3m)
ISSUE_CATEGORIES = {"simulator_issue": "simulator", "computer_issue": "computer", "test_issue": "test"}
CAUSE_CATEGORY = {cause: category for category, cause in ISSUE_CATEGORIES.items()}
CATEGORIES = UNDETECTABLE_CATEGORIES + (WITHIN_TOLERANCE,) + tuple(ISSUE_CATEGORIES)

# The closed lists of reasons, with the tool's own code and wording for each reason of the standard:
# Rule 3.4d for potentially undetectable defects, Rule 3.4e for structurally undetectable ones.
#   text                  the reason in the tool's words (Summary, prompt of the LLM)
#   explanation_required  the rule wants more than the reason: the impact, the reason or an explanation, stated
#   defect_type           the reason names a kind of defect; a label with it on another kind contradicts the universe
REASON_CODES = {
    POTENTIALLY_UNDETECTABLE: {
        "OPEN_ONE_OF_N_PARALLEL": {
            "text": "open in one of N identical elements connected in parallel (Permission 3.2v)",
            "explanation_required": False, "defect_type": "open"},
        "SHORT_ONE_OF_N_SERIES": {
            "text": "short across one of N identical elements connected in series (Permissions 3.2w, 3.2x)",
            "explanation_required": False, "defect_type": "short"},
        "TEST_ACCESS": {
            "text": "the access to the circuit for test prevents the detection; the impact is stated",
            "explanation_required": True, "defect_type": None},
        "YIELD_REDUNDANCY": {
            "text": "defect in circuitry duplicated to improve yield (Permission 3.6a)",
            "explanation_required": False, "defect_type": None},
        "OTHER": {
            "text": "another reason, with its explanation",
            "explanation_required": True, "defect_type": None},
    },
    STRUCTURALLY_UNDETECTABLE: {
        "YIELD_REDUNDANCY": {
            "text": "defect in circuitry duplicated to improve yield (Permission 3.6a)",
            "explanation_required": False, "defect_type": None},
        "OPEN_UNUSED_OUTPUT": {
            "text": "open on the connection of an output that is not used",
            "explanation_required": False, "defect_type": "open"},
        "SHORT_RESISTOR_INPUT_TO_RAIL": {
            "text": "short across a resistor that connects an input to a supply rail",
            "explanation_required": False, "defect_type": "short"},
        "SHORT_SAME_VOLTAGE_NODES": {
            "text": "short between two nodes that the circuit always keeps at the same voltage",
            "explanation_required": False, "defect_type": "short"},
        "DISALLOWED_STIMULUS": {
            "text": "detection needs a stimulus that the operating conditions do not allow; the reason is stated",
            "explanation_required": True, "defect_type": None},
        "OTHER": {
            "text": "another reason, with its explanation",
            "explanation_required": True, "defect_type": None},
    },
}
RULE_OF_CATEGORY = {POTENTIALLY_UNDETECTABLE: "3.4d", STRUCTURALLY_UNDETECTABLE: "3.4e"}

# Other spellings of the codes, accepted when reading (codes of an earlier version of the triage prompt)
_REASON_ALIASES = {
    "OPEN_IN_PARALLEL": "OPEN_ONE_OF_N_PARALLEL",
    "SHORT_IN_SERIES": "SHORT_ONE_OF_N_SERIES",
    "REDUNDANCY": "YIELD_REDUNDANCY",
    "UNUSED_OUTPUT": "OPEN_UNUSED_OUTPUT",
    "TIE_INPUT_SHORT": "SHORT_RESISTOR_INPUT_TO_RAIL",
    "EQUAL_POTENTIAL_SHORT": "SHORT_SAME_VOLTAGE_NODES",
}

# Legacy form of a label: no reason_code, and a technical_reason that starts with "Rule 3.4e:" (or 3.4d) followed by
# the reason in words. The labels written before the codes existed have this form, and so do the answers of the LLM to
# the earlier prompt. The table maps the words to a code by their key terms, anchored at the start of the text that
# follows the rule: a reason that only appears later in a free text does not count.
_ARTICLE = r"(?:an?\s+|the\s+)?"
_LEGACY_REASONS = {
    STRUCTURALLY_UNDETECTABLE: [
        (_ARTICLE + r"short\s+between\s+(?:two\s+|the\s+)?nodes\b[^.;]*?\b(?:same\s+(?:voltage|potential)|differ\w*\s+voltages?)",
         "SHORT_SAME_VOLTAGE_NODES"),
        (_ARTICLE + r"short\s+across\s+" + _ARTICLE + r"resistor\b[^.;]*?\binput\b[^.;]*?\b(?:supply\s+rail|rail|supply)\b",
         "SHORT_RESISTOR_INPUT_TO_RAIL"),
        (_ARTICLE + r"open\b[^.;]*?\b(?:unused\s+output|output\b[^.;]*?\b(?:not\s+used?|unused|does\s+not\s+use))",
         "OPEN_UNUSED_OUTPUT"),
        (r"[^.;]*?\bstimulus\b[^.;]*?\b(?:not\s+allow(?:ed)?|disallowed|do(?:es)?\s+not\s+allow)\b",
         "DISALLOWED_STIMULUS"),
        (r"(?:defect\s+in\s+)?(?:circuitry\s+(?:that\s+is\s+)?)?redundan\w+(?:\s+circuitry)?(?:\s+to\s+improve\s+yield)?",
         "YIELD_REDUNDANCY"),
        (r"other\b", "OTHER"),
    ],
    POTENTIALLY_UNDETECTABLE: [
        (r"(?:" + _ARTICLE + r"open\s+in\s+)?(?:one|1)\s+of\s+n\b[^.;]*?\bparallel\b", "OPEN_ONE_OF_N_PARALLEL"),
        (r"(?:" + _ARTICLE + r"short\s+(?:in|across)\s+)?(?:one|1)\s+of\s+n\b[^.;]*?\bseries\b", "SHORT_ONE_OF_N_SERIES"),
        (r"[^.;]*?\btest\s+access\b(?:\s+to\s+the\s+affected\s+circuitry)?", "TEST_ACCESS"),
        (r"(?:defect\s+in\s+)?(?:circuitry\s+(?:that\s+is\s+)?)?redundan\w+(?:\s+circuitry)?(?:\s+to\s+improve\s+yield)?",
         "YIELD_REDUNDANCY"),
        (r"other\b", "OTHER"),
    ],
}
_LEGACY_PREFIX = re.compile(r"^\s*rule\s*3\.4\s*([de])\)?\s*[:\-]\s*", re.IGNORECASE)
_LEGACY_RULE_CATEGORY = {"d": POTENTIALLY_UNDETECTABLE, "e": STRUCTURALLY_UNDETECTABLE}


def _text(value) -> str:
    """A field of a triage file as one line of text; the 'no value' spellings of an LLM count as empty."""
    if value is None:
        return ""
    text = " ".join(str(value).split())
    return "" if text.lower() in ("null", "none", "n/a", "na", "-") else text


def _as_written(value) -> Optional[str]:
    """A free-text field of a triage file exactly as its author wrote it (the records have always carried it so)."""
    return value if value is None or isinstance(value, str) else str(value)


def normalize_category(value) -> Optional[str]:
    """The category of a triage file in the tool's spelling, or None if it is not one of CATEGORIES."""
    text = re.sub(r"[\s\-]+", "_", _text(value).lower())
    return text if text in CATEGORIES else None


def normalize_reason_code(value) -> Optional[str]:
    """A reason code in the tool's spelling (upper case, underscores, aliases resolved); None if empty. The result
    still has to be looked up in the list of its category."""
    text = re.sub(r"[\s\-]+", "_", _text(value).upper())
    if not text:
        return None
    return _REASON_ALIASES.get(text, text)


def legacy_reason(category: str, technical_reason) -> tuple:
    """Reason code of a label in the legacy form. Returns (code, text after the reason, problem): code is None, with the
    problem in words, when the text does not start with the rule of its category followed by a reason of that list."""
    text = _text(technical_reason)
    prefix = _LEGACY_PREFIX.match(text)
    if not prefix:
        return None, "", "no reason_code, and technical_reason does not start with 'Rule 3.4d:' or 'Rule 3.4e:'"
    if _LEGACY_RULE_CATEGORY[prefix.group(1).lower()] != category:
        return None, "", (f"technical_reason cites Rule 3.4{prefix.group(1).lower()}, which is not the rule of "
                          f"category '{category}' (Rule {RULE_OF_CATEGORY[category]})")
    rest = text[prefix.end():]
    for pattern, code in _LEGACY_REASONS[category]:
        match = re.match(pattern, rest, re.IGNORECASE)
        if match:
            return code, rest[match.end():].lstrip(" ,:;.-"), None
    return None, "", (f"the words after 'Rule {RULE_OF_CATEGORY[category]}:' match no reason of that rule "
                      f"(known reasons: {', '.join(REASON_CODES[category])})")


def label_source(triage: dict) -> str:
    """Who wrote a triage file: "engineer" or "llm". A file says it with 'source' ("llm" written by the triage worker,
    "engineer" by a person or by a script of theirs; text may follow, e.g. "engineer (rule-based label)"). A file
    without 'source' is an engineer label unless it has one of the two keys that only answers of the LLM have, written
    by the versions of the tool that did not record the source. Any other 'source' is treated as an LLM answer: its
    label then needs a review, which is the safe side."""
    source = _text(triage.get("source")).lower()
    if source.startswith("engineer"):
        return "engineer"
    if source:
        return "llm"
    if "diagnosis_type" in triage or "circuit_state_analysis" in triage:
        return "llm"
    return "engineer"


def _terminal_set(value) -> frozenset:
    """Terminal names of a label or of a defect, as a set: a list (["D", "G"]) or a text ("D-G", "D G", "D,G")."""
    if value is None:
        return frozenset()
    names = re.split(r"[\s,;/\-]+", value) if isinstance(value, str) else [str(v) for v in value]
    return frozenset(name.strip().upper() for name in names if name and name.strip())


def names_its_defect(triage: dict) -> bool:
    """True if a triage file says which defect it was written for besides the id: 'instance_name' (an engineer) or
    'defect_fingerprint' (the triage worker). The ids are serial numbers that move when the universe changes."""
    return bool(_text(triage.get("instance_name")) or _text(triage.get("defect_fingerprint")))


# ======================================================================================================================
# FINGERPRINTS
# ======================================================================================================================

def _stable(value):
    """Values in a form that prints the same on every run (floats with 12 digits, enums as their text)."""
    if isinstance(value, bool) or value is None:
        return value
    if isinstance(value, (int, float)):
        return f"{float(value):.12g}"
    if isinstance(value, dict):
        return {str(k): _stable(v) for k, v in sorted(value.items(), key=lambda item: str(item[0]))}
    if isinstance(value, (list, tuple)):
        return [_stable(v) for v in value]
    return str(value)


def _digest(data) -> str:
    # The prefix keeps a spreadsheet from reading a fingerprint made of digits and one 'e' as a number
    return "fp-" + hashlib.sha256(json.dumps(_stable(data), sort_keys=True).encode("utf-8")).hexdigest()[:16]


def defect_fingerprint(info: dict) -> str:
    """Identity of a defect without its id: the ids are serial numbers that move when the universe changes, so a
    decision bound to an id alone could land on another defect. 'info' is DefectModel.get_info(); keys that the
    universe may or may not carry (terminal names, scope of an open, parameters) are used when present."""
    record = info.get("defect_record", {})
    data = {
        "instance": record.get("instance_name"),
        "type": record.get("type"),
        "model": record.get("model_name"),
        "nodes": list(record.get("node_terminals") or []),
        "multiplier": str(record.get("multiplier") or ""),
    }
    for key in ("terminal", "terminal_index", "terminals", "open_scope", "parameter_name", "parameters",
                "defective_value", "r", "r1", "r2", "r3"):
        if info.get(key) is not None:
            data[key] = info[key]
    return _digest(data)


def proposal_fingerprint(defect_fp: str, category: str, reason_code: Optional[str], explanation: str,
                         technical_reason: str) -> str:
    """Identity of one proposal about one defect: what the reviewer read when deciding. A decision is applied only to
    the proposal with the same fingerprint, so it does not survive a new answer of the LLM or a change of the defect."""
    return _digest({"defect": defect_fp, "category": category, "reason_code": reason_code,
                    "explanation": _text(explanation), "technical_reason": _text(technical_reason)})


# ======================================================================================================================
# WHAT A TRIAGE FILE MAY DO
# ======================================================================================================================

@dataclass
class LabelOutcome:
    """Result of evaluate_label(). action:
      "apply"    engineer label, potentially/structurally undetectable, valid: it enters the record
      "propose"  the same from the LLM: a proposal, applied only through the review
      "explain"  any other category consistent with the status: its text is kept as an explanation
      "reject"   contradicts the data of the tool: discarded
      "invalid"  cannot be applied as written (category, reason code or required explanation missing or wrong)
      "stale"    written for another defect or for another status of this defect: ignored"""
    action: str
    source: str
    category: Optional[str] = None
    reason_code: Optional[str] = None
    explanation: str = ""
    explanation_required: bool = False
    technical_reason: Optional[str] = None
    suggested_remediation: Optional[str] = None
    model: Optional[str] = None
    note: str = ""


def evaluate_label(triage: dict, info: dict, status: str, instance_path: Optional[str] = None) -> LabelOutcome:
    """Decides what a triage file may do to the record of its defect. 'info' is DefectModel.get_info(), 'status' the
    detection status that the tool has just determined and 'instance_path' the hierarchical name of the element, when
    it differs from the name in the record (hierarchical DUT). Nothing here changes a status."""
    source = label_source(triage)
    record = info.get("defect_record", {})
    outcome = LabelOutcome(action="invalid", source=source,
                           technical_reason=_as_written(triage.get("technical_reason")),
                           suggested_remediation=_as_written(triage.get("suggested_remediation")),
                           model=_text(triage.get("model")) or None)

    # A file that says which defect it was written for ('defect_fingerprint', written by the triage worker, or
    # 'instance_name', which an engineer may add, with 'defect_type' and 'terminals' if wanted) must still describe
    # this one. Files without these keys (the engineer labels in use) are matched by their id, as before; the
    # analyzer counts them and warns once.
    stored_fp = _text(triage.get("defect_fingerprint"))
    if stored_fp and stored_fp != defect_fingerprint(info):
        outcome.action = "stale"
        outcome.note = "the triage file was written for a different defect (instance, nodes, model or parameters changed)"
        return outcome
    stored_instance = _text(triage.get("instance_name"))
    if stored_instance and stored_instance not in (str(record.get("instance_name")), instance_path):
        outcome.action = "stale"
        outcome.note = (f"the triage file names instance {stored_instance}, "
                        f"but this defect id now belongs to {record.get('instance_name')}")
        return outcome
    # Optional keys with which a label says more about its defect: the type of the defect and the terminals it is
    # applied to. A universe that does not carry the terminals of its defects cannot be compared: not checked.
    stored_type = _text(triage.get("defect_type")).lower()
    if stored_type and stored_type != str(record.get("type")).lower():
        outcome.action = "stale"
        outcome.note = (f"the triage file is about a {stored_type} defect of {stored_instance or 'its element'}, "
                        f"but this defect id now belongs to a {record.get('type')} defect")
        return outcome
    stored_terminals = _terminal_set(triage.get("terminals"))
    if stored_terminals and info.get("terminals"):
        # A collapsed defect stands for several pairs of terminals: any of them names it
        candidates = [info.get("terminals")] + [c.get("terminals") for c in (info.get("collapsed_from") or []) if isinstance(c, dict)]
        if stored_terminals not in [_terminal_set(candidate) for candidate in candidates]:
            outcome.action = "stale"
            outcome.note = (f"the triage file is about the terminals {'-'.join(sorted(stored_terminals))}, but this defect id "
                            f"now belongs to a defect on the terminals {'-'.join(str(t) for t in info['terminals'])}")
            return outcome
    stored_status = _text(triage.get("detection_status")).lower()
    if source == "llm" and stored_status and stored_status != status:
        outcome.action = "stale"
        outcome.note = f"the LLM answered for status '{stored_status}', the status is now '{status}'"
        return outcome

    category = normalize_category(triage.get("category"))
    if category is None:
        outcome.note = f"category '{_text(triage.get('category'))}' is not one of {', '.join(CATEGORIES)}"
        return outcome
    outcome.category = category

    # The status comes from the simulation and the test limits (Rules 3.3d, 3.3f): a label that implies another one is
    # discarded, whoever wrote it.
    if category in UNDETECTABLE_CATEGORIES:
        # Permission 3.3n lets an engineer denote a defect without simulating it; the LLM only answers about runs
        allowed = ("undetected", "unsimulated") if source == "engineer" else ("undetected",)
        if status not in allowed:
            outcome.action = "reject"
            outcome.note = f"'{category}' label on a defect whose status is '{status}'"
            return outcome
    elif category == WITHIN_TOLERANCE:
        if status != "undetected":
            outcome.action = "reject"
            outcome.note = f"'{category}' label on a defect whose status is '{status}'"
            return outcome
        outcome.action = "explain"
        return outcome
    else:
        if status != "unknown":
            outcome.action = "reject"
            outcome.note = (f"'{category}' label on a defect whose status is '{status}': "
                            f"the label describes a failed run that did not happen")
            return outcome
        outcome.action = "explain"
        return outcome

    # Potentially or structurally undetectable: a reason of the right list (Rules 3.4d, 3.4e)
    reasons = REASON_CODES[category]
    rule = RULE_OF_CATEGORY[category]
    given = None
    for key in ("reason_code", "undetectability_category"):
        given = normalize_reason_code(triage.get(key))
        if given:
            break
    explanation = _text(triage.get("category_explanation"))
    if given:
        if given not in reasons:
            outcome.note = f"reason_code '{given}' is not in the list of Rule {rule} ({', '.join(reasons)})"
            return outcome
        code = given
    else:
        code, legacy_explanation, problem = legacy_reason(category, triage.get("technical_reason"))
        if code is None:
            outcome.note = problem
            return outcome
        explanation = explanation or legacy_explanation
    outcome.reason_code = code
    outcome.explanation = explanation
    outcome.explanation_required = reasons[code]["explanation_required"]

    # The reason must fit the defect that the universe describes
    defect_type = str(record.get("type"))
    needed_type = reasons[code]["defect_type"]
    if needed_type and defect_type != needed_type:
        outcome.action = "reject"
        outcome.note = f"reason {code} is about a {needed_type} defect, this defect is a {defect_type}"
        return outcome
    open_scope = info.get("open_scope") or record.get("open_scope")
    if code == "OPEN_ONE_OF_N_PARALLEL" and open_scope == "instance":
        outcome.action = "reject"
        outcome.note = "reason OPEN_ONE_OF_N_PARALLEL on an open that disconnects the whole instance (open_scope 'instance')"
        return outcome

    if source == "llm":
        outcome.action = "propose"
        return outcome
    if outcome.explanation_required and not explanation:
        outcome.note = f"reason {code} of Rule {rule} needs a stated explanation: add 'category_explanation'"
        return outcome
    outcome.action = "apply"
    return outcome


# ======================================================================================================================
# ANSWERS OF THE LLM
# ======================================================================================================================

def parse_llm_answer(raw_text: str) -> dict:
    """The JSON object in an answer of the LLM, with the fields the tool uses in a known spelling. Tolerates what
    models add around or inside the object: code fences, text before and after, capitals and spaces in category and
    reason code, 'null' written as a string. Raises ValueError if no JSON object with a known category is found."""
    text = (raw_text or "").strip()
    text = re.sub(r"^```[a-zA-Z]*\s*", "", text)
    text = re.sub(r"\s*```\s*$", "", text)
    decoder = json.JSONDecoder()
    answer = None
    for start in (m.start() for m in re.finditer(r"\{", text)):
        try:
            candidate, _ = decoder.raw_decode(text[start:])
        except ValueError:
            continue
        if isinstance(candidate, dict) and "category" in {str(k).lower() for k in candidate}:
            answer = {str(k).strip().lower(): v for k, v in candidate.items()}
            break
    if answer is None:
        raise ValueError("no JSON object with a 'category' field in the answer")
    category = normalize_category(answer.get("category"))
    if category is None:
        raise ValueError(f"category '{_text(answer.get('category'))}' is not one of {', '.join(CATEGORIES)}")
    answer["category"] = category
    code = None
    for key in ("reason_code", "undetectability_category"):
        code = normalize_reason_code(answer.get(key))
        if code:
            break
    answer.pop("undetectability_category", None)
    answer["reason_code"] = code if category in UNDETECTABLE_CATEGORIES else None
    # An explanation that says "none" is no explanation; the other texts are kept, on one line
    answer["category_explanation"] = _text(answer.get("category_explanation"))
    for key in ("technical_reason", "suggested_remediation", "circuit_state_analysis"):
        answer[key] = " ".join(str(answer.get(key) or "").split())
    return answer


def make_llm_triage(answer: dict, defect_id: str, status: str, unknown_cause: Optional[str], defect_fp: str,
                    model: Optional[str] = None) -> dict:
    """Content of the triage file for an answer of the LLM. It records that the LLM wrote it, for which defect and for
    which status, so that the answer is not reused when either changes. For an unknown status the category is the cause
    that the tool determined (Recommendation 3.3m): the LLM explains it and cannot change it."""
    category = answer["category"]
    reason_code = answer.get("reason_code")
    if status == "unknown" and unknown_cause in CAUSE_CATEGORY:
        category, reason_code = CAUSE_CATEGORY[unknown_cause], None
    return {
        "defect_id": defect_id,
        "source": "llm",
        "model": model,
        "detection_status": status,
        "unknown_cause": unknown_cause,
        "defect_fingerprint": defect_fp,
        "circuit_state_analysis": answer.get("circuit_state_analysis", ""),
        "category": category,
        "reason_code": reason_code,
        "category_explanation": answer.get("category_explanation", ""),
        "technical_reason": answer.get("technical_reason", ""),
        "suggested_remediation": answer.get("suggested_remediation", ""),
    }


def describe_reason_lists() -> str:
    """The two lists of reason codes as text for the prompt of the LLM, in the tool's words."""
    lines = []
    for category in UNDETECTABLE_CATEGORIES:
        lines.append(f'"{category}" (Rule {RULE_OF_CATEGORY[category]}), reason_code one of:')
        for code, reason in REASON_CODES[category].items():
            need = " - category_explanation is REQUIRED" if reason["explanation_required"] else ""
            lines.append(f"    {code}: {reason['text']}{need}")
    return "\n".join(lines)


# ======================================================================================================================
# REVIEW FILE (output/llm_review.csv)
# ======================================================================================================================

REVIEW_FILE_NAME = "llm_review.csv"
REVIEW_COLUMNS = ["defect_id", "instance", "element", "defect_type", "model", "nodes", "proposed_category",
                  "reason_code", "category_explanation", "technical_reason", "review_status", "reviewer",
                  "reviewer_note", "tool_note", "proposal_fingerprint"]
REVIEW_DECISIONS = ("confirmed", "rejected")


def read_review_file(path) -> tuple:
    """Rows of the review file as dictionaries with lower-case keys and trimmed values, and the delimiter found.
    The file comes back from whatever the reviewer edited it with: comma, semicolon or tab as delimiter, a byte order
    mark, UTF-16 from a spreadsheet, capitals and spaces in the column names are all accepted."""
    raw = Path(path).read_bytes()
    if raw[:2] in (b"\xff\xfe", b"\xfe\xff"):
        text = raw.decode("utf-16")
    else:
        try:
            text = raw.decode("utf-8-sig")
        except UnicodeDecodeError:
            text = raw.decode("cp1252", errors="replace")
    header = next((line for line in text.splitlines() if line.strip()), "")
    delimiter = max((";", ",", "\t"), key=header.count)
    reader = csv.DictReader(io.StringIO(text, newline=""), delimiter=delimiter)
    rows = []
    for row in reader:
        clean = {}
        for key, value in row.items():
            if key is None:
                continue        # cells beyond the last column
            name = re.sub(r"\s+", "_", key.strip().lower())
            clean[name] = " ".join(str(value or "").split())
        if any(clean.values()):
            rows.append(clean)
    return rows, delimiter


def review_file_text(rows: list, delimiter: str = ";") -> str:
    out = io.StringIO(newline="")
    writer = csv.DictWriter(out, fieldnames=REVIEW_COLUMNS, delimiter=delimiter, extrasaction="ignore")
    writer.writeheader()
    for row in rows:
        writer.writerow({column: " ".join(str(row.get(column) or "").split()) for column in REVIEW_COLUMNS})
    return out.getvalue()


def write_review_file(path, rows: list, delimiter: str = ";") -> bool:
    """Writes the review file. The file that was there, which may hold the work of the reviewer, is first copied to
    llm_review.previous.csv; nothing is touched when the content would not change, so that running the analysis twice
    does not replace that copy with the new file. Returns True if the file was written."""
    path = Path(path)
    # utf-8 with byte order mark: spreadsheets then read accented characters correctly
    data = review_file_text(rows, delimiter).encode("utf-8-sig")
    if path.exists():
        if path.read_bytes() == data:
            return False
        shutil.copyfile(path, path.with_name(path.stem + ".previous" + path.suffix))
    path.write_bytes(data)
    return True


# ======================================================================================================================
# DEFECT UNIVERSE DETAILS
# ======================================================================================================================

def annotate_universe_details(path, labels: dict) -> int:
    """Adds to every defect of the Defect Universe Details whether it is potentially or structurally undetectable, with
    the reason (Recommendation 3.1s). 'labels' maps a defect id to (category, reason_code, category_explanation) for
    the labels that were applied; every other defect gets false. The file is rewritten in its own layout, so that it
    differs from the file read only by the added keys. Returns the number of defects flagged true."""
    path = Path(path)
    raw = path.read_text(encoding="utf-8")
    details = json.loads(raw)
    indent_match = re.search(r"\n( +)\S", raw)
    indent = len(indent_match.group(1)) if indent_match else None
    flagged = 0
    for records in details.values():
        if not isinstance(records, list):
            continue
        for record in records:
            if not isinstance(record, dict) or "defect_id" not in record:
                continue        # an element excluded from defect injection: not a defect
            category, code, explanation = labels.get(str(record["defect_id"]), (None, None, None))
            record["potentially_undetectable"] = category == POTENTIALLY_UNDETECTABLE
            record["structurally_undetectable"] = category == STRUCTURALLY_UNDETECTABLE
            record["reason_code"] = code if category in UNDETECTABLE_CATEGORIES else None
            record["category_explanation"] = (explanation or None) if category in UNDETECTABLE_CATEGORIES else None
            flagged += category in UNDETECTABLE_CATEGORIES
    text = json.dumps(details, indent=indent, ensure_ascii=raw.isascii())
    path.write_text(text + ("\n" if raw.endswith("\n") else ""), encoding="utf-8")
    return flagged
