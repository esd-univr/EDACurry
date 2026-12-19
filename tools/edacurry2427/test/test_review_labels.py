"""Detection status, cause of unknown, triage labels and the review of what an LLM proposes (analyzer.py, review.py).

The status of a defect and the cause of an unknown come from the saved results only. A potentially or structurally
undetectable label takes a defect out of the detectable defect coverage, so it is applied only when an engineer wrote
it, or when a person confirmed the proposal of the LLM in output/llm_review.csv, and only with a reason of the closed
lists of Rules 3.4d and 3.4e. No LLM runs here: its answers are canned text.

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_review_labels.py
or directly with python."""
import json
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent))
sys.path.append(str(Path(__file__).resolve().parent.parent))
from synthetic_campaign import Campaign, GOLDEN, log, universe
from src import ShortModel
from src import analyzer as analyzer_module
from src import review

SU = "structurally_undetectable"
PU = "potentially_undetectable"
# Reason of Rule 3.4e in the words of the tool's earlier prompt, as an engineer or an old LLM answer would write it
LEGACY_SAME_VOLTAGE = ("Rule 3.4e: a short between nodes that the circuit keeps at the same voltage. Nodes a and b are tied "
                       "by a 1 mOhm resistor of the test bench.")


def detectable_weight(campaign) -> float:
    """Weight left in the denominator of the detectable defect coverage (Rule 3.4c), all defect types together."""
    builder, _ = campaign.summary()
    return builder._compute_metrics(campaign.universe)["detectable_weight"]


def llm_answer(category: str, **fields) -> str:
    answer = {"category": category, "reason_code": None, "category_explanation": "",
              "technical_reason": "The measured outputs do not move.", "suggested_remediation": "None"}
    answer.update(fields)
    return json.dumps(answer)


def llm_file(campaign, defect_id: str, category: str, **fields):
    """A triage file as the triage worker writes it today."""
    campaign.label(defect_id, source="llm", model="canned", **json.loads(llm_answer(category, **fields)))


# ----------------------------------------------------------------------------------------------------------------------
# A1: detection status and cause of unknown
# ----------------------------------------------------------------------------------------------------------------------

def test_status_and_unknown_cause():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.result("D0", v_out=1.2, i_q=1e-3)                         # outside golden +/- 5 %
        c.result("D1", v_out=1.04, i_q=1e-3)                        # inside both limits
        c.result("D2", v_out=1.0, i_q=5e-3)                         # above the one-sided absolute limit
        c.result("D3", v_out=1.0, i_q=-9.0)                         # no lower limit on i_q: not a detection
        c.result("D4", timeout=True, text="stdout Circuit: * x\n[SIMULATOR ERROR] 60 seconds timeout exceeded.")
        c.result("D5", text="stdout Circuit: * x\nstderr doAnalyses: TRAN:  Timestep too small; time = 7.7e-06, "
                            "timestep = 1.25e-18: trouble with node \"n1\"\nstderr run simulation(s) aborted")
        c.result("D6", text=log(v_out=1.0) + "\nstderr .measure tran i_q trig v(a) val=5 rise=1 targ v(b) val=1 fall=1 failed!")
        c.result("D7", text="[SIMULATION ERROR] Unable to execute simulation @D7: [Errno 2] No such file")
        c.result("D8", text="injection failed", extra={"simulation_attempted": False, "error": "component C1 not found"})
        # A warning from which the solver recovered, and a missing measurement: the simulation completed
        c.result("DP9", text="stderr Warning: singular matrix:  check node x\n" + log(v_out=1.0))
        c.result("DP10", text=log(v_out=1.3))                       # one value outside its limits is enough
        c.result("D99", v_out=1.0, i_q=1e-3)                        # not in the universe
        (c.results / "campaign_meta.json").write_text(json.dumps({"timeout_s": 60, "ngspice_version": "42"}))
        analyzer, printed = c.analyze()

        assert [c.status(k) for k in ("D0", "D1", "D2", "D3")] == ["detected", "undetected", "detected", "undetected"]
        causes = {k: (c.status(k), c.record(k)["unknown_cause"]) for k in ("D4", "D5", "D6", "D7", "DP9")}
        assert causes == {"D4": ("unknown", "computer"), "D5": ("unknown", "simulator"), "D6": ("unknown", "test"),
                          "D7": ("unknown", "computer"), "DP9": ("unknown", "test")}, causes
        assert "60 s" in c.record("D4")["unknown_detail"]
        assert "Timestep too small" in c.record("D5")["unknown_detail"]
        assert "i_q" in c.record("D6")["unknown_detail"] and "failed" in c.record("D6")["unknown_detail"]
        # Every unknown has a cause without any triage; a detected or undetected defect has none
        assert c.record("D0")["unknown_cause"] is None and c.record("D1")["unknown_cause"] is None
        # Not attempted: default status, with the reason; no result at all: default status
        assert c.status("D8") == "unsimulated" and "C1 not found" in c.record("D8")["unsimulated_detail"]
        assert c.status("D11") == "unsimulated" and c.record("D11")["unsimulated_detail"] is None
        assert c.status("DP10") == "detected"
        # The result of another universe is ignored with a warning; the campaign's own file is not a result
        assert analyzer.get_analysis_info()["ignored_results"] == 1 and "D99.json" in printed
        assert analyzer.get_analysis_info()["campaign_meta"]["timeout_s"] == 60
        # No status depends on a field that the existing scripts read: the old keys are all there
        assert list(c.record("D0"))[:15] == ["id", "component_category", "type", "instance_name", "node_terminals", "model_name",
                                             "multiplier", "weight", "0_weight_justification", "collapsed", "merged",
                                             "detection_status", "undetectability_reason", "technical_reason",
                                             "suggested_remediation"]


def test_golden_without_metrics_is_an_error():
    for golden_text in (log(other=1.0), "null", None):
        with tempfile.TemporaryDirectory() as d:
            c = Campaign(d)
            c.all_undetected()
            golden = c.results / "golden_report.json"
            if golden_text is None:
                golden.unlink()
            elif golden_text == "null":
                golden.write_text("null")
            else:
                golden.write_text(json.dumps({"target": "golden simulation", "simulation_result": golden_text}))
            try:
                c.analyze()
            except Exception as e:
                assert "golden report" in str(e), e
            else:
                raise AssertionError("the analysis went on without a defect-free reference")
            # Nothing was classified on the way
            assert all(c.status(d.get_info()["defect_record"]["id"]) == "unsimulated" for d in c.universe)
    # One variable missing from the golden report is not fatal: it is left out and reported
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d, golden={"v_out": 1.0})
        c.result("D0", v_out=1.2)
        c.result("D1", v_out=1.0)
        analyzer, _ = c.analyze()
        assert analyzer.get_analysis_info()["ignored_vars"] == ["i_q"]
        assert c.status("D0") == "detected" and c.status("D1") == "undetected"


# ----------------------------------------------------------------------------------------------------------------------
# A2: labels of an engineer
# ----------------------------------------------------------------------------------------------------------------------

def test_engineer_labels_are_applied():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        total = detectable_weight(c)
        # The four keys of the labels in use, in the legacy form; the same with the 'source' those labels carry;
        # the form with the reason code; a reason that needs its explanation
        c.label("D0", category=SU, technical_reason=LEGACY_SAME_VOLTAGE, suggested_remediation="None")
        c.label("D11", category=SU, technical_reason=LEGACY_SAME_VOLTAGE, suggested_remediation="None",
                source="engineer (rule-based label, not LLM)")
        c.label("D4", category=PU, reason_code="OPEN_ONE_OF_N_PARALLEL", technical_reason="One of ten fingers.",
                suggested_remediation="None")
        c.label("D7", category=PU, reason_code="test access", category_explanation="C1 is behind the output buffer.",
                technical_reason="No pin reaches node x.", suggested_remediation="Add a test mux.")
        analyzer, _ = c.analyze()

        for defect_id, category, code in (("D0", SU, "SHORT_SAME_VOLTAGE_NODES"), ("D11", SU, "SHORT_SAME_VOLTAGE_NODES"),
                                          ("D4", PU, "OPEN_ONE_OF_N_PARALLEL"), ("D7", PU, "TEST_ACCESS")):
            record = c.record(defect_id)
            assert (record["undetectability_reason"], record["reason_code"]) == (category, code), record
            assert (record["label_source"], record["label_status"]) == ("engineer", "applied")
            assert record["llm_generated_text"] is False and record["llm_review_status"] is None
            assert record["detection_status"] == "undetected"
        assert c.record("D0")["technical_reason"] == LEGACY_SAME_VOLTAGE
        # In the legacy form the text after the reason is the explanation
        assert c.record("D0")["category_explanation"].startswith("Nodes a and b are tied")
        assert c.record("D7")["category_explanation"] == "C1 is behind the output buffer."
        # The 'category' field of every labelled record is the label's, as before
        assert c.record("D0")["suggested_remediation"] == "None"
        # The four defects left the detectable defect coverage, and no review file is needed for them
        assert detectable_weight(c) == total - (2.0 + 2.0 + 1.0 + 4.0)
        assert not c.review_file.exists()
        assert analyzer.get_analysis_info()["label_counts"]["applied"] == 4


def test_engineer_label_on_a_defect_that_was_not_simulated():
    # Permission 3.3n: such a defect counts as undetected without a simulation
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected(but=("D0",))
        c.label("D0", category=SU, reason_code="SHORT_SAME_VOLTAGE_NODES", technical_reason="Tied nodes.",
                suggested_remediation="None")
        c.analyze()
        assert c.status("D0") == "unsimulated" and c.record("D0")["undetectability_reason"] == SU
        builder, _ = c.summary()
        metrics = builder._compute_metrics(c.universe)
        assert metrics["count_unsimulated"] == 0 and metrics["unsimulated_pct"] == 0.0


def test_labels_without_a_valid_reason_are_not_applied():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        total = detectable_weight(c)
        c.label("D0", category=SU, technical_reason="Rule 3.4e: because the output does not move.", suggested_remediation="None")
        c.label("D2", category=SU, technical_reason="Shorted nodes are the same net.", suggested_remediation="None")
        c.label("D3", category=SU, reason_code=None, technical_reason=None, suggested_remediation=None)
        c.label("D7", category=PU, reason_code="OTHER", technical_reason="Too small to see.", suggested_remediation="None")
        c.label("D8", category=PU, reason_code="OPEN_UNUSED_OUTPUT", technical_reason="x", suggested_remediation="None")
        # The reason in words instead of the code does not get around the list
        c.label("D11", category=PU, reason_code="A short across one of several devices in series",
                technical_reason="x", suggested_remediation="None")
        # The rule of the other category
        c.label("D12", category=SU, technical_reason="Rule 3.4d: one of N elements in parallel", suggested_remediation="None")
        c.label("D1", category="undetectable", technical_reason="x", suggested_remediation="None")
        _, printed = c.analyze()

        for defect_id in ("D0", "D2", "D3", "D7", "D8", "D11", "D12", "D1"):
            record = c.record(defect_id)
            assert record["undetectability_reason"] is None and record["reason_code"] is None, record
            assert record["label_status"] == "not_applied" and record["label_note"], record
            assert f"label of {defect_id} not applied" in printed
        assert "needs a stated explanation" in c.record("D7")["label_note"]
        assert detectable_weight(c) == total
        # With the explanation the same label is applied
        c.label("D7", category=PU, reason_code="OTHER", category_explanation="Sub-femtofarad parasitic of the guard ring.",
                technical_reason="Too small to see.", suggested_remediation="None")
        c.analyze()
        assert c.record("D7")["undetectability_reason"] == PU and c.record("D7")["label_status"] == "applied"


def test_labels_that_contradict_the_tool_are_rejected():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected(but=("D0", "D1"))
        c.result("D0", v_out=1.5, i_q=1e-3)                                                 # detected
        c.result("D1", timeout=True, text="[SIMULATOR ERROR] 60 seconds timeout exceeded.")  # unknown
        engineer = dict(technical_reason="x", suggested_remediation="None")
        c.label("D0", category=SU, reason_code="SHORT_SAME_VOLTAGE_NODES", **engineer)      # undetectable, but detected
        c.label("D1", category=PU, reason_code="OPEN_ONE_OF_N_PARALLEL", **engineer)        # undetectable, but unknown
        c.label("D2", category="simulator_issue", **engineer)                               # failed run, but it completed
        c.label("D3", category=PU, reason_code="OPEN_ONE_OF_N_PARALLEL", **engineer)        # open reason on a short
        c.label("D4", category=PU, reason_code="SHORT_ONE_OF_N_SERIES", **engineer)         # short reason on an open
        c.label("D8", category=SU, reason_code="SHORT_RESISTOR_INPUT_TO_RAIL", **engineer)  # short reason on an open
        c.label("D7", category=SU, reason_code="OPEN_UNUSED_OUTPUT", **engineer)            # open reason on a short
        _, printed = c.analyze()

        for defect_id in ("D0", "D1", "D2", "D3", "D4", "D8", "D7"):
            record = c.record(defect_id)
            assert record["label_status"] == "rejected_by_tool" and record["label_note"], record
            assert record["undetectability_reason"] is None and record["technical_reason"] is None, record
            assert f"label of {defect_id} discarded by the tool" in printed
        # The statuses and the cause of the unknown are untouched
        assert (c.status("D0"), c.status("D1"), c.record("D1")["unknown_cause"]) == ("detected", "unknown", "computer")
        assert c.status("D2") == "undetected"

    # OPEN_ONE_OF_N_PARALLEL needs an open of one device: an open of the whole instance contradicts it. A universe
    # that does not say the scope of its opens is given the benefit of the doubt.
    open_info = universe()[4].get_info()
    label = {"category": PU, "reason_code": "OPEN_ONE_OF_N_PARALLEL", "technical_reason": "x"}
    assert review.evaluate_label(label, open_info, "undetected").action == "apply"
    assert review.evaluate_label(label, {**open_info, "open_scope": "one_of_m"}, "undetected").action == "apply"
    assert review.evaluate_label(label, {**open_info, "open_scope": "instance"}, "undetected").action == "reject"


# ----------------------------------------------------------------------------------------------------------------------
# A2: answers of the LLM and their review
# ----------------------------------------------------------------------------------------------------------------------

def test_llm_proposal_waits_for_the_review():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        total = detectable_weight(c)
        llm_file(c, "D0", SU, reason_code="SHORT_SAME_VOLTAGE_NODES", category_explanation="a and b are one net in the bench.")
        llm_file(c, "D2", PU, reason_code="SHORT_ONE_OF_N_SERIES")
        llm_file(c, "D7", "within_tolerance", technical_reason="The capacitor only filters.")
        # An answer written by the tool before it recorded the source: recognised by its keys, and still a proposal
        c.label("D11", diagnosis_type="undetected_analysis", circuit_state_analysis="off", category=SU,
                technical_reason=LEGACY_SAME_VOLTAGE, suggested_remediation="None")
        analyzer, printed = c.analyze()

        for defect_id in ("D0", "D2", "D11"):
            record = c.record(defect_id)
            assert record["undetectability_reason"] is None and record["reason_code"] is None, record
            assert record["technical_reason"] is None
            assert record["pending_llm_proposal"]["category"] in (SU, PU)
            assert (record["label_source"], record["label_status"]) == ("llm", "pending_review")
            assert record["llm_generated_text"] is True and record["llm_review_status"] == "unreviewed"
            assert c.detail(defect_id)["structurally_undetectable"] is False
            assert c.detail(defect_id)["potentially_undetectable"] is False
        assert c.record("D11")["pending_llm_proposal"]["reason_code"] == "SHORT_SAME_VOLTAGE_NODES"
        # Anything else the LLM says is explanatory text, marked as such
        record = c.record("D7")
        assert (record["undetectability_reason"], record["technical_reason"]) == ("within_tolerance", "The capacitor only filters.")
        assert (record["llm_generated_text"], record["llm_review_status"], record["label_status"]) == (True, "unreviewed", "explanatory")
        # The detectable defect coverage has not moved
        assert detectable_weight(c) == total
        # One row for each proposal, nothing decided
        rows = c.review_rows()
        assert [r["defect_id"] for r in rows] == ["D0", "D2", "D11"]
        assert all(r["review_status"] == "" and r["proposal_fingerprint"].startswith("fp-") for r in rows)
        assert rows[0]["instance"] == "cell.R1" and rows[0]["defect_type"] == "short" and rows[0]["reason_code"] == "SHORT_SAME_VOLTAGE_NODES"
        assert analyzer.get_analysis_info()["pending_proposals"] == 3 and "await review" in printed

        # The reviewer confirms one and rejects another; the file comes back from a spreadsheet with commas, a byte
        # order mark, other capitals and stray spaces
        rows[0].update(review_status=" Confirmed ", reviewer="N. D.", reviewer_note="checked on the schematic")
        rows[1].update(review_status="REJECTED", reviewer="N. D.", reviewer_note="the two devices are not identical")
        text = review.review_file_text(rows, ",")
        header, body = text.split("\r\n", 1)
        c.review_file.write_bytes(("\ufeff" + header.replace("review_status", " Review_Status ").upper() + "\r\n" + body).encode("utf-8"))
        analyzer, _ = c.analyze()

        record = c.record("D0")
        assert (record["undetectability_reason"], record["reason_code"]) == (SU, "SHORT_SAME_VOLTAGE_NODES")
        assert (record["llm_generated_text"], record["llm_review_status"], record["label_status"]) == (True, "confirmed", "applied")
        assert (record["reviewer"], record["reviewer_note"]) == ("N. D.", "checked on the schematic")
        assert record["pending_llm_proposal"] is None and record["category_explanation"] == "a and b are one net in the bench."
        assert c.detail("D0")["structurally_undetectable"] is True and c.detail("D0")["reason_code"] == "SHORT_SAME_VOLTAGE_NODES"
        record = c.record("D2")
        assert record["undetectability_reason"] is None and record["pending_llm_proposal"] is None
        assert (record["llm_review_status"], record["label_status"]) == ("rejected", "rejected")
        assert record["reviewer_note"] == "the two devices are not identical"
        assert c.detail("D2")["potentially_undetectable"] is False
        assert c.record("D11")["llm_review_status"] == "unreviewed"
        # Only the confirmed defect left the detectable defect coverage
        assert detectable_weight(c) == total - 2.0
        # The decisions are still in the rewritten file, which keeps the delimiter of the reviewer, and the file
        # that the reviewer saved is kept
        raw = c.review_file.read_bytes().decode("utf-8-sig")
        assert raw.splitlines()[0].count(",") > 5 and ";" not in raw.splitlines()[0]
        assert {r["defect_id"]: r["review_status"] for r in c.review_rows()} == {"D0": "confirmed", "D2": "rejected", "D11": ""}
        assert (c.output / "llm_review.previous.csv").exists()
        assert analyzer.get_analysis_info()["pending_proposals"] == 1

        # Running the analysis again changes nothing, and does not replace the saved copy with the new file
        saved = (c.output / "llm_review.previous.csv").read_bytes()
        current = c.review_file.read_bytes()
        c.analyze()
        assert c.record("D0")["llm_review_status"] == "confirmed" and c.record("D2")["llm_review_status"] == "rejected"
        assert c.review_file.read_bytes() == current and (c.output / "llm_review.previous.csv").read_bytes() == saved


def test_stale_confirmation_is_not_applied():
    # A new answer of the LLM for the same defect
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        llm_file(c, "D0", SU, reason_code="SHORT_SAME_VOLTAGE_NODES", category_explanation="a and b are one net.")
        c.analyze()
        c.decide("D0", "confirmed")
        c.analyze()
        assert c.record("D0")["llm_review_status"] == "confirmed"
        llm_file(c, "D0", SU, reason_code="YIELD_REDUNDANCY", category_explanation="R1 is a spare.")
        _, printed = c.analyze()
        record = c.record("D0")
        assert record["undetectability_reason"] is None and record["llm_review_status"] == "unreviewed", record
        assert record["pending_llm_proposal"]["reason_code"] == "YIELD_REDUNDANCY"
        assert "not applied: no current proposal" in printed
        row = c.review_rows()[0]
        assert row["review_status"] == "" and "review again" in row["tool_note"]
        # The old decision is not lost: it is in the copy of the file that the reviewer had saved
        previous, _ = review.read_review_file(c.output / "llm_review.previous.csv")
        assert previous[0]["review_status"] == "confirmed"

    # The same id on another defect: the universe changed between the review and this run
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        c.label("D0", source="llm", category=SU, reason_code="SHORT_SAME_VOLTAGE_NODES", technical_reason="a and b are one net.")
        c.analyze()
        c.decide("D0", "confirmed")
        moved = universe()
        moved[0] = ShortModel("D0", "resistor", "cell.R9", "short_model", "1", 2.0, None, 1, None, "p", "q")
        c2 = Campaign(d, defects=moved)
        _, printed = c2.analyze()
        record = c2.record("D0")
        assert record["undetectability_reason"] is None and record["llm_review_status"] == "unreviewed", record
        assert "not applied: no current proposal" in printed

    # An engineer can bind a label to its element with 'instance_name': the label then does not follow the id
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        bound = dict(category=SU, reason_code="SHORT_SAME_VOLTAGE_NODES", technical_reason="x", suggested_remediation="x")
        c.label("D0", instance_name="cell.R1", **bound)
        c.label("D11", instance_name="XTOP.X5.R2", **bound)             # the hierarchical name of cell.R2
        c.label("D2", instance_name="cell.M7", **bound)                 # D2 is on cell.M1
        c.analyze(instance_paths={"cell": "XTOP.X5"})
        assert c.record("D0")["label_status"] == "applied" and c.record("D11")["label_status"] == "applied"
        assert c.record("D2")["label_status"] == "stale" and c.record("D2")["undetectability_reason"] is None
        # The review file names the elements by their hierarchical name
        c.label("D3", source="llm", category=PU, reason_code="YIELD_REDUNDANCY", technical_reason="x")
        c.analyze(instance_paths={"cell": "XTOP.X5"})
        assert c.review_rows()[0]["instance"] == "XTOP.X5.M1"

    # An answer of the LLM that says which defect and which status it was written for is not reused for another
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        info = c.universe[0].get_info()
        c.label("D0", source="llm", detection_status="undetected", defect_fingerprint="fp-0000000000000000", category=SU,
                reason_code="SHORT_SAME_VOLTAGE_NODES", technical_reason="x")
        c.label("D2", source="llm", detection_status="unknown", defect_fingerprint=review.defect_fingerprint(c.universe[2].get_info()),
                category="simulator_issue", technical_reason="x")
        c.analyze()
        for defect_id in ("D0", "D2"):
            record = c.record(defect_id)
            assert record["label_status"] == "stale" and record["pending_llm_proposal"] is None, record
            assert record["undetectability_reason"] is None and record["llm_generated_text"] is False
        assert not c.review_file.exists()
        assert review.defect_fingerprint(info) == review.defect_fingerprint(universe()[0].get_info())


def test_required_explanation():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        llm_file(c, "D7", PU, reason_code="TEST_ACCESS")                # the reason needs the impact, the LLM gave none
        c.analyze()
        assert "needs a stated explanation" in c.review_rows()[0]["tool_note"]
        c.decide("D7", "confirmed")
        _, printed = c.analyze()
        record = c.record("D7")
        assert record["undetectability_reason"] is None and record["llm_review_status"] == "unreviewed", record
        assert "needs a stated explanation" in printed and "D7 is confirmed" in printed
        assert c.review_rows()[0]["review_status"] == "confirmed"        # the decision is kept for the next run
        # The reviewer states it in the note: now the confirmation is complete
        c.decide("D7", "confirmed", note="node x has no path to a pin in test mode")
        c.analyze()
        record = c.record("D7")
        assert (record["undetectability_reason"], record["reason_code"], record["llm_review_status"]) == (PU, "TEST_ACCESS", "confirmed")
        assert record["category_explanation"] == "node x has no path to a pin in test mode"

        # A word that is not a decision decides nothing
        llm_file(c, "D0", SU, reason_code="SHORT_SAME_VOLTAGE_NODES")
        c.analyze()
        c.decide("D0", "ok")
        _, printed = c.analyze()
        assert c.record("D0")["undetectability_reason"] is None and "is not recognised" in printed


def test_accept_unreviewed_llm_classification():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        total = detectable_weight(c)
        llm_file(c, "D0", SU, reason_code="SHORT_SAME_VOLTAGE_NODES")
        llm_file(c, "D2", PU, reason_code="SHORT_ONE_OF_N_SERIES")
        llm_file(c, "D7", PU, reason_code="OTHER")                      # without its explanation: not even now
        llm_file(c, "D3", PU, reason_code="OPEN_ONE_OF_N_PARALLEL")     # contradicts the defect: not even now
        c.analyze()
        c.decide("D2", "rejected", note="not identical devices")       # a person said no: the switch does not override
        analyzer, printed = c.analyze(accept_unreviewed_llm_classification=True)

        record = c.record("D0")
        assert (record["undetectability_reason"], record["llm_review_status"]) == (SU, "accepted_without_review"), record
        assert record["llm_generated_text"] is True and record["reviewer"] is None
        assert c.record("D2")["undetectability_reason"] is None and c.record("D2")["llm_review_status"] == "rejected"
        assert c.record("D7")["undetectability_reason"] is None and c.record("D7")["llm_review_status"] == "unreviewed"
        assert c.record("D3")["undetectability_reason"] is None and c.record("D3")["llm_review_status"] == "rejected_by_tool"
        assert detectable_weight(c) == total - 2.0
        assert analyzer.get_analysis_info()["accepted_without_review"] == 1 and "applied without review" in printed
        # The Summary says it in so many words, with the count
        _, text = c.summary(analyzer)
        flat = " ".join(text.split())
        assert "accept_unreviewed_llm_classification is ON. 1 defect(s)" in flat and "NO person has reviewed" in flat
        # Without the switch the same files give a proposal again
        c.analyze()
        assert c.record("D0")["undetectability_reason"] is None and c.record("D0")["llm_review_status"] == "unreviewed"


def test_llm_text_never_changes_status_or_cause():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected(but=("D0", "D1"))
        c.result("D0", v_out=1.5, i_q=1e-3)
        c.result("D1", text="stderr doAnalyses: TRAN:  Timestep too small; time = 1e-6\nstderr run simulation(s) aborted")
        llm_file(c, "D0", SU, reason_code="SHORT_SAME_VOLTAGE_NODES")           # says undetectable; the test detects it
        llm_file(c, "D1", "test_issue", technical_reason="The .MEAS window is wrong.")   # another cause than the tool's
        llm_file(c, "D2", "computer_issue", technical_reason="The run timed out.")       # a failure that did not happen
        c.analyze()
        assert c.status("D0") == "detected" and c.record("D0")["llm_review_status"] == "rejected_by_tool"
        record = c.record("D1")
        assert (record["detection_status"], record["unknown_cause"]) == ("unknown", "simulator")
        assert record["undetectability_reason"] == "simulator_issue" and record["technical_reason"] == "The .MEAS window is wrong."
        assert "determined by the tool" in record["label_note"] and record["llm_review_status"] == "unreviewed"
        record = c.record("D2")
        assert record["detection_status"] == "undetected" and record["llm_review_status"] == "rejected_by_tool"
        assert record["technical_reason"] is None and record["llm_generated_text"] is False
        assert not c.review_file.exists()


def test_llm_triage_with_canned_answers():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected(but=("D0", "D1", "D2", "D3"))
        c.result("D0", v_out=1.5, i_q=1e-3)                                                 # detected: nothing to ask
        c.result("D1", timeout=True, text="[SIMULATOR ERROR] 60 seconds timeout exceeded.")  # time-out: nothing to analyse
        c.result("D2", text="stderr doAnalyses: TRAN:  Timestep too small; time = 1e-6\nstderr run simulation(s) aborted")
        c.result("D3", v_out=1.0, i_q=1.5e-3)
        engineer_label = dict(category=SU, technical_reason=LEGACY_SAME_VOLTAGE, suggested_remediation="None")
        c.label("D11", **engineer_label)                                                    # an engineer already wrote it
        llm_file(c, "D12", "within_tolerance")                                              # already answered
        (c.triage / "triage@D4.json").write_text("{ not json")                              # unreadable: never replaced
        c.label("D5", source="llm", detection_status="unknown", category="test_issue", technical_reason="old")   # other status

        answers = {
            "D2": llm_answer("test_issue", technical_reason="Timestep collapse at 1 us."),  # the tool says simulator
            "D3": 'Here is my analysis:\n```json\n{"Defect_ID": "D3", "Category": "Structurally Undetectable", '
                  '"reason_code": "short same voltage nodes", "category_explanation": "g and s are both at ground.", '
                  '"technical_reason": "No current\\ncan flow.", "suggested_remediation": "None"}\n```\nHope this helps.',
            "D5": llm_answer("within_tolerance", technical_reason="Fresh answer."),
            "D6": "I am sorry, I cannot produce JSON today.",
            "D7": llm_answer("nonsense"),
        }
        prompts = {}

        def canned(prompt: str):
            defect_id = prompt.split('"defect_id": "')[1].split('"')[0]
            prompts[defect_id] = prompt
            return answers.get(defect_id, llm_answer("within_tolerance")), "canned-model"

        analyzer, printed = c.analyze(llm_triage=True, llm_backend=canned)

        # Asked: undetected and unknown defects without a usable triage file, and no others
        assert set(prompts) == {"D2", "D3", "D5", "D6", "D7", "D8", "DP9", "DP10"}, sorted(prompts)
        # The prompt carries what the tool decided: status, cause, limits and measured values, and the reason codes
        assert "STATUS: undetected" in prompts["D3"] and "FIXED_CAUSE: none" in prompts["D3"]
        assert "i_q: defect-free = 1.000000e-03, pass limits = [-inf, 2.000000e-03], defective run = 1.500000e-03" in prompts["D3"]
        assert "v_out: defect-free = 1.000000e+00, pass limits = [9.500000e-01, 1.050000e+00]" in prompts["D3"]
        assert "STATUS: unknown" in prompts["D2"] and "FIXED_CAUSE: simulator" in prompts["D2"] and "Timestep too small" in prompts["D2"]
        for code in list(review.REASON_CODES[PU]) + list(review.REASON_CODES[SU]):
            assert code in prompts["D3"], code

        # A tolerant reading of the answer, saved with its provenance
        saved = json.loads((c.triage / "triage@D3.json").read_text())
        assert (saved["source"], saved["model"], saved["detection_status"]) == ("llm", "canned-model", "undetected")
        assert (saved["category"], saved["reason_code"]) == (SU, "SHORT_SAME_VOLTAGE_NODES")
        assert saved["technical_reason"] == "No current can flow." and saved["defect_fingerprint"].startswith("fp-")
        # ... and it is a proposal, not a label
        record = c.record("D3")
        assert record["undetectability_reason"] is None and record["pending_llm_proposal"]["model"] == "canned-model"
        assert [r["defect_id"] for r in c.review_rows()] == ["D3"]
        # The cause of the unknown is the tool's, in the file and in the record
        saved = json.loads((c.triage / "triage@D2.json").read_text())
        assert (saved["category"], saved["unknown_cause"]) == ("simulator_issue", "simulator")
        assert c.record("D2")["unknown_cause"] == "simulator" and c.record("D2")["undetectability_reason"] == "simulator_issue"
        assert c.record("D2")["technical_reason"] == "Timestep collapse at 1 us."
        # The time-out got its cause without the LLM
        assert c.record("D1")["unknown_cause"] == "computer" and not (c.triage / "triage@D1.json").exists()
        # Unusable answers leave no file; the analysis goes on
        assert not (c.triage / "triage@D6.json").exists() and not (c.triage / "triage@D7.json").exists()
        assert "answer for @D6 not usable" in printed and "answer for @D7 not usable" in printed
        # The engineer's label is intact and applied; the unreadable file is intact; the stale answer was replaced
        assert json.loads((c.triage / "triage@D11.json").read_text()) == {"defect_id": "D11", **engineer_label}
        assert c.record("D11")["label_source"] == "engineer" and c.record("D11")["undetectability_reason"] == SU
        assert (c.triage / "triage@D4.json").read_text() == "{ not json"
        assert c.record("D5")["technical_reason"] == "Fresh answer." and c.record("D5")["label_status"] == "explanatory"

        # A second run finds the answers in place and asks only for what is still missing
        prompts.clear()
        c.analyze(llm_triage=True, llm_backend=canned)
        assert set(prompts) == {"D6", "D7"}, sorted(prompts)

        # A label kept in a file with another name counts through its defect_id, as it always did: the LLM is not
        # asked about that defect, and next to an answer of the LLM for the same defect the engineer's label wins
        (c.triage / "labels_by_hand_D6.json").write_text(json.dumps({"defect_id": "D6", **engineer_label}))
        (c.triage / "written_by_hand_D5.json").write_text(json.dumps(
            {"defect_id": "D5", "category": PU, "reason_code": "OPEN_ONE_OF_N_PARALLEL", "technical_reason": "x"}))
        prompts.clear()
        _, printed = c.analyze(llm_triage=True, llm_backend=canned)
        assert set(prompts) == {"D7"}, sorted(prompts)
        # D6 is a gate open: the short reason of the label does not fit it, and the tool says so
        assert c.record("D6")["label_source"] == "engineer" and c.record("D6")["label_status"] == "rejected_by_tool"
        assert (c.record("D5")["label_source"], c.record("D5")["undetectability_reason"]) == ("engineer", PU)
        assert "are both about D5" in printed


def test_llm_stays_optional():
    class NoLlm:
        def __init__(self, *args, **kwargs):
            raise AssertionError("the LLM manager was created")

    original = analyzer_module.LlmManager
    analyzer_module.LlmManager = NoLlm
    try:
        with tempfile.TemporaryDirectory() as d:
            c = Campaign(d)
            c.all_undetected()
            # Triage off: nothing is asked, whatever is undetected
            c.analyze(llm_triage=False)
            # Triage on, every undetected defect already has a triage file: nothing to ask, no token needed
            for defect in c.universe:
                c.label(defect.get_info()["defect_record"]["id"], category="within_tolerance", technical_reason="x",
                        suggested_remediation="x")
            c.analyze(llm_triage=True)
            # Triage on, something to ask, no token: the analysis completes without the LLM and says so
            (c.triage / "triage@D0.json").unlink()
            analyzer, printed = c.analyze(llm_triage=True)
            assert "no GitHub token" in printed and analyzer.get_analysis_info()["llm_triage_skipped"]
            assert c.status("D0") == "undetected" and c.record("D0")["label_status"] is None
    finally:
        analyzer_module.LlmManager = original


def test_parse_llm_answer():
    parsed = review.parse_llm_answer('{"category": "POTENTIALLY-UNDETECTABLE", "undetectability_category": "OPEN_IN_PARALLEL", '
                                     '"category_explanation": "null", "technical_reason": " two\\n lines "}')
    assert (parsed["category"], parsed["reason_code"]) == (PU, "OPEN_ONE_OF_N_PARALLEL")
    assert parsed["category_explanation"] == "" and parsed["technical_reason"] == "two lines"
    # A reason code makes sense only for the two undetectable categories
    assert review.parse_llm_answer('{"category": "within_tolerance", "reason_code": "OTHER"}')["reason_code"] is None
    # Text around the object, and an object before it that is not the answer
    parsed = review.parse_llm_answer('Limits {"lower": 1} then {"category": "test_issue", "technical_reason": "x"} done')
    assert parsed["category"] == "test_issue"
    for bad in ("", "no json here", '{"technical_reason": "x"}', '{"category": "maybe"}', '["category"]'):
        try:
            review.parse_llm_answer(bad)
        except ValueError:
            continue
        raise AssertionError(f"accepted: {bad!r}")


# ----------------------------------------------------------------------------------------------------------------------
# A3: Defect Universe Details
# ----------------------------------------------------------------------------------------------------------------------

def test_universe_details_get_the_flags_and_nothing_else_changes():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        before = c.details_file.read_text()
        c.label("D0", category=SU, reason_code="SHORT_SAME_VOLTAGE_NODES", technical_reason="x", suggested_remediation="None")
        c.label("D7", category=PU, reason_code="OTHER", category_explanation="Guard ring parasitic.", technical_reason="x",
                suggested_remediation="None")
        llm_file(c, "D2", PU, reason_code="SHORT_ONE_OF_N_SERIES")              # a proposal sets no flag
        analyzer, _ = c.analyze()
        assert analyzer.get_analysis_info()["universe_details_annotated"] is True

        after = json.loads(c.details_file.read_text())
        added = ("potentially_undetectable", "structurally_undetectable", "reason_code", "category_explanation")
        flags = {r["defect_id"]: tuple(r[k] for k in added) for r in after["cell"] if "defect_id" in r}
        assert flags["D0"] == (False, True, "SHORT_SAME_VOLTAGE_NODES", None)
        assert flags["D7"] == (True, False, "OTHER", "Guard ring parasitic.")
        assert flags["D2"] == (False, False, None, None)
        # Every defect has the flags, also the zero-weight ones; an element without defects is not a defect
        assert len(flags) == 16 and flags["D13"] == (False, False, None, None)
        assert all(k not in r for r in after["cell"] if r.get("No_2427_defect") for k in added)
        # Without the added keys the file is the one that was written, byte for byte
        for record in after["cell"]:
            for key in added:
                record.pop(key, None)
        assert json.dumps(after, indent=4) == before
        # A second analysis without the label takes the flag back
        (c.triage / "triage@D0.json").unlink()
        c.analyze()
        assert c.detail("D0")["structurally_undetectable"] is False and c.detail("D7")["potentially_undetectable"] is True


if __name__ == "__main__":
    test_status_and_unknown_cause()
    test_golden_without_metrics_is_an_error()
    test_engineer_labels_are_applied()
    test_engineer_label_on_a_defect_that_was_not_simulated()
    test_labels_without_a_valid_reason_are_not_applied()
    test_labels_that_contradict_the_tool_are_rejected()
    test_llm_proposal_waits_for_the_review()
    test_stale_confirmation_is_not_applied()
    test_required_explanation()
    test_accept_unreviewed_llm_classification()
    test_llm_text_never_changes_status_or_cause()
    test_llm_triage_with_canned_answers()
    test_llm_stays_optional()
    test_parse_llm_answer()
    test_universe_details_get_the_flags_and_nothing_else_changes()
    print("test_review_labels: OK")
