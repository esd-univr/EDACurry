"""A tiny hand-made campaign for the tests of the analysis, of the label review and of the Defect Coverage Summary:
a universe of thirteen defects built from the tool's own defect models, with result files, triage files and Defect
Universe Details written by hand in a temporary folder. Nothing is simulated and no LLM is involved.

Not a test by itself: it is imported by test_review_labels.py and test_coverage_summary.py."""
import contextlib
import io
import json
import sys
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import ShortModel, OpenModel, OpenGateModel, ParametricModel, Analyzer, CoverageReportBuilder
from src import review

CMP_VARS = ["v_out", "i_q"]
GOLDEN = {"v_out": 1.0, "i_q": 1e-3}
# v_out: golden +/- 5 %, i.e. [0.95, 1.05]; i_q: absolute limit on one side only, as in the benchmark manifests
TEST_LIMITS = {"i_q": {"lower": None, "upper": 2e-3}}
TOLERANCE = 5


def manifest(**changes) -> dict:
    data = {
        "dut": "cell", "dialect": "hspice", "tolerance_limit": TOLERANCE, "cmp_vars": list(CMP_VARS),
        "test_limits": TEST_LIMITS, "llm_triage": False, "include_bulk_opens": True,
        "perform_optimization": {"merge": False, "collapse": False},
        "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                            "parameters": [{"name": None, "exclusion_reason": None}]},
        "process_model": {"pdk_name": "synthetic models", "corner": "typical"},
    }
    data.update(changes)
    return data


def universe() -> list:
    """Thirteen defects with weight > 0. Arguments as in models.py: id, element type, instance, model name, M, weight,
    collapsed, merged, zero-weight justification, then the nodes (or the parameter)."""
    return [
        ShortModel("D0", "resistor", "cell.R1", "short_model", "1", 2.0, None, 1, None, "a", "b"),
        OpenModel("D1", "resistor", "cell.R1", "open_model", "1", 1.0, 2, 1, None, "a", "a"),
        ShortModel("D2", "mosfet", "cell.M1", "short_model", "1", 3.0, None, 1, None, "d", "s"),
        ShortModel("D3", "mosfet", "cell.M1", "short_model", "1", 1.0, None, 1, None, "g", "s"),
        OpenModel("D4", "mosfet", "cell.M1", "open_model", "1", 1.0, None, 1, None, "d", "d"),
        OpenModel("D5", "mosfet", "cell.M1", "open_model", "1", 0.5, None, 1, None, "g", "g"),
        OpenGateModel("D6", "mosfet", "cell.M1", "open_gate_model", "1", 0.5, None, 1, None, "d", "g", "s", "g_open"),
        ShortModel("D7", "capacitor", "cell.C1", "short_model", "1", 4.0, None, 1, None, "x", "y"),
        OpenModel("D8", "capacitor", "cell.C1", "open_model", "1", 2.0, 2, 1, None, "x", "x"),
        ParametricModel("DP9", "resistor", "cell.R1", "MIN", "1", 1.0, None, 1, None, "r", 1000.0, 750.0),
        ParametricModel("DP10", "resistor", "cell.R1", "MAX", "1", 1.0, None, 1, None, "r", 1000.0, 1250.0),
        ShortModel("D11", "resistor", "cell.R2", "short_model", "1", 2.0, None, 1, None, "b", "c"),
        OpenModel("D12", "resistor", "cell.R2", "open_model", "1", 1.0, 2, 1, None, "b", "b"),
    ]


def universe_details(defects: list) -> dict:
    """Defect Universe Details in the layout that DefectEngine writes: the defects of the universe, three defects with
    weight 0 (which are only here, with their justification) and one element excluded from defect injection."""
    records = []
    for defect in defects:
        info = defect.get_info()
        record = info["defect_record"]
        nodes = record["node_terminals"]
        records.append({
            "No_2427_defect": False, "component_category": record["component_category"], "defect_type": str(record["type"]),
            "open_gate": "r1" in info, "defect_id": record["id"], "defect_instance": record["instance_name"],
            "name": record["model_name"], "multiplier": record["multiplier"], "weight": record["weight"],
            "collapsed": record["collapsed"], "merged": record["merged"], "z_w_j": None,
            "n1": nodes[0] if nodes else None, "n2": nodes[1] if len(nodes) > 1 else None,
        })
    same_node = "DG short has a weight of 0 because terminals D and G are nominally connected to the same node ({})"
    for defect_id, category, defect_type, instance, justification in (
            ("D13", "mosfet", "short", "cell.M1", same_node.format("d")),
            ("D14", "resistor", "open", "cell.R1", "Defect has been collapsed"),
            ("D15", "mosfet", "short", "cell.M2", same_node.format("n7"))):
        records.append({
            "No_2427_defect": False, "component_category": category, "defect_type": defect_type, "open_gate": False,
            "defect_id": defect_id, "defect_instance": instance, "name": f"{defect_type}_model", "multiplier": "1",
            "weight": 0, "collapsed": None, "merged": 1, "z_w_j": justification, "n1": "d", "n2": "d",
        })
    records.append({"No_2427_defect": True, "component_category": "voltage_source", "defect_instance": "cell.V1",
                    "z_w_j": "Independent source: a stimulus, not part of the application circuitry"})
    return {"cell": records}


def log(**values) -> str:
    """A simulation log with the given measurements, in the layout of ngspice as the engine saves it."""
    lines = ["stdout Circuit: * synthetic campaign", "stdout No. of Data Rows : 59", "stdout Measurements for Transient Analysis"]
    lines += [f"stdout {name:<19} =  {value:.6e} from=  5.000000e-06 to=  2.000000e-05" for name, value in values.items()]
    return "\n".join(lines)


class Campaign:
    """Folders and files of one synthetic campaign. Every analyze() builds a new Analyzer, as a new run of the tool does."""

    def __init__(self, folder, defects: list = None, golden: dict = None):
        self.root = Path(folder)
        self.results = self.root / "simulation_results"
        self.output = self.root / "output"
        self.triage = self.output / "llm_triage"
        self.review_file = self.output / "llm_review.csv"
        self.details_file = self.output / "defect_universe_details.json"
        for path in (self.results, self.triage):
            path.mkdir(parents=True, exist_ok=True)
        self.netlist = self.root / "tb_cell.hsp"
        self.netlist.write_text("* synthetic netlist\n.SUBCKT cell a b c\nR1 a b r=1k\nR2 b c r=1k\n.ENDS\n")
        self.entry_point = self.root / "top.hsp"
        self.entry_point.write_text('* synthetic testbench\n.include "tb_cell.hsp"\n.end\n')
        self.universe = defects if defects is not None else universe()
        self.details = universe_details(self.universe)
        self.write_details()
        self.write_golden(GOLDEN if golden is None else golden)

    def write_details(self):
        with open(self.details_file, "w") as f:
            json.dump(self.details, f, indent=4)

    def write_golden(self, values: dict):
        with open(self.results / "golden_report.json", "w") as f:
            json.dump({"target": "golden simulation", "timeout_limit_exceeded": False, "simulation_result": log(**values)}, f)

    def result(self, target: str, text: str = None, timeout: bool = False, extra: dict = None, **values):
        """Result file of one defect: a complete log with the given measurements, or the given text."""
        content = {"target": target, "timeout_limit_exceeded": timeout,
                   "simulation_result": log(**values) if text is None else text}
        content.update(extra or {})
        with open(self.results / f"{target}.json", "w") as f:
            json.dump(content, f, indent=4)

    def all_undetected(self, but: tuple = ()):
        """A result inside the limits for every defect of the universe except the given ones."""
        for defect in self.universe:
            defect_id = defect.get_info()["defect_record"]["id"]
            if defect_id not in but:
                self.result(defect_id, **GOLDEN)

    def label(self, defect_id: str, **content):
        """Triage file of one defect, exactly with the given keys (plus the id)."""
        with open(self.triage / f"triage@{defect_id}.json", "w") as f:
            json.dump({"defect_id": defect_id, **content}, f, indent=4)

    def analyze(self, **options) -> tuple:
        """Runs the analysis; returns the Analyzer and everything it printed."""
        options.setdefault("llm_triage", False)
        printed = io.StringIO()
        with contextlib.redirect_stdout(printed):
            analyzer = Analyzer(self.universe, TOLERANCE, CMP_VARS, self.results, None, self.netlist, self.entry_point,
                                self.root / "netlists", self.output, test_limits=TEST_LIMITS, **options)
            analyzer.analyze()
        return analyzer, printed.getvalue()

    def record(self, defect_id: str) -> dict:
        for defect in self.universe:
            record = defect.get_info()["defect_record"]
            if record["id"] == defect_id:
                return record
        raise KeyError(defect_id)

    def status(self, defect_id: str) -> str:
        return str(self.record(defect_id)["detection_status"])

    def detail(self, defect_id: str) -> dict:
        """Record of one defect in the Defect Universe Details file, as it is on disk now."""
        with open(self.details_file) as f:
            details = json.load(f)
        return next(r for records in details.values() for r in records if r.get("defect_id") == defect_id)

    def review_rows(self) -> list:
        """Rows of the review file, as the tool reads them."""
        rows, _ = review.read_review_file(self.review_file)
        return rows

    def decide(self, defect_id: str, decision: str, reviewer: str = "A. Reviewer", note: str = ""):
        """Writes a decision in the review file, as a person does in a spreadsheet."""
        rows = self.review_rows()
        row = next(r for r in rows if r["defect_id"] == defect_id)
        row["review_status"], row["reviewer"], row["reviewer_note"] = decision, reviewer, note
        self.review_file.write_text(review.review_file_text(rows, ";"), encoding="utf-8")

    def summary(self, analyzer=None, manifest_data: dict = None, with_details: bool = True) -> tuple:
        """The Defect Coverage Summary of the current state; returns the builder and the text. With an Analyzer, the
        builder gets what edacurry2427.py gives it: the facts of the analysis, the name of the netlist and the details."""
        analysis_info = None
        if analyzer is not None:
            analysis_info = analyzer.get_analysis_info()
            analysis_info["original_netlist_file"] = str(self.netlist)
        with contextlib.redirect_stdout(io.StringIO()):
            builder = CoverageReportBuilder(manifest_data or manifest(), self.universe, analysis_info,
                                            self.details if with_details else None)
            text = builder.build_coverage_report()
        return builder, text
