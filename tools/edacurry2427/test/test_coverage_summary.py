"""Defect Coverage Summary (coverage_report_builder.py): the items that Clause 3.7 and the rules it refers to ask for,
on the synthetic campaign of synthetic_campaign.py, and the list of recommendations and permissions not exercised,
which must follow the manifest, the universe and the results instead of being a fixed list (Rule 3.7c).
The statements about the defect universe (weight expressions, parametric defects, elements that the universe does not
cover, opens of instances with M > 1, collapsed and merged defects) are checked on a universe that the tool's own
DefectEngine builds, so that every line of the Summary is compared with what the universe really did.

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_coverage_summary.py
or directly with python."""
import re
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent))
sys.path.append(str(Path(__file__).resolve().parent.parent))
from synthetic_campaign import Campaign, EngineCampaign, GOLDEN, manifest, universe
from src import OpenModel, ShortModel

SU = "structurally_undetectable"
PU = "potentially_undetectable"
ANNEX_K_CLAUSES = (["3.1" + c for c in "n o p q r s t u v w x y z aa".split()] + ["3.2" + c for c in "mnopqrstuvwxy"] +
                   ["3.3" + c for c in "ijklmn"] + ["3.5" + c for c in "cdefg"] + ["3.6a", "3.7d"])


def flat(text: str) -> str:
    """The Summary on one line: its paragraphs are wrapped at 65 columns."""
    return " ".join(text.split())


def table_row(text: str, label: str) -> list:
    """The four percentages (or numbers) of one row of the coverage table."""
    line = next(l for l in text.splitlines() if l.startswith(f"| {label}"))
    return [float(cell.strip().rstrip("%")) for cell in line.strip("|").split("|")[1:]]


def not_exercised(text: str) -> set:
    block = flat(text).split("not exercised for this Summary:")[1].split("- Recommendations and permissions exercised")[0]
    return set(re.findall(r"(\d\.\d[a-z]+)\)", block))


def exercised_in_part(text: str) -> set:
    block = flat(text).split("exercised in part (see the notes):")[1].split("- Notes on the clauses above")[0]
    return set(re.findall(r"(\d\.\d[a-z]+)\)", block))


def campaign_with_everything(folder) -> tuple:
    """Detected, undetected, unknown of the three causes, unsimulated, labels of an engineer, a confirmed and a
    pending proposal of the LLM."""
    c = Campaign(folder)
    c.all_undetected(but=("D1", "D4", "D5", "D6", "D12"))
    c.result("D1", v_out=1.5, i_q=1e-3)
    c.result("D4", timeout=True, text="[SIMULATOR ERROR] 60 seconds timeout exceeded.")
    c.result("D5", text="stderr doAnalyses: TRAN:  Timestep too small; time = 1e-6\nstderr run simulation(s) aborted")
    c.result("D6", text="stdout Measurements for Transient Analysis\nstderr .measure tran v_out avg v(o) failed!")
    # D12 has no result: unsimulated
    c.result("DP9", v_out=0.5, i_q=1e-3)
    c.label("D0", category=SU, technical_reason="Rule 3.4e: a short between nodes that the circuit keeps at the same voltage. "
            "The bench ties a to b.", suggested_remediation="None")
    c.label("D11", category=SU, reason_code="SHORT_SAME_VOLTAGE_NODES", technical_reason="x", suggested_remediation="None")
    c.label("D2", source="llm", category=PU, reason_code="SHORT_ONE_OF_N_SERIES", technical_reason="Stacked devices.")
    c.label("D3", source="llm", category=PU, reason_code="YIELD_REDUNDANCY", technical_reason="Spare finger.")
    c.analyze()
    c.decide("D2", "confirmed")
    (c.results / "campaign_meta.json").write_text('{"timeout_s": 60, "ngspice_version": "42"}')
    analyzer, _ = c.analyze()
    return c, analyzer


def test_summary_items():
    with tempfile.TemporaryDirectory() as d:
        c, analyzer = campaign_with_everything(d)
        data = manifest(
            test_description="Supply ramp, then the output voltage and the quiescent current are measured.",
            simulator_accuracy="ngspice defaults plus itl4=20; same options as the design verification bench",
            unused_circuitry=[{"name": "XTRIM", "rationale": "trim bits are not bonded in this product"}],
            known_limitations=["Opens are injected on the whole instance when M > 1.", {"description": "Single corner."}])
        _, text = c.summary(analyzer, data)
        one_line = flat(text)

        # The seven sections and the table are still there
        for number, title in enumerate(("GENERAL INFORMATION", "CIRCUITRY PARTITION AND EXCLUSIONS", "WEIGHTING AND SAMPLING METHODOLOGY",
                                        "DEFECT MODELS AND PARAMETERS", "COVERAGE RESULTS", "RECOMMENDATIONS AND PERMISSIONS OF THE STANDARD",
                                        "DETAILED LOG ATTACHMENTS"), start=1):
            assert f"\n{number}. {title}\n" in text, title
        for label in ("Defect Coverage", "Detectable Coverage", "Unknown Status", "Undetected Status", "Active (Det/Tot)",
                      "Total Weight", "Detectable Weight"):
            assert f"| {label}" in text, label
        assert max(len(line) for line in text.splitlines()) <= 65

        # Rule 3.7a: netlist and test by file name, schematic-level; Rules 3.1c-d do not apply
        assert "tb_cell.hsp (DUT subcircuit: cell)" in one_line and "Test Entry Point : top.hsp" in one_line
        assert "Schematic (design-intent) netlist" in one_line and "Rules 3.1c and 3.1d do not apply" in one_line
        # Recommendations 3.7d and 3.3l, and what the campaign recorded
        assert "Supply ramp, then the output voltage" in one_line and "same options as the design verification bench" in one_line
        assert "Limit i_q : [-inf, 0.002] (absolute)" in one_line and "ngspice 42" in one_line
        # These results do not say with which time-out they were simulated: only what the campaign recorded is stated
        assert "Simulation Time-out : 60 s, as recorded for the last run of the campaign" in one_line
        assert "s for each defect" not in one_line
        # Rule 3.7b: unused circuitry and elements without defects, each with its rationale
        assert "XTRIM" in one_line and "trim bits are not bonded" in one_line
        assert "1 element(s) [voltage_source]: Independent source" in one_line
        # Rule 3.5b: the expressions, not only the name of the method
        assert "Based on circuit element type" in one_line and "open = (R / 800 Ohm) / 2" in one_line and "0.35 x W / L" in one_line
        # ... of the element types that the DUT has (resistor, MOSFET, capacitor), not of the others
        assert "* Capacitor: short = C / 100 fF" in one_line and "* Diode:" not in one_line and "* BJT:" not in one_line
        assert "* Multiplier M: every element with defects has M = 1" in one_line
        assert "* Collapsed defects: no defect is collapsed (manifest key perform_optimization.collapse is false)" in one_line
        # Rule 3.1m: each distinct justification once, with how many defects and which elements
        assert "2 defect(s) [mosfet]: DG short has a weight of 0 because terminals D and G are nominally connected to the same node (<node>)" in one_line
        assert "1 defect(s) [resistor]: Defect has been collapsed" in one_line
        # Rules 3.2i-k: the values of the models, read from the defects of the universe
        assert "R = 100 Ohm in series with L = 0 H" in one_line and "R = 1 GOhm in parallel with C = 0 F" in one_line
        assert "through 1 TOhm" in one_line and "drain through 500 GOhm" in one_line and "source through 500 GOhm" in one_line
        assert "DF_PDK = 2" in one_line and "resistor: r: corners at -25%, +25%" in one_line
        assert "assumed defaults of the tool" in one_line
        # Recommendation 3.1n: the elements without parametric defects are counted. The Defect Universe Details of this
        # campaign have defects of R1, M1, C1, R2 and M2 (one zero-weight short): only R1 has parametric defects
        assert "Without Parametric : 4 of the 5 elements with defects have no parametric defect (capacitor: 1, mosfet: 2, resistor: 1)" in one_line

        # Rules 3.3b, 3.3d: the unsimulated defect has its own line and every column adds up to 100 %
        rows = {label: table_row(text, label) for label in ("Defect Coverage", "Unknown Status", "Undetected Status", "Unsimulated")}
        for column in range(4):
            total = sum(rows[label][column] for label in rows)
            assert abs(total - 100.0) < 0.03, (column, total)
        # D12 (open, weight 1): one of the 6 units of weight of the opens, of the 18 of the hard defects
        assert rows["Unsimulated"] == [0.0, 16.67, 5.56, 0.0], rows["Unsimulated"]
        assert "1 defect(s) with weight > 0" in one_line and "lower bound" in one_line
        # Detectable coverage: D0, D11 (engineer) and D2 (confirmed) are out of the denominator, the pending D3 is in
        assert table_row(text, "Total Weight") == [12.0, 6.0, 18.0, 2.0]
        assert table_row(text, "Detectable Weight") == [5.0, 6.0, 11.0, 2.0]

        # Recommendation 3.3m: the unknown defects by cause
        for cause in ("simulator", "computer", "test"):
            assert re.search(rf"\* {cause}: 1 defect\(s\), weight ", one_line), cause
        # Rules 3.4d, 3.4e: reasons with counts, weights and who gave them
        assert ("structurally_undetectable, SHORT_SAME_VOLTAGE_NODES: 2 defect(s), weight 4.00. Reason: short between two nodes "
                "that the circuit always keeps at the same voltage. Label by an engineer: 2; proposed by an LLM and confirmed "
                "by a reviewer: 0; proposed by an LLM and applied without review: 0") in one_line
        assert "potentially_undetectable, SHORT_ONE_OF_N_SERIES: 1 defect(s), weight 3.00. Reason: " in one_line
        assert "Label by an engineer: 0; proposed by an LLM and confirmed by a reviewer: 1; proposed by an LLM and applied without review: 0" in one_line
        # The pending proposal and where to review it
        assert "LLM proposals awaiting review: 1 defect(s), weight 1.00, listed in llm_review.csv" in one_line
        assert "accept_unreviewed_llm_classification" not in one_line
        # Known limitations under their own heading; the review file among the attachments
        assert "Known limitations (manifest key known_limitations): * Opens are injected on the whole instance when M > 1. * Single corner." in one_line
        assert "LLM Proposal Review : See llm_review.csv file" in one_line
        # The Summary reports facts: no statement of conformity
        assert "complian" not in text.lower() and "conform" not in text.lower()
        # The paraphrased list of Annex K is printed whole
        for clause in ANNEX_K_CLAUSES:
            letter = re.sub(r"^\d\.\d", "", clause)
            assert re.search(rf"\n       {letter}\) +\S", text), clause


def test_summary_without_the_optional_inputs():
    # As the existing drivers call it: manifest and universe only. It still builds, and says what it cannot know
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        c.analyze()
        builder, text = c.summary(with_details=False)
        one_line = flat(text)
        assert "Circuit Netlist : cell" in one_line and "Testbench Name : tb_cell" in one_line
        assert "Unused Circuitry : None declared in the manifest" in one_line
        assert "Not given in the manifest (key test_description)" in one_line
        assert "Not declared in the manifest (key simulator_accuracy)" in one_line
        assert "Complete universe simulation (No sampling applied)" in one_line
        assert "key z_w_j" in one_line and "None listed: the detectable defect coverage equals the defect coverage" in one_line
        assert "Known limitations (manifest key known_limitations): None declared" in one_line
        assert "| Unsimulated" not in text
        # Rule 3.3g: a universe smaller than the Defect Universe Details is a subset, and the Summary says it
        _, text = c.summary()
        assert "Complete universe simulation (No sampling applied)" in flat(text)
        c.universe = c.universe[:10]
        _, text = c.summary()
        assert "SUBSET: this Summary covers 10 of the 13 defects with weight > 0" in flat(text)
        assert "Complete universe simulation" not in flat(text)
        # Without the facts of the analysis nothing says that the Defect Universe Details got their flags
        assert builder.recommendation_status()["3.1s"] == "not exercised"
        assert {"3.3l", "3.7d"} <= not_exercised(text)


def test_not_exercised_list_follows_manifest_and_results():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected(but=("D12",))
        analyzer, _ = c.analyze()

        def status(manifest_data=None, campaign=c, with_analysis=True) -> dict:
            builder, text = campaign.summary(analyzer if with_analysis else None, manifest_data)
            result = builder.recommendation_status()
            # One answer for every recommendation and permission of Annex K, and the printed lists are that answer
            assert list(result) == ANNEX_K_CLAUSES, list(result)
            assert set(result.values()) <= {"exercised", "exercised in part", "not exercised"}
            assert not_exercised(text) == {clause for clause, value in result.items() if value == "not exercised"}
            assert exercised_in_part(text) == {clause for clause, value in result.items() if value == "exercised in part"}
            # A clause exercised in part says what was done and what was not
            assert {clause for clause, value in result.items() if value == "exercised in part"} <= set(builder.recommendation_notes())
            return result

        base = status()
        # Decided from this run: parametric defects exist, models have the recommended values, flags written, ...
        for clause in ("3.1s", "3.2m", "3.2n", "3.2o", "3.2q", "3.2r", "3.3i", "3.3m", "3.5c", "3.5g"):
            assert base[clause] == "exercised", clause
        # Parametric defects exist, but three of the four elements have none: the recommendation is followed in part
        assert base["3.1n"] == "exercised in part"
        # ... nothing was collapsed or merged, bulk opens are in, nothing is declared, no label uses a permission
        for clause in ("3.1t", "3.1x", "3.1z", "3.1u", "3.2s", "3.2p", "3.3l", "3.7d", "3.2v", "3.2w", "3.2x", "3.3n", "3.6a"):
            assert base[clause] == "not exercised", clause
        # Never exercised by this tool: layout, corners, series elements, user-defined defects
        for clause in ("3.1o", "3.1p", "3.1q", "3.1r", "3.1v", "3.1w", "3.1y", "3.1aa", "3.2t", "3.2u", "3.2y", "3.3j", "3.3k",
                       "3.5d", "3.5e", "3.5f"):
            assert base[clause] == "not exercised", clause

        # Manifest switches
        # Merging: the switch alone exercises nothing; the permission is exercised when the tool merged some elements
        assert status(manifest(perform_optimization={"merge": True, "collapse": False}))["3.1x"] == "not exercised"
        assert status(manifest(perform_optimization={"merge": True, "collapse": False},
                               merged_elements={"cell.R1": 2}))["3.1x"] == "exercised"
        assert status(manifest(merged_elements={"cell.R1": 2}))["3.1x"] == "not exercised"
        collapsed = status(manifest(perform_optimization={"merge": False, "collapse": True}))
        assert collapsed["3.1t"] == "exercised" and collapsed["3.2p"] == "exercised" and collapsed["3.1x"] == "not exercised"
        assert status(manifest(include_bulk_opens=False))["3.1z"] == "exercised"
        assert status(manifest(simulator_accuracy="as in design verification"))["3.3l"] == "exercised"
        assert status(manifest(test_description="DC sweep"))["3.7d"] == "exercised"
        assert status(with_analysis=False)["3.1s"] == "not exercised"

        # Labels: each permission is exercised by a label that uses it
        c.label("D4", category=PU, reason_code="OPEN_ONE_OF_N_PARALLEL", technical_reason="x", suggested_remediation="x")
        c.label("D2", category=PU, reason_code="SHORT_ONE_OF_N_SERIES", technical_reason="x", suggested_remediation="x")
        analyzer, _ = c.analyze()
        labelled = status()
        assert (labelled["3.2v"], labelled["3.2x"], labelled["3.2w"]) == ("exercised", "exercised", "not exercised")
        c.label("D0", category=PU, reason_code="SHORT_ONE_OF_N_SERIES", technical_reason="x", suggested_remediation="x")
        c.label("D7", category=SU, reason_code="YIELD_REDUNDANCY", technical_reason="x", suggested_remediation="x")
        c.label("D12", category=SU, reason_code="OPEN_UNUSED_OUTPUT", technical_reason="x", suggested_remediation="x")   # not simulated
        analyzer, _ = c.analyze()
        labelled = status()
        assert (labelled["3.2w"], labelled["3.6a"], labelled["3.3n"]) == ("exercised", "exercised", "exercised")
        # A proposal of the LLM that nobody confirmed exercises nothing
        (c.triage / "triage@D7.json").unlink()
        c.label("D7", source="llm", category=SU, reason_code="YIELD_REDUNDANCY", technical_reason="x")
        analyzer, _ = c.analyze()
        assert status()["3.6a"] == "not exercised"

    # The universe: no parametric defects; two shorts on one pair of nodes; opens with a scope
    with tempfile.TemporaryDirectory() as d:
        hard_only = [defect for defect in universe() if not defect.get_info()["defect_record"]["id"].startswith("DP")]
        hard_only.append(ShortModel("D20", "mosfet", "cell.M1", "short_model", "1", 1.0, None, 1, None, "s", "d"))
        c = Campaign(d, defects=hard_only)
        c.all_undetected()
        analyzer, _ = c.analyze()
        builder, _ = c.summary(analyzer, manifest(perform_optimization={"merge": False, "collapse": True}))
        result = builder.recommendation_status()
        assert (result["3.1n"], result["3.2r"], result["3.2q"]) == ("not exercised",) * 3
        # D2 and D20 short the same two nodes of M1 and are both there: same-topology defects are not collapsed
        assert result["3.2p"] == "not exercised" and result["3.1t"] == "exercised"

    class ScopedOpen(OpenModel):
        """An open whose get_info() says its scope, as the universe may do for instances with M > 1."""
        def __init__(self, scope, *args):
            super().__init__(*args)
            self._scope = scope

        def get_info(self) -> dict:
            return {**super().get_info(), "open_scope": self._scope}

    with tempfile.TemporaryDirectory() as d:
        scoped = universe()
        scoped.append(ScopedOpen("one_of_m", "D21", "mosfet", "cell.M3", "open_model", "4", 4.0, None, None, None, "d", "d"))
        c = Campaign(d, defects=scoped)
        c.all_undetected()
        analyzer, _ = c.analyze()
        result = c.summary(analyzer)[0].recommendation_status()
        assert (result["3.1u"], result["3.2s"]) == ("exercised", "not exercised")
        scoped.append(ScopedOpen("instance", "D22", "mosfet", "cell.M3", "open_model", "4", 1.0, None, None, None, "d", "d"))
        c = Campaign(d, defects=scoped)
        c.all_undetected()
        analyzer, _ = c.analyze()
        result = c.summary(analyzer)[0].recommendation_status()
        assert (result["3.1u"], result["3.2s"]) == ("exercised", "exercised")


def test_accept_unreviewed_is_declared():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        c.label("D0", source="llm", category=SU, reason_code="SHORT_SAME_VOLTAGE_NODES", technical_reason="x")
        c.label("D2", source="llm", category=PU, reason_code="SHORT_ONE_OF_N_SERIES", technical_reason="x")
        analyzer, _ = c.analyze(accept_unreviewed_llm_classification=True)
        _, text = c.summary(analyzer, manifest(accept_unreviewed_llm_classification=True))
        one_line = flat(text)
        assert "NOTICE: accept_unreviewed_llm_classification is ON. 2 defect(s), weight 5.00" in one_line
        assert "NO person has reviewed" in one_line
        assert "proposed by an LLM and applied without review: 1" in one_line
        assert table_row(text, "Detectable Weight")[0] == 12.0 - 5.0
        # The switch is declared also when it applied nothing
        (c.triage / "triage@D0.json").unlink()
        (c.triage / "triage@D2.json").unlink()
        analyzer, _ = c.analyze(accept_unreviewed_llm_classification=True)
        _, text = c.summary(analyzer, manifest(accept_unreviewed_llm_classification=True))
        assert "accept_unreviewed_llm_classification is ON. 0 defect(s)" in flat(text)


# ----------------------------------------------------------------------------------------------------------------------
# The statements about the defect universe, on a universe built by the tool's DefectEngine (see ENGINE_NETLIST)
# ----------------------------------------------------------------------------------------------------------------------

def test_summary_of_the_engine_universe():
    with tempfile.TemporaryDirectory() as d:
        c = EngineCampaign(d)
        c.all_undetected()
        analyzer, _ = c.analyze()
        builder, text = c.summary(analyzer)
        one_line = flat(text)
        assert max(len(line) for line in text.splitlines()) <= 65

        # Rule 3.5b: the expressions of the element types of this DUT, after the weights of the Annex E example
        for label in ("Resistor", "Capacitor", "Diode", "MOSFET", "BJT", "Multiplier M", "Collapsed defects", "Parametric"):
            assert f"* {label}: " in one_line, label
        assert "* Inductor:" not in one_line and "* JFET, MESFET:" not in one_line
        assert "open = (R / 800 Ohm) / 2 for each of the two terminals" in one_line
        assert "short = C / 100 fF for C of 20 fF or more, C / 50 fF below 20 fF" in one_line
        # ... with the two opens of an instance with M > 1 and the shorts to bulk multiplied by M
        assert "every short weighs M times the value above, shorts to bulk and substrate included" in one_line
        assert "the open in one of its M devices, which weighs M times the value above" in one_line
        assert "the open of the connection of the whole instance (Permission 3.2s), which weighs as one connection" in one_line
        assert "The bulk or substrate open exists once for the instance" in one_line
        # What the text says is what the universe has: M1 (W = 1 um, L = 0.2 um, M = 2)
        details = {r["defect_id"]: r for r in c.details["CELL"] if "defect_id" in r}
        weight = lambda *args, **kwargs: float(details[c.find(*args, **kwargs)]["weight"])
        assert weight("M1", "short", "D-G") == 2 * 1.0                                 # W in um, times M
        assert abs(weight("M1", "short", "D-S") - 2 * (0.35 * 1 / 0.2 + 1.0)) < 1e-9   # D-S and D-B collapsed, times M
        assert weight("M1", "open", "D", scope="one_of_m") == 2.0 and weight("M1", "open", "D", scope="instance") == 1.0
        assert weight("M1", "open", "G", scope="one_of_m", model="open_gate_model") == 1.0
        assert weight("M1", "open", "G", scope="instance", model="open_model") == 0.5
        assert weight("M1", "open", "B", scope="instance") == 0.2
        assert weight("R1", "open", "P") == 10e3 / 800 and weight("R1", "short", "P-N") == 800 / 10e3
        assert weight("R4", "open", "P", scope="one_of_m") == 2 * 40e3 / 800 and weight("R4", "open", "P", scope="instance") == 2.0
        assert weight("C1", "short", "P-N") == 10.0

        # Rule 3.1m: the two exclusions made on purpose, in the tool's words, and the collapsed defects
        assert ("1 defect(s) [mosfet]: Excluded with weight 0: the channel of this transistor is longer than 2 µm, and a spot "
                "defect wide enough to bridge drain and source across it (more than 1.5 µm)") in one_line
        assert ("6 defect(s) [mosfet]: Defect has been collapsed into <defect>: the terminals <pair> are on the same pair of "
                "nodes as the terminals <pair>") in one_line
        # The second terminal open of R1, R2, C1, D1 and R3, and the two of R4 (one of M devices, whole instance)
        assert "7 defect(s) [resistor, capacitor, diode]: Defect has been collapsed" in one_line

        # Rule 3.2k: DF_PDK, the principal quantity of each element type, the corners and where they come from
        assert "DF_PDK = 2; one MIN and one MAX defect for each element that has parametric defects" in one_line
        assert ("* mosfet: W/L, deviated through the instance parameter w with L as it is; corners -27.5% / +27.5% from "
                "typical (assumed by the tool)") in one_line
        assert ("* resistor: resistance, deviated through the instance parameter r; corners -25% / +25% from typical "
                "(assumed by the tool)") in one_line
        assert "* capacitor: capacitance, deviated through the instance parameter c; corners -25% / +25%" in one_line
        assert "PDK Corner Source : All assumed by the tool" in one_line and "No PDK corner file is read" in one_line
        # ... and they are the corners of the defects: W of M1 (1 um) at 0.725 um and 1.275 um, defective 0.45 and 1.55
        for direction, corner, defective in (("MIN", 0.725e-6, 0.45e-6), ("MAX", 1.275e-6, 1.55e-6)):
            parameter, = details[c.find("M1", "parametric", direction)]["parameters"]
            assert parameter["name"].lower() == "w" and abs(parameter["corner_value"] - corner) < 1e-15
            assert abs(parameter["defective_value"] - defective) < 1e-15
        # Recommendation 3.1n in part: Q1 and D1 have no principal parameter on the instance line
        assert ("Without Parametric : 2 of the 10 elements with defects have no parametric defect (bjt: 1, diode: 1)") in one_line
        assert "Recommendation 3.1n is followed for the other elements only" in one_line
        assert not [r for r in details.values() if r["defect_instance"] in ("CELL.Q1", "CELL.D1") and r["defect_type"] == "parametric"]

        # What the universe does not cover: the switch S1, and the instance R3 with M = 1.5
        assert c.engine.get_unsupported_elements() == ["CELL.S1"] and c.engine.get_unresolved_multipliers() == ["CELL.R3"]
        assert "Unsupported Elements : 1 element(s) of a kind that the tool cannot handle (CELL.S1)" in one_line
        assert "the coverage stated here does not cover them" in one_line and "'supported': false in defect_universe_elements.json" in one_line
        assert "Unresolved Multipliers : 1 instance(s) with a multiplier M that is not a whole number of devices (CELL.R3)" in one_line
        assert "1 element(s) [voltage_switch]: The tool does not support elements of type voltage_switch: no defect is enumerated for <name>" in one_line
        # Rule 3.1f: the element list is named as a part of the Defect Universe Details, and the file is there
        assert ("Defect Universe Details : See defect_universe_details.json file (the defects of each element, Rule 3.1g) and "
                "defect_universe_elements.json file (every circuit element of the DUT") in one_line and "Rule 3.1f)" in one_line
        assert c.elements_file.exists()

        # Rule 3.7c
        status = builder.recommendation_status()
        notes = builder.recommendation_notes()
        for clause in ("3.1s", "3.1t", "3.1u", "3.1x", "3.1z", "3.2m", "3.2n", "3.2o", "3.2q", "3.2r", "3.2s"):
            assert status[clause] == "exercised", clause
        assert status["3.1n"] == "exercised in part" and status["3.2p"] == "exercised in part" and status["3.2y"] == "not exercised"
        assert exercised_in_part(text) == {"3.1n", "3.2p"} and {"3.2y", "3.1v", "3.2t"} <= not_exercised(text)
        # 3.2p: the collapse is inside one element; the shorts of different elements on one pair of nodes are counted.
        # Counted here from the Defect Universe Details: in-out (M1, R1, R2), out-vss (M1, C1), in-vss (M1, M3),
        # n1-vdd (M2, R4), n2-vss (M3, D1)
        pairs = {}
        for record in details.values():
            if record["defect_type"] == "short" and record["weight"] > 0:
                pairs.setdefault(frozenset((record["n1"], record["n2"])), []).append(record["defect_instance"])
        shared = sum(len(elements) for elements in pairs.values() if len(elements) > 1)
        assert shared == 11 and sum(len(elements) for elements in pairs.values()) == 16
        assert "collapsed inside one element only: 11 of the 16 shorts of the universe join two nodes that the short of another element also joins" in notes["3.2p"]
        assert f"* 3.2p) {notes['3.2p']}" in one_line
        assert "2 of the 10 elements with defects have no parametric defect" in notes["3.1n"]
        assert "1 transistor instance(s) with M of 2 or more have one bulk or substrate open for the whole instance" in notes["3.1z"]
        assert "1 element(s) of the universe stand for identical parallel elements that the tool merged" in notes["3.1x"]
        assert details[c.find("R4", "short", "P-N")]["merged"] == 2 and c.manifest_data["merged_elements"] == {"CELL.R4": 2}

    # Without merged elements, instances with M > 1 and collapsing, those clauses are not exercised
    plain = "* plain\n.SUBCKT CELL a b c\nR1 a b 10k\nM1 a b c c NMOD W=1u L=0.2u\n.ENDS\nXDUT a b c CELL\n.end\n"
    with tempfile.TemporaryDirectory() as d:
        c = EngineCampaign(d, netlist_text=plain, perform_optimization={"merge": True, "collapse": False})
        c.all_undetected()
        analyzer, _ = c.analyze()
        builder, text = c.summary(analyzer)
        status = builder.recommendation_status()
        for clause in ("3.1t", "3.1u", "3.1x", "3.1z", "3.2p", "3.2s"):
            assert status[clause] == "not exercised", clause
        assert status["3.1n"] == "exercised" and exercised_in_part(text) == set()
        one_line = flat(text)
        assert "Without Parametric : None: each of the 2 elements with defects has its two parametric defects" in one_line
        assert "Unsupported Elements : None" in one_line and "Unresolved Multipliers : None" in one_line
        assert "* Multiplier M: every element with defects has M = 1" in one_line

    # Bulk opens left out by the manifest (Permission 3.1z), with the justification of Rule 3.1m in the tool's words
    with tempfile.TemporaryDirectory() as d:
        c = EngineCampaign(d, include_bulk_opens=False)
        c.all_undetected()
        analyzer, _ = c.analyze()
        builder, text = c.summary(analyzer)
        assert builder.recommendation_status()["3.1z"] == "exercised"
        assert "every bulk and substrate open has weight 0" in builder.recommendation_notes()["3.1z"]
        assert ("3 defect(s) [mosfet]: Excluded with weight 0 on request of the manifest (include_bulk_opens is false): the "
                "bulk of this transistor is common to the other transistors on it") in flat(text)

    # Corners given by the manifest are stated as such, next to the assumed ones
    with tempfile.TemporaryDirectory() as d:
        c = EngineCampaign(d, pdk_corners={"mosfet.w_over_l": {"low": -0.34, "high": 0.14}}, df_pdk=2.0)
        c.all_undetected()
        analyzer, _ = c.analyze()
        one_line = flat(c.summary(analyzer)[1])
        assert "corners -34% / +14% from typical (manifest key pdk_corners)" in one_line
        assert "corners -25% / +25% from typical (assumed by the tool)" in one_line
        assert "Given by the manifest (key pdk_corners) where marked so above; the others are assumed by the tool" in one_line


def test_timeout_and_simulator_come_from_the_campaign():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        ids = [defect.get_info()["defect_record"]["id"] for defect in c.universe]
        # The campaign director writes its metadata in a subfolder of the results (campaign_store.py)
        (c.results / "campaign").mkdir()
        (c.results / "campaign" / "campaign_meta.json").write_text(
            '{"signature": "x", "timeout_s": 120, "ngspice_version": "ngspice-42", "counts": {"defects": 13}}')
        # Every result simulated with the same time-out
        for identifier in ids:
            c.result(identifier, extra={"timeout_s": 60}, **GOLDEN)
        analyzer, _ = c.analyze()
        assert analyzer.get_analysis_info()["campaign_meta"]["ngspice_version"] == "ngspice-42"
        assert analyzer.get_analysis_info()["result_timeouts"] == {"60": 13}
        one_line = flat(c.summary(analyzer)[1])
        assert "Simulator : ngspice-42" in one_line and "Simulation Time-out : 60 s for each defect (13 results)" in one_line
        # A second pass with a longer time-out simulated two defects again: their results carry their own time-out
        for identifier in ids[:2]:
            c.result(identifier, extra={"timeout_s": 120}, **GOLDEN)
        analyzer, _ = c.analyze()
        one_line = flat(c.summary(analyzer)[1])
        assert "the results were obtained with different time-outs: 11 with 60 s, 2 with 120 s" in one_line
        assert "each result carries its own time-out (key timeout_s)" in one_line and "for each defect (" not in one_line


def test_table_keeps_its_width_with_large_weights():
    from src import CoverageReportBuilder
    fit = CoverageReportBuilder._fit
    # Two decimals while they fit, then fewer, then the exponent notation: never wider than the column
    assert [fit(value, 7) for value in (0.0, 17.05, 9999.99, 31763.545653, 123456.7, 1234567.4, 62400036565.54)] == \
        ["   0.00", "  17.05", "9999.99", "31763.5", " 123457", "1234567", "6.2e+10"]
    assert fit(39203.820653, 8) == "39203.82" and fit(62400036565.54, 8) == "6.24e+10"
    with tempfile.TemporaryDirectory() as d:
        heavy = universe()
        heavy.append(OpenModel("D30", "resistor", "cell.R9", "open_model", "1", 6.24e10, 2, None, None, "p", "p"))
        heavy.append(ShortModel("D31", "resistor", "cell.R9", "short_model", "1", 31763.545653, None, None, None, "p", "q"))
        c = Campaign(d, defects=heavy)
        c.all_undetected()
        analyzer, _ = c.analyze()
        _, text = c.summary(analyzer)
        assert max(len(line) for line in text.splitlines()) <= 65
        row = next(line for line in text.splitlines() if line.startswith("| Total Weight"))
        assert [cell.strip() for cell in row.strip("|").split("|")[1:]] == ["31775.5", "6.2e+10", "6.24e+10", "2.00"], row
        assert len({len(line) for line in text.splitlines() if line.startswith(("|", "+"))}) == 1


def test_labels_bound_to_the_id_only_are_declared():
    with tempfile.TemporaryDirectory() as d:
        c = Campaign(d)
        c.all_undetected()
        engineer = dict(category=SU, reason_code="SHORT_SAME_VOLTAGE_NODES", technical_reason="x", suggested_remediation="None")
        c.label("D0", **engineer)
        c.label("D11", instance_name="cell.R2", **engineer)
        analyzer, printed = c.analyze()
        assert analyzer.get_analysis_info()["labels_by_id_only"] == 1 and analyzer.get_analysis_info()["labels_by_id_only_applied"] == 1
        assert "1 of the labels by an engineer applied here identify their defect by its id only" in flat(c.summary(analyzer)[1])
        # With the element named in every label the Summary has nothing to declare
        c.label("D0", instance_name="cell.R1", **engineer)
        analyzer, printed = c.analyze()
        assert "identify their defect by its id only" not in flat(c.summary(analyzer)[1])


if __name__ == "__main__":
    test_summary_items()
    test_summary_without_the_optional_inputs()
    test_not_exercised_list_follows_manifest_and_results()
    test_accept_unreviewed_is_declared()
    test_summary_of_the_engine_universe()
    test_timeout_and_simulator_come_from_the_campaign()
    test_table_keeps_its_width_with_large_weights()
    test_labels_bound_to_the_id_only_are_declared()
    print("test_coverage_summary: OK")
