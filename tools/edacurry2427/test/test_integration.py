"""The parts of the tool agree with each other: what the defect universe says about a defect (terminals, scope of an
open, parameters, collapsed and merged defects) reaches the Defect Coverage Details, the fingerprints of the review and
the checks on the labels, and survives the analysis in the Defect Universe Details.

- defect_coverage_details.json: the keys of the defect record, then what the defect is applied to;
- the Defect Universe Details are written after merging and collapsing, with the element list, and the analysis adds
  its flags without touching any other key;
- fingerprints tell apart the open in one of M parallel devices and the open of the whole instance, and an "open in
  one of N in parallel" label is accepted on the first and rejected on the second;
- a label of an engineer that names its element (and, if wanted, the type and the terminals of the defect) is applied
  only to that defect; a label bound to the id alone keeps working and is counted in one warning;
- the LLM triage runs without its dashboard when there is no terminal (plain progress lines).

No simulation and no LLM: the universe is built by the tool's DefectEngine from a small netlist, the results are
written by hand, and a local HTTP server stands in for llama-server. Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_integration.py
or directly with python."""
import http.server
import json
import re
import shutil
import subprocess
import sys
import tempfile
import threading
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent))
sys.path.append(str(Path(__file__).resolve().parent.parent))
from synthetic_campaign import EngineCampaign, ENGINE_NETLIST, GOLDEN, manifest
from src import analyzer as analyzer_module
from src import review

SU = "structurally_undetectable"
PU = "potentially_undetectable"
TOOL_DIR = Path(__file__).resolve().parent.parent
RECORD_KEYS = ["id", "component_category", "type", "instance_name", "node_terminals", "model_name", "multiplier", "weight",
               "0_weight_justification", "collapsed", "merged", "detection_status", "undetectability_reason",
               "technical_reason", "suggested_remediation"]
ADDED_BY_THE_ANALYSIS = {"potentially_undetectable", "structurally_undetectable", "reason_code", "category_explanation"}
# Control characters other than new line and tab: escape sequences, carriage returns, backspaces
CONTROL_CODES = re.compile(r"[\x00-\x08\x0b-\x1f\x7f\x9b]")


def info_of(campaign, defect_id: str) -> dict:
    return next(d.get_info() for d in campaign.universe if d.get_info()["defect_record"]["id"] == defect_id)


# ----------------------------------------------------------------------------------------------------------------------
# Defect Coverage Details
# ----------------------------------------------------------------------------------------------------------------------

def test_coverage_details_say_what_each_defect_is_applied_to():
    with tempfile.TemporaryDirectory() as d:
        c = EngineCampaign(d)
        c.all_undetected()
        c.analyze()
        details = c.coverage_details()
        assert set(details) == {defect.get_info()["defect_record"]["id"] for defect in c.universe}
        for identifier, record in details.items():
            # The keys that the existing scripts read keep their names and their order; the new ones follow
            assert list(record)[:15] == RECORD_KEYS, identifier
            assert record["id"] == identifier and record["detection_status"] == "undetected"
            for key in analyzer_module.COVERAGE_DETAIL_KEYS:
                assert key in record, (identifier, key)

        # An open: its terminal, the position of the terminal on the instance line, its scope
        one = details[c.find("M1", "open", "D", scope="one_of_m")]
        whole = details[c.find("M1", "open", "D", scope="instance")]
        assert (one["terminals"], one["terminal_index"], one["open_scope"]) == (["D"], 0, "one_of_m")
        assert (whole["terminals"], whole["terminal_index"], whole["open_scope"]) == (["D"], 0, "instance")
        assert one["parameters"] is None and one["collapsed_from"] is None
        gate = details[c.find("M2", "open", "G", model="open_gate_model")]
        assert (gate["terminals"], gate["terminal_index"], gate["open_scope"]) == (["G"], 1, "terminal")
        # A collapsed short: the defects it stands for, with their terminals and weights (Rule 3.5a)
        short = details[c.find("M2", "short", "D-S")]
        assert short["terminals"] == ["D", "S"] and short["open_scope"] is None and short["collapsed"] == 4
        assert [entry["terminals"] for entry in short["collapsed_from"]] == [["D", "S"], ["D", "B"], ["G", "S"], ["G", "B"]]
        assert abs(sum(entry["weight"] for entry in short["collapsed_from"]) - short["weight"]) < 1e-12
        # A parametric defect: every parameter that it changes, with the typical, corner and defective values
        parametric = details[c.find("R1", "parametric", "MAX")]
        assert parametric["terminals"] is None and parametric["open_scope"] is None
        assert parametric["parameters"] == [{"name": "r", "typical_value": 10e3, "corner_value": 12.5e3,
                                             "defective_value": 15e3, "positional": True}]
        # The note of an instance whose multiplier is not a whole number of devices
        assert "not a whole number of parallel devices" in details[c.find("R3", "short", "P-N")]["note"]
        assert "note" not in one
        # The file can be written as it is
        json.dumps(details)


# ----------------------------------------------------------------------------------------------------------------------
# Defect Universe Details: written after merge and collapse, kept whole by the analysis
# ----------------------------------------------------------------------------------------------------------------------

def test_universe_details_are_written_after_merge_and_collapse():
    # The tool's own command line, on a private copy (it looks for its workspace next to itself)
    with tempfile.TemporaryDirectory() as d:
        tool = Path(d) / "repo" / "tools" / "edacurry2427"
        tool.mkdir(parents=True)
        shutil.copy2(TOOL_DIR / "edacurry2427.py", tool / "edacurry2427.py")
        shutil.copytree(TOOL_DIR / "src", tool / "src", ignore=shutil.ignore_patterns("__pycache__"))
        (Path(d) / "repo" / "build").symlink_to(TOOL_DIR.parent.parent / "build")
        workspace = tool / "workspace" / "CELL"
        workspace.mkdir(parents=True)
        (workspace / "tb_CELL.hsp").write_text(ENGINE_NETLIST)
        manifest_file = workspace / "manifest_CELL.json"
        manifest_file.write_text(json.dumps(manifest(dut="CELL", perform_optimization={"merge": True, "collapse": True})))
        run = subprocess.run([sys.executable, str(tool / "edacurry2427.py"), "-dut", "CELL", "-m", str(manifest_file),
                              "--universe-only"], cwd=tool, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT, text=True, timeout=300)
        assert run.returncode == 0, run.stdout[-3000:]
        records = json.loads((workspace / "output" / "defect_universe_details.json").read_text())["CELL"]
        elements = json.loads((workspace / "output" / "defect_universe_elements.json").read_text())["CELL"]

    by_element = lambda name: [r for r in records if r["defect_instance"] == f"CELL.{name}"]
    # Merged (Permission 3.1x, Rule 3.1l): R5 is gone, R4 stands for two elements and has M = 2
    assert by_element("R5") == [] and all(r["merged"] == 2 and r["multiplier"] == "2" for r in by_element("R4"))
    assert [row for row in elements if row["instance_name"] == "CELL.R5"] == []
    row = next(row for row in elements if row["instance_name"] == "CELL.R4")
    assert (row["merged"], row["multiplier"], row["terminals"]) == (2, 2, {"P": "vdd", "N": "n1"})
    # Collapsed (Recommendations 3.1t, 3.2p): the saved details already carry the collapsed defects
    opens = [r for r in by_element("R1") if r["defect_type"] == "open"]
    assert [r["weight"] for r in opens] == [12.5, 0] and opens[0]["collapsed"] == 2 and opens[1]["collapsed_into"] == opens[0]["defect_id"]
    shorts = [r for r in by_element("M2") if r["defect_type"] == "short" and r["weight"] > 0]
    assert len(shorts) == 1 and len(shorts[0]["collapsed_from"]) == 4
    # The element list has every element of the DUT, also those without defects
    assert {row["instance_name"].split(".")[1] for row in elements} == {"M1", "M2", "M3", "Q1", "R1", "R2", "C1", "D1", "V1", "S1", "R3", "R4"}
    assert next(row for row in elements if row["instance_name"] == "CELL.S1")["supported"] is False


def test_the_analysis_keeps_every_key_of_the_universe_details():
    with tempfile.TemporaryDirectory() as d:
        c = EngineCampaign(d)
        c.all_undetected()
        before = json.loads(c.details_file.read_text())
        c.label(c.find("M1", "short", "D-G"), category=SU, reason_code="SHORT_SAME_VOLTAGE_NODES", technical_reason="x",
                suggested_remediation="None", instance_name="CELL.M1")
        analyzer, _ = c.analyze()
        assert analyzer.get_analysis_info()["universe_details_annotated"] is True
        after = json.loads(c.details_file.read_text())

        assert list(after) == list(before) and len(after["CELL"]) == len(before["CELL"])
        seen = set()
        for old, new in zip(before["CELL"], after["CELL"]):
            # Every key written by the defect engine is still there, in its place and with its value
            assert list(new)[:len(old)] == list(old) and all(new[key] == old[key] for key in old), old.get("defect_id")
            added = set(new) - set(old)
            assert added == (ADDED_BY_THE_ANALYSIS if "defect_id" in old else set()), (old.get("defect_id"), added)
            seen |= set(old)
        # ... and those are the keys of the universe: terminals, scopes, parameters, collapsed and merged defects
        assert {"terminals", "terminal_index", "open_scope", "collapsed_from", "collapsed_into", "parameters",
                "principal_quantity", "corner_source", "df_pdk", "note", "merged", "collapsed", "z_w_j"} <= seen
        flagged = [r["defect_id"] for r in after["CELL"] if r.get("structurally_undetectable")]
        assert flagged == [c.find("M1", "short", "D-G")]


# ----------------------------------------------------------------------------------------------------------------------
# Fingerprints and label checks on the fields of the universe
# ----------------------------------------------------------------------------------------------------------------------

def test_fingerprints_use_the_fields_of_the_universe():
    with tempfile.TemporaryDirectory() as d:
        c = EngineCampaign(d)
        fingerprints = {}
        for defect in c.universe:
            info = defect.get_info()
            fingerprints.setdefault(review.defect_fingerprint(info), []).append(info["defect_record"]["id"])
        # No two defects of the universe have the same fingerprint
        assert all(len(ids) == 1 for ids in fingerprints.values()), [ids for ids in fingerprints.values() if len(ids) > 1]

        one = info_of(c, c.find("M1", "open", "D", scope="one_of_m"))
        whole = info_of(c, c.find("M1", "open", "D", scope="instance"))
        # The two opens of the drain of M1 are on the same element, terminal, node and model: only the scope differs
        assert (one["terminals"], one["defect_record"]["node_terminals"]) == (whole["terminals"], whole["defect_record"]["node_terminals"])
        assert (one["open_scope"], whole["open_scope"]) == ("one_of_m", "instance")
        assert review.defect_fingerprint(one) != review.defect_fingerprint(whole)
        assert review.defect_fingerprint({**one, "open_scope": "instance"}) == review.defect_fingerprint(whole)
        # A fingerprint follows the terminals of a short and the parameters of a parametric defect
        short = info_of(c, c.find("M1", "short", "D-G"))
        assert review.defect_fingerprint({**short, "terminals": ["D", "S"]}) != review.defect_fingerprint(short)
        low, high = info_of(c, c.find("R1", "parametric", "MIN")), info_of(c, c.find("R1", "parametric", "MAX"))
        assert low["parameters"][0]["defective_value"] == 5e3 and high["parameters"][0]["defective_value"] == 15e3
        changed = {**high, "parameters": [{**high["parameters"][0], "defective_value": 16e3}], "defective_value": 16e3}
        assert review.defect_fingerprint(changed) != review.defect_fingerprint(high)
        # ... and does not depend on the id
        renamed = {**short, "defect_record": {**short["defect_record"], "id": "D999"}}
        assert review.defect_fingerprint(renamed) == review.defect_fingerprint(short)


def test_open_in_one_of_n_parallel_needs_an_open_of_one_device():
    with tempfile.TemporaryDirectory() as d:
        c = EngineCampaign(d)
        c.all_undetected()
        one = c.find("M1", "open", "D", scope="one_of_m")
        whole = c.find("M1", "open", "D", scope="instance")
        single = c.find("M2", "open", "D")                  # M = 1: the parallel elements may be other instances
        label = dict(category=PU, reason_code="OPEN_ONE_OF_N_PARALLEL", technical_reason="One of the parallel fingers.",
                     suggested_remediation="None", instance_name="CELL.M1")
        c.label(one, **label)
        c.label(whole, **label)
        c.label(single, **{**label, "instance_name": "CELL.M2"})
        _, printed = c.analyze()

        assert (c.record(one)["label_status"], c.record(one)["undetectability_reason"]) == ("applied", PU)
        assert c.record(one)["reason_code"] == "OPEN_ONE_OF_N_PARALLEL"
        assert c.record(whole)["label_status"] == "rejected_by_tool" and c.record(whole)["undetectability_reason"] is None
        assert "open_scope 'instance'" in c.record(whole)["label_note"] and f"label of {whole} discarded by the tool" in printed
        assert (c.record(single)["label_status"], c.record(single)["undetectability_reason"]) == ("applied", PU)
        # The same from the LLM: a proposal on the open of one device, nothing on the open of the whole instance
        for identifier in (one, whole):
            c.label(identifier, source="llm", category=PU, reason_code="OPEN_ONE_OF_N_PARALLEL", technical_reason="x")
        c.analyze()
        assert c.record(one)["label_status"] == "pending_review" and c.record(whole)["label_status"] == "rejected_by_tool"
        assert [row["defect_id"] for row in c.review_rows()] == [one]


# ----------------------------------------------------------------------------------------------------------------------
# Labels of an engineer and defect ids that move
# ----------------------------------------------------------------------------------------------------------------------

def test_engineer_labels_follow_their_defect_not_its_id():
    with tempfile.TemporaryDirectory() as d:
        c = EngineCampaign(d)
        c.all_undetected()
        engineer = dict(category=SU, reason_code="SHORT_SAME_VOLTAGE_NODES", technical_reason="x", suggested_remediation="None")
        named = c.find("M1", "short", "D-G")
        typed = c.find("M2", "short", "D-S")                # stands for D-S, D-B, G-S and G-B, collapsed
        by_id = c.find("R1", "short", "P-N")
        moved = c.find("R2", "short", "P-N")                # the label was written when this id belonged to M3
        other_type = c.find("C1", "short", "P-N")           # ... to an open of C1
        other_terminals = c.find("M3", "short", "D-G")      # ... to the G-S short of M3
        collapsed_pair = c.find("M3", "short", "G-S")       # stands for G-S and G-B

        c.label(named, instance_name="CELL.M1", **engineer)
        c.label(typed, instance_name="CELL.M2", defect_type="short", terminals=["G", "B"], **engineer)
        c.label(by_id, **engineer)
        c.label(moved, instance_name="CELL.M3", **engineer)
        c.label(other_type, instance_name="CELL.C1", defect_type="open", **engineer)
        c.label(other_terminals, instance_name="CELL.M3", defect_type="short", terminals="G-S", **engineer)
        c.label(collapsed_pair, instance_name="CELL.M3", terminals="B-G", **engineer)
        analyzer, printed = c.analyze()

        # Applied: the label that names its element, with or without type and terminals (in any order, and any of the
        # pairs of a collapsed defect), and the label without those keys, as before
        for identifier in (named, typed, by_id, collapsed_pair):
            assert (c.record(identifier)["label_status"], c.record(identifier)["undetectability_reason"]) == ("applied", SU), identifier
        # Not applied: the id now belongs to another element, to a defect of another type, to other terminals
        for identifier, words in ((moved, "names instance CELL.M3"), (other_type, "is about a open defect"),
                                  (other_terminals, "is about the terminals G-S")):
            record = c.record(identifier)
            assert record["label_status"] == "stale" and record["undetectability_reason"] is None, record
            assert words in record["label_note"], record["label_note"]
            assert f"triage file of {identifier} ignored" in printed
        assert analyzer.get_analysis_info()["label_counts"]["stale"] == 3

        # One warning, with the number of labels that are bound to their id alone
        warnings = [line for line in printed.splitlines() if "identify their defect by its id only" in line]
        assert len(warnings) == 1 and warnings[0].startswith("[Analyzer::analyze] WARNING: 1 labels written by an engineer")
        assert by_id in warnings[0] and '"instance_name"' in warnings[0]
        assert analyzer.get_analysis_info()["labels_by_id_only"] == 1
        # The hierarchical name of the element is accepted too (see Analyzer._instance_path)
        c.label(by_id, instance_name="XDUT.R1", **engineer)
        analyzer, printed = c.analyze(instance_paths={"CELL": "XDUT"})
        assert c.record(by_id)["label_status"] == "applied" and "identify their defect by its id only" not in printed
        assert analyzer.get_analysis_info()["labels_by_id_only"] == 0


# ----------------------------------------------------------------------------------------------------------------------
# LLM triage without the dashboard
# ----------------------------------------------------------------------------------------------------------------------

class CannedLlamaServer:
    """Local stand-in for llama-server: answers every POST with a canned answer for the defect named in the prompt."""

    def __init__(self, answers: dict):
        asked = self.asked = []

        class Handler(http.server.BaseHTTPRequestHandler):
            def do_POST(self):
                body = json.loads(self.rfile.read(int(self.headers["Content-Length"])))
                defect_id = body["prompt"].split('"defect_id": "')[1].split('"')[0]
                asked.append(defect_id)
                answer = answers.get(defect_id, {"category": "within_tolerance", "technical_reason": "Inside the limits.",
                                                 "suggested_remediation": "Tighter limits."})
                content = json.dumps({"content": answer if isinstance(answer, str) else json.dumps(answer),
                                      "model": "/models/canned-model.gguf"}).encode("utf-8")
                self.send_response(200)
                self.send_header("Content-Type", "application/json")
                self.send_header("Content-Length", str(len(content)))
                self.end_headers()
                self.wfile.write(content)

            def log_message(self, *args):
                pass

        self.httpd = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        self.url = f"http://127.0.0.1:{self.httpd.server_address[1]}/completion"
        threading.Thread(target=self.httpd.serve_forever, daemon=True).start()

    def close(self):
        self.httpd.shutdown()
        self.httpd.server_close()


def test_llm_triage_runs_without_the_dashboard():
    with tempfile.TemporaryDirectory() as d:
        c = EngineCampaign(d)
        undetected = [c.find("M1", "short", "D-G"), c.find("R1", "open", "P"), c.find("M1", "open", "D", scope="one_of_m"),
                      c.find("C1", "parametric", "MIN")]
        for defect in c.universe:
            identifier = defect.get_info()["defect_record"]["id"]
            if identifier in undetected:
                c.result(identifier, **GOLDEN)
            else:
                c.result(identifier, v_out=1.5, i_q=1e-3)           # detected: nothing to ask
        answers = {
            undetected[0]: {"category": "Structurally Undetectable", "reason_code": "short same voltage nodes",
                            "technical_reason": "Both nodes are driven by the same source.", "suggested_remediation": "None"},
            undetected[2]: {"category": PU, "reason_code": "OPEN_ONE_OF_N_PARALLEL", "technical_reason": "One of two fingers."},
            undetected[3]: "I cannot answer in JSON.",
        }
        server = CannedLlamaServer(answers)
        managers = []

        class LocalManager:
            """In place of LlmManager: no download, no GPU; the 'server' is the local stand-in."""
            def __init__(self, token):
                self.token = token
                self.started = self.stopped = False
                self.server_url = server.url
                managers.append(self)

            def start_llama_server(self):
                self.started = True

            def get_parallel_workers(self):
                return 2

            def stop_llama_server(self):
                self.stopped = True

        class NoDashboard:
            def __init__(self, *args, **kwargs):
                raise AssertionError("the dashboard was created in a headless run")

        original = analyzer_module.LlmManager, analyzer_module.TriageDashboard
        analyzer_module.LlmManager, analyzer_module.TriageDashboard = LocalManager, NoDashboard
        try:
            # headless as edacurry2427.py passes it from the campaign director; then decided by the tool itself (the
            # output of the test is not a terminal)
            analyzer, printed = c.analyze(llm_triage=True, github_token="token", headless=True)
            assert sorted(server.asked) == sorted(undetected), server.asked
            assert len(managers) == 1 and managers[0].token == "token" and managers[0].started and managers[0].stopped
            # Plain progress lines, one per defect, and the problem of the answer that was not usable
            assert f"[Analyzer] LLM triage of {len(undetected)} defects on 2 workers, without the dashboard (headless)" in printed
            progress = re.findall(r"\[Analyzer\] LLM triage: (\d+)/(\d+) processed \(@(\w+)\)", printed)
            assert [(int(done), int(total)) for done, total, _ in progress] == [(n, 4) for n in (1, 2, 3, 4)], progress
            assert sorted(identifier for _, _, identifier in progress) == sorted(undetected)
            assert f"answer for @{undetected[3]} not usable" in printed
            assert not CONTROL_CODES.search(printed), repr(CONTROL_CODES.search(printed))

            # The answers are in the triage files, with their provenance, and go through the review as usual
            saved = json.loads((c.triage / f"triage@{undetected[0]}.json").read_text())
            assert (saved["source"], saved["model"], saved["category"], saved["reason_code"]) == \
                ("llm", "canned-model.gguf", SU, "SHORT_SAME_VOLTAGE_NODES")
            assert saved["defect_fingerprint"] == review.defect_fingerprint(info_of(c, undetected[0]))
            assert c.record(undetected[0])["label_status"] == "pending_review" and c.record(undetected[0])["undetectability_reason"] is None
            assert c.record(undetected[1])["label_status"] == "explanatory" and c.record(undetected[1])["llm_generated_text"] is True
            assert c.record(undetected[2])["label_status"] == "pending_review"
            assert not (c.triage / f"triage@{undetected[3]}.json").exists()
            assert sorted(row["defect_id"] for row in c.review_rows()) == sorted(undetected[:1] + undetected[2:3])
            assert analyzer.get_analysis_info()["pending_proposals"] == 2

            # Second run, headless by itself: only the defect without an answer is asked again
            server.asked.clear()
            _, printed = c.analyze(llm_triage=True, github_token="token")
            assert server.asked == [undetected[3]] and "LLM triage: 1/1 processed" in printed
            assert "without the dashboard (headless)" in printed
        finally:
            analyzer_module.LlmManager, analyzer_module.TriageDashboard = original
            server.close()


if __name__ == "__main__":
    test_coverage_details_say_what_each_defect_is_applied_to()
    test_universe_details_are_written_after_merge_and_collapse()
    test_the_analysis_keeps_every_key_of_the_universe_details()
    test_fingerprints_use_the_fields_of_the_universe()
    test_open_in_one_of_n_parallel_needs_an_open_of_one_device()
    test_engineer_labels_follow_their_defect_not_its_id()
    test_llm_triage_runs_without_the_dashboard()
    print("test_integration: OK")
