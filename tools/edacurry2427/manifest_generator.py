# @author: Christian Checchetti (chris22checchetti@gmail.com)
# Interactive generator of the EDACurry2427 manifest.
# It asks the questions needed to fill every key read by the tool, proposes defaults taken from the netlists in the
# workspace (subckt, .measure, .include, instances) or from an existing manifest, validates the answers and writes the JSON.
#
# Usage:
#   python generate_manifest.py                         (new manifest)
#   python generate_manifest.py --from manifest.json    (edit an existing one: its values become the defaults)
#   python generate_manifest.py --dut bandgap -o manifest_bandgap.json
#
# Standard library only. Type "?" at any question to see its help.

import argparse
import copy
import getpass
import json
import re
import shutil
import sys
from pathlib import Path

TOOL_DIR = Path(__file__).parent.resolve()
WORKSPACE = TOOL_DIR / "workspace"
NETLIST_EXT = {".hsp", ".sp", ".spi", ".cir", ".net", ".ckt", ".scs", ".inc", ".lib"}
DIALECTS = ["hspice", "eldo", "pspice", "ltspice", "kicad"]          # spectre is not supported by the tool

# Defaults of the PDK process corners (same values used by utility.py when "pdk_corners" is absent)
DEFAULT_PDK_CORNERS = {
    "resistor": {"*": [-25, 25]},
    "capacitor": {"*": [-25, 25]},
    "mosfet": {"w": [-27.5, 27.5], "l": [-27.5, 27.5], "vth0": [-13.5, 13.5], "tox": [-10, 10]},
}
CORNER_CATEGORIES = ["resistor", "capacitor", "inductor", "diode", "mosfet", "bjt", "jfet", "mesfet"]

# Placeholder used by the existing manifests for an empty exclusion list (kept for compatibility with the tool)
EMPTY_EXCLUSION = [{"name": None, "exclusion_reason": None}]


# ======================================================================================================================
# Input helpers
# ======================================================================================================================

class Abort(Exception):
    pass


def _read(prompt: str) -> str:
    try:
        return input(prompt)
    except EOFError:
        raise Abort()


def ask(question: str, default=None, help_text: str = "", validator=None, allow_empty: bool = False) -> str:
    # Free-text question. Enter keeps the default; "?" shows the help
    shown = f" [{default}]" if default not in (None, "") else ""
    while True:
        answer = _read(f"  {question}{shown}: ").strip()
        if answer == "?":
            print(f"    {help_text or 'No help available.'}")
            continue
        if not answer:
            if default not in (None, ""):
                answer = str(default)
            elif allow_empty:
                return ""
            else:
                print("    A value is required.")
                continue
        if validator:
            error = validator(answer)
            if error:
                print(f"    {error}")
                continue
        return answer


def ask_bool(question: str, default: bool, help_text: str = "") -> bool:
    shown = "Y/n" if default else "y/N"
    while True:
        answer = _read(f"  {question} [{shown}]: ").strip().lower()
        if answer == "?":
            print(f"    {help_text or 'No help available.'}")
            continue
        if not answer:
            return default
        if answer in ("y", "yes", "s", "si", "sì"):
            return True
        if answer in ("n", "no"):
            return False
        print("    Answer y or n.")


def ask_float(question: str, default=None, help_text: str = "", min_value=None, max_value=None) -> float:
    def check(value):
        try:
            v = float(value)
        except ValueError:
            return "Enter a number (e.g. 5 or 2.5)."
        if min_value is not None and v < min_value:
            return f"The value must be >= {min_value}."
        if max_value is not None and v > max_value:
            return f"The value must be <= {max_value}."
        return None
    return float(ask(question, default, help_text, check))


def ask_choice(question: str, options: list, default=None, help_text: str = "") -> str:
    for i, opt in enumerate(options, 1):
        print(f"    {i}) {opt}")
    def check(value):
        if value in options or (value.isdigit() and 1 <= int(value) <= len(options)):
            return None
        return f"Choose a number between 1 and {len(options)} or one of the names listed."
    answer = ask(question, default, help_text, check)
    return options[int(answer) - 1] if answer.isdigit() else answer


def ask_list(question: str, default: list = None, help_text: str = "", valid: list = None, allow_empty: bool = False) -> list:
    # Comma-separated list. If "valid" is given, the items not in it are reported and can be confirmed
    default_str = ", ".join(default) if default else None
    while True:
        answer = ask(question, default_str, help_text, allow_empty=allow_empty)
        items = [x.strip() for x in answer.split(",") if x.strip()]
        if valid:
            unknown = [x for x in items if x not in valid]
            if unknown and not ask_bool(f"{', '.join(unknown)} not found in the netlist. Keep anyway?", False):
                continue
        return items


def section(title: str):
    print(f"\n{'=' * 65}\n{title}\n{'=' * 65}")


# ======================================================================================================================
# Netlist inspection (best effort: it only proposes defaults, the user always confirms)
# ======================================================================================================================

def _logical_lines(path: Path) -> list:
    # Joins the "+" continuation lines and drops comments
    lines = []
    try:
        text = path.read_text(encoding="utf-8", errors="ignore")
    except OSError:
        return lines
    for raw in text.splitlines():
        line = raw.split("$")[0].rstrip() if not raw.lstrip().startswith("*") else ""
        if not line.strip():
            continue
        if line.lstrip().startswith("+") and lines:
            lines[-1] += " " + line.lstrip()[1:].strip()
        else:
            lines.append(line.strip())
    return lines


def subckts(path: Path) -> dict:
    # {subckt name: [instance lines]}
    result, current = {}, None
    for line in _logical_lines(path):
        low = line.lower()
        if low.startswith(".subckt"):
            parts = line.split()
            current = parts[1] if len(parts) > 1 else None
            if current:
                result[current] = []
        elif low.startswith(".ends"):
            current = None
        elif current and not line.startswith("."):
            result[current].append(line)
    return result


def instances_and_masters(lines: list) -> tuple:
    names, masters = [], set()
    for line in lines:
        tokens = line.split()
        if not tokens:
            continue
        names.append(tokens[0])
        # the master/model is the last token before the parameters, only for devices that have one
        if tokens[0][0].upper() in "MQDJZX":
            positional = [t for t in tokens[1:] if "=" not in t]
            if positional:
                masters.add(positional[-1])
    return names, sorted(masters)


def measures(path: Path) -> list:
    found = []
    for line in _logical_lines(path):
        m = re.match(r"\.meas(?:ure)?\s+\w+\s+(\w+)", line, re.IGNORECASE)
        if m:
            found.append(m.group(1))
    return found


def includes(path: Path) -> list:
    found = []
    for line in _logical_lines(path):
        m = re.match(r"\.(?:inc|include|lib)\s+['\"]?([^'\"\s]+)", line, re.IGNORECASE)
        if m:
            found.append(m.group(1))
    return found


def analysis_lines(path: Path) -> list:
    return [l for l in _logical_lines(path) if re.match(r"\.(tran|ac|dc|op|noise)\b|\.meas", l, re.IGNORECASE)]


def has_options(path: Path) -> bool:
    return any(re.match(r"\.options?\b", l, re.IGNORECASE) for l in _logical_lines(path))


# ======================================================================================================================
# Questions
# ======================================================================================================================

def choose_dut(defaults: dict, dut_arg: str) -> tuple:
    section("1. Design under test")
    duts = sorted(p.name for p in WORKSPACE.iterdir() if p.is_dir()) if WORKSPACE.exists() else []
    default = dut_arg or defaults.get("dut")
    if duts:
        dut = ask_choice("DUT (folder in workspace/, same name as the subckt to analyze)", duts,
                         default if default in duts else None,
                         "The DUT selects the folder workspace/<dut>/ and the subckt on which the defect universe is built "
                         "(application circuitry, Rule 3.1c). The tool requires that the netlist is named tb_<dut>.*")
    else:
        print(f"    No workspace found in {WORKSPACE}: the netlist cannot be inspected.")
        dut = ask("DUT name", default)
    dut_dir = WORKSPACE / dut
    netlist = next((p for p in sorted(dut_dir.glob(f"tb_{dut}.*")) if p.suffix.lower() in NETLIST_EXT), None) if dut_dir.exists() else None
    entry_points = []
    if dut_dir.exists():
        for p in sorted(dut_dir.iterdir()):
            if p.is_file() and p.suffix.lower() in NETLIST_EXT and netlist and p != netlist and not p.name.startswith(("@", "optimized_")):
                if any(Path(i).name == netlist.name for i in includes(p)):
                    entry_points.append(p)
    if netlist:
        found = subckts(netlist)
        print(f"    Netlist: {netlist.name}; subckt found: {', '.join(found) or 'none'}")
        if dut not in found:
            print(f"    WARNING: the netlist has no .SUBCKT named '{dut}': the defect universe would be empty.")
    else:
        print(f"    WARNING: tb_{dut}.* not found in {dut_dir}: the tool will not start.")
    if entry_points:
        print(f"    Entry point(s) that include the netlist: {', '.join(p.name for p in entry_points)}")
    return dut, netlist, entry_points


def ask_test(defaults: dict, dut: str, netlist, entry_points: list) -> dict:
    section("2. Test (Rules 3.3a, 3.7a; Rec. 3.7d)")
    out = {}
    entry = entry_points[0] if entry_points else None
    if len(entry_points) > 1:
        names = [p.name for p in entry_points]
        entry = entry_points[names.index(ask_choice("Entry point used for the campaign", names, names[0]))]

    out["dialect"] = ask_choice("Netlist dialect", DIALECTS, defaults.get("dialect", "hspice"),
                                "Sets the ngspice compatibility mode. Spectre netlists are not supported.")

    found_meas = measures(entry) if entry else []
    if found_meas:
        print(f"    .measure found in {entry.name}: {', '.join(found_meas)}")
    out["cmp_vars"] = ask_list("Measured variables compared with the golden run (comma separated)",
                               defaults.get("cmp_vars") or found_meas or None,
                               "Names of the .measure results that decide detection. A defect is detected if at least "
                               "one of them falls outside its pass limits.",
                               valid=found_meas or None)

    out["tolerance_limit"] = ask_float("Tolerance limit in % of the golden value", defaults.get("tolerance_limit", 5.0),
                                       "Pass limits = golden value +/- this percentage, for every variable without absolute limits.",
                                       min_value=0.0)

    limits = copy.deepcopy(defaults.get("test_limits") or {})
    if ask_bool("Do some variables need ABSOLUTE limits instead of the % tolerance?", bool(limits),
                "Needed for quantities with a nominal value close to 0 (output in power-down, leakage current): a "
                "+/-% of almost 0 gives limits that any noise exceeds."):
        for var in out["cmp_vars"]:
            current = limits.get(var)
            if not ask_bool(f"Absolute limits for {var}?", current is not None):
                limits.pop(var, None)
                continue
            lower = ask_float(f"  {var} lower limit", (current or {}).get("lower"))
            upper = ask_float(f"  {var} upper limit", (current or {}).get("upper"), min_value=lower)
            limits[var] = {"lower": lower, "upper": upper}
    else:
        limits = {}
    if limits:
        out["test_limits"] = limits

    default_tb = defaults.get("testbench") or (f"{entry.name} + {netlist.name}" if entry and netlist else None)
    out["testbench"] = ask("Testbench identification for the Summary", default_tb,
                           "Rule 3.7a: the Defect Coverage Summary must identify the test used.")

    hint = analysis_lines(entry) if entry else []
    if hint and not defaults.get("test_description"):
        print("    Analysis and measures found:\n      " + "\n      ".join(hint))
    out["test_description"] = ask("Short description of the test (stimulus, operating modes, measurement windows)",
                                  defaults.get("test_description"),
                                  "Rec. 3.7d: description of the tests. Leave empty to declare 3.7d not exercised.",
                                  allow_empty=True)
    if not out["test_description"]:
        del out["test_description"]
    return out, entry


def ask_process(defaults: dict, entry) -> dict:
    section("3. Process model and simulator")
    pm = defaults.get("process_model") or {}
    found = includes(entry) if entry else []
    models = [f for f in found if Path(f).suffix.lower() != Path(entry.name).suffix.lower() or "model" in f.lower()] if entry else []
    process = {
        "pdk_name": ask("PDK / process name", pm.get("pdk_name")),
        "model_family": ask("Model family (e.g. BSIM4 (Level 54))", pm.get("model_family"), allow_empty=True),
        "corner": ask("Process corner simulated", pm.get("corner", "TT (Typical)"),
                      "Only the typical corner is supported (Rec. 3.3j is declared not exercised)."),
        "model_files": ask_list("Model files (paths relative to the DUT folder)", pm.get("model_files") or models or None,
                                "They are part of the campaign signature: if they change, the simulations are run again.",
                                allow_empty=True),
    }
    if not process["model_family"]:
        del process["model_family"]

    acc = defaults.get("simulator_accuracy") or {}
    note = ("No .options in the entry point: ngspice default accuracy." if entry and not has_options(entry)
            else "The entry point sets .options: compare them with the design verification settings.")
    verified = ask_bool("Has the simulator accuracy been VERIFIED against the design verification settings?",
                        bool(acc.get("verified")),
                        "Rec. 3.3l. Answer yes only if you actually compared them; otherwise 3.3l is declared not exercised.")
    description = ask("Simulator accuracy description", acc.get("description") or f"ngspice. {note}", allow_empty=True)
    return {"process_model": process, "simulator_accuracy": {"verified": verified, "description": description}}


def ask_universe(defaults: dict, netlist, dut: str) -> dict:
    section("4. Defect universe options")
    opt = defaults.get("perform_optimization") or {}
    out = {"perform_optimization": {
        "merge": ask_bool("Merge identical parallel elements (Perm. 3.1x)?", opt.get("merge", True),
                          "Identical elements in parallel are merged into one with M = N; defects are injected into the merged netlist."),
        "collapse": ask_bool("Collapse the opens of two-terminal elements (Rec. 3.1t)?", opt.get("collapse", True),
                             "The opens on the two terminals of R, L, C, D become one defect with summed weight."),
    }}
    out["include_bulk_opens"] = ask_bool("Include opens on the MOS bulk / BJT substrate terminal?",
                                         defaults.get("include_bulk_opens", True),
                                         "Perm. 3.1z: with a shared substrate the bulk open may be omitted (weight 0 with justification).")

    names, masters = instances_and_masters(subckts(netlist).get(dut, [])) if netlist else ([], [])
    excl = defaults.get("excluded_target") or {}
    print("\n  Exclusions (Rule 3.1m: every excluded element needs a justification)")
    out["excluded_target"] = {
        "components": ask_exclusions("components", "instance", excl.get("components"), names),
        "contents": ask_exclusions("contents", "model/master", excl.get("contents"), masters),
        "parameters": ask_exclusions("parameters", "parameter", excl.get("parameters"), None),
    }
    return out


def ask_exclusions(key: str, label: str, current, valid) -> list:
    current = [e for e in (current or []) if isinstance(e, dict) and e.get("name")]
    if current:
        print(f"    Current {key}: " + "; ".join(f"{e['name']} ({e.get('exclusion_reason')})" for e in current))
    if not ask_bool(f"Exclude some {label}s?", bool(current)):
        return copy.deepcopy(EMPTY_EXCLUSION)
    if current and ask_bool(f"Keep the current {key} exclusions as they are?", True):
        return current
    if valid:
        print(f"    Available: {', '.join(valid)}")
    result = []
    while True:
        name = ask(f"{label} to exclude (empty to finish)", allow_empty=True)
        if not name:
            break
        if valid and name not in valid and not ask_bool(f"{name} not found in the DUT. Keep anyway?", False):
            continue
        reason = ask(f"Justification for excluding {name}", help_text="Rule 3.1m: the justification is required and is printed in the Summary.")
        result.append({"name": name, "exclusion_reason": reason})
    return result or copy.deepcopy(EMPTY_EXCLUSION)


def ask_corners(defaults: dict) -> dict:
    section("5. PDK process corners for parametric defects (Rules 3.2d/3.2e)")
    corners = copy.deepcopy(defaults.get("pdk_corners") or DEFAULT_PDK_CORNERS)
    print("    Deviation of the MIN and MAX process corner from typical, in %, per category and parameter ('*' = any):")
    for cat, params in corners.items():
        print(f"      {cat}: " + ", ".join(f"{p} [{v[0]}, {v[1]}]" for p, v in params.items()))
    if not ask_bool("Change these values (e.g. with the ones of your PDK)?", False,
                    "The defaults are assumptions, not PDK data: if the PDK corners are available, use them."):
        return corners
    while True:
        cat = ask(f"Category ({', '.join(CORNER_CATEGORIES)}; empty to finish)", allow_empty=True,
                  validator=lambda c: None if c in CORNER_CATEGORIES else "Unknown category.")
        if not cat:
            return corners
        param = ask("Parameter (e.g. vth0, or * for all)", "*").lower()
        low = ask_float("MIN corner deviation in %", (corners.get(cat, {}).get(param) or [None])[0], max_value=0)
        high = ask_float("MAX corner deviation in %", (corners.get(cat, {}).get(param) or [None, None])[1], min_value=0)
        corners.setdefault(cat, {})[param] = [low, high]


def ask_llm(defaults: dict) -> dict:
    section("6. LLM triage")
    accept = ask_bool("Apply LLM 'potentially/structurally undetectable' classifications WITHOUT human review?",
                      defaults.get("accept_unreviewed_llm_classification", False),
                      "Not recommended: those classifications change the detectable coverage (Rule 3.4c) and "
                      "Rules 3.4d/3.4e require a stated reason for each defect. Default: no (review in llm_review.csv).")
    if accept:
        print("    WARNING: unreviewed classifications will be applied and marked 'accepted_without_review'.")
    token = defaults.get("github_token") or ""
    if token and ask_bool("Keep the GitHub token already in the manifest?", True):
        pass
    else:
        token = getpass.getpass("  GitHub token (input hidden): ").strip()
        while not token:
            print("    The tool requires a token.")
            token = getpass.getpass("  GitHub token (input hidden): ").strip()
    return {"accept_unreviewed_llm_classification": accept, "github_token": token}


def ask_limitations(defaults: dict) -> dict:
    section("7. Known limitations (mandatory Rules not fully satisfied)")
    current = [l for l in (defaults.get("known_limitations") or []) if isinstance(l, dict) and l.get("description")]
    for l in current:
        print(f"    - Rules {', '.join(l.get('rules') or [])}: {l['description']}")
    if current and ask_bool("Keep these limitations?", True):
        result = current
    else:
        result = []
    if ask_bool("Add a known limitation?", False,
                "E.g. a parser bug that prevents some defects from being generated. It is printed in the Summary, "
                "separately from the recommendations/permissions not exercised."):
        while True:
            rules = ask_list("Rules involved (e.g. 3.1a, 3.1b; empty to finish)", allow_empty=True)
            if not rules:
                break
            result.append({"rules": rules, "description": ask("Description")})
    return {"known_limitations": result} if result else {}


# ======================================================================================================================
# Main
# ======================================================================================================================

def main():
    parser = argparse.ArgumentParser(description="Interactive generator of the EDACurry2427 manifest")
    parser.add_argument("--from", dest="source", help="Existing manifest to edit: its values become the defaults")
    parser.add_argument("--dut", help="DUT to preselect")
    parser.add_argument("-o", "--output", help="Output file (default: the --from file, or manifest_<dut>.json)")
    args = parser.parse_args()

    defaults = {}
    if args.source:
        try:
            defaults = json.loads(Path(args.source).read_text(encoding="utf-8"))
            print(f"Editing {args.source}: press Enter to keep each current value.")
        except (OSError, json.JSONDecodeError) as e:
            sys.exit(f"Unable to read {args.source}: {e}")
    print("Type '?' at any question for help, Ctrl+C to quit without saving.")

    try:
        dut, netlist, entry_points = choose_dut(defaults, args.dut)
        manifest = {"dut": dut}
        test, entry = ask_test(defaults, dut, netlist, entry_points)
        manifest.update(test)
        manifest.update(ask_process(defaults, entry))
        manifest.update(ask_universe(defaults, netlist, dut))
        manifest["pdk_corners"] = ask_corners(defaults)
        manifest.update(ask_limitations(defaults))
        manifest.update(ask_llm(defaults))
    except (KeyboardInterrupt, Abort):
        print("\nAborted: nothing has been written.")
        sys.exit(1)

    # Keys of the source manifest that this tool does not ask about are kept unchanged
    for key, value in defaults.items():
        manifest.setdefault(key, value)

    output = Path(args.output or args.source or f"manifest_{dut}.json")
    preview = dict(manifest, github_token="***" if manifest.get("github_token") else "")
    section("Summary")
    print(json.dumps(preview, indent=4, ensure_ascii=False))
    try:
        if not ask_bool(f"Write {output}?", True):
            print("Nothing has been written.")
            return
    except (KeyboardInterrupt, Abort):
        print("\nAborted: nothing has been written.")
        return
    if output.exists():
        backup = output.with_name(output.name + ".bak")
        shutil.copyfile(output, backup)
        print(f"Previous version saved as {backup.name}")
    output.write_text(json.dumps(manifest, indent=4, ensure_ascii=False) + "\n", encoding="utf-8")
    print(f"Manifest written: {output}")
    print("REMINDER: the manifest contains the GitHub token: keep it out of git (.gitignore).")
    if entry_points:
        print(f"Run: python edacurry2427.py -dut {dut} -i {entry_points[0].name} -m {output.name} -t <timeout_s>")


if __name__ == "__main__":
    main()
