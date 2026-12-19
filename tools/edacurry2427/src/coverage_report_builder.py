# @author: Christian Checchetti (chris22checchetti@gmail.com)
# This module analyses all retrieved and produced data to generate the final defect coverage report required by the standard

import json
import re
import textwrap
from pathlib import Path
from typing import List
from .models import DefectModel, DefectType
from . import review


# ======================================================================================================================
# Weight expressions printed in the Summary (Rule 3.5b)
# The Summary states the weighting method and, with it, the expressions that the tool uses. This list describes what
# DefectEngine (universe.py) computes; it is plain text and it is the only place to update when a weight changes there.
# Each entry: (label, when it is printed, expressions). "When" is a tuple of element types (the entry is printed if the
# DUT has such elements), or "multiplier" (some instance has M other than 1), "collapse" (the manifest asks for the
# collapse of equivalent defects), "always".
# ======================================================================================================================
WEIGHT_EXPRESSIONS = [
    ("Resistor", ("resistor",),
     "short = 800 Ohm / R; open = (R / 800 Ohm) / 2 for each of the two terminals, so that the open of the resistor "
     "(the two collapsed, Recommendation 3.1t) weighs R / 800 Ohm. Without a positive number as value on the instance "
     "line (r=, or the first value without a name): short = 1, open = 1 for each terminal"),
    ("Capacitor", ("capacitor",),
     "short = C / 100 fF for C of 20 fF or more, C / 50 fF below 20 fF; open = 1 for each terminal. Without a positive "
     "number as value on the instance line (c=, or the first value without a name): short = 1"),
    ("Inductor", ("inductor",), "short = 1; open = 1 for each terminal"),
    ("Diode", ("diode",),
     "short = sqrt(A); open = (1 / A) / 2 for each terminal, so that the open of the diode weighs 1 / A; A = area / "
     "1 um^2 for an area in square metres (below 1e-6), A = area for an area given as a factor of the unit device, "
     "A = 1 without an area"),
    ("MOSFET", ("mosfet",),
     "drain-gate and gate-source short = W in um; drain-source short = 0.35 x W / L, or 0 for L > 2 um; each short to "
     "bulk = 1; drain open = source open = 1; gate open = 0.5 with open_model plus 0.5 with open_gate_model; bulk open "
     "= 0.2, or 0 when the manifest sets include_bulk_opens to false"),
    ("BJT", ("bjt",),
     "collector-base, collector-emitter and base-emitter short = sqrt(A); each short to substrate = 1; collector, base "
     "and emitter open = 1 / A each; substrate open = 0.2, or 0 when the manifest sets include_bulk_opens to false; "
     "A as for the diode"),
    ("JFET, MESFET", ("jfet", "mesfet"),
     "with W and L on the instance line: drain-gate and gate-source short = W in metres, drain-source short = 0.35 x "
     "W / L, or 0 for L > 2 um; with an area only: short = sqrt(area / 1 um^2); otherwise short = 1; open = 1 for "
     "each terminal"),
    ("Multiplier M", "multiplier",
     "every short weighs M times the value above, shorts to bulk and substrate included: each of the M parallel devices "
     "of the instance has that short site, and all of them give the same circuit. Opens of an instance with a whole M "
     "of 2 or more, two defects for each terminal and open model: the open in one of its M devices, which weighs M "
     "times the value above (it stands for the M equivalent opens, Recommendation 3.1u), and the open of the "
     "connection of the whole instance (Permission 3.2s), which weighs as one connection: the value above for a "
     "MOSFET, 1 for each terminal of any other element. The bulk or substrate open exists once for the instance, with "
     "the value above not multiplied by M. With an M that is not a whole number the opens disconnect the whole "
     "instance and weigh int(M) times the value above"),
    ("Collapsed defects", "collapse",
     "a defect that stands for collapsed defects weighs the sum of their weights (Rule 3.5a): the two terminal opens "
     "of a two-terminal element, and the shorts of one element that join the same two nodes"),
    ("Parametric", "always", "1 for every parametric defect (Recommendation 3.5g)"),
]

# Names of the principal quantities of the parametric defects, as the Summary prints them
QUANTITY_NAMES = {"w_over_l": "W/L", "r": "resistance", "c": "capacitance", "l": "inductance", "is": "saturation current IS"}


class CoverageReportBuilder:
    _manifest : json
    _defect_universe : List[DefectModel]

    # Standard 65-char width for optimal A4 PDF printing
    PAGE_WIDTH = 65

    # analysis_info: facts of the analysis that are not in the defect records (Analyzer.get_analysis_info(), plus the
    #   file names that the caller knows: see edacurry2427.py). Without it the Summary says less: it cannot name the
    #   files used nor confirm what was written to the Defect Universe Details.
    # universe_details: the Defect Universe Details (DefectEngine.get_universe_details()). The defects with weight 0
    #   are only there, not in the universe, and their justifications belong in the Summary (Rule 3.1m).
    def __init__(self, manifest, universe, analysis_info : dict = None, universe_details : dict = None):
        if not manifest:
            raise ValueError("[CoverageReportBuilder] Initialization error: no manifest file has been provided")
        self._manifest = manifest
        if not universe:
            raise ValueError("[CoverageReportBuilder] Initialization error: no defect universe has been provided")
        self._defect_universe = universe
        self._analysis_info = analysis_info or {}
        self._universe_details = universe_details
        if self._universe_details is None and self._analysis_info.get("universe_details_file"):
            # The file that the tool wrote before the campaign holds the same records
            try:
                with open(self._analysis_info["universe_details_file"], "r", encoding="utf-8") as f:
                    self._universe_details = json.load(f)
            except Exception:
                self._universe_details = None


    def _format_banner(self, title: str) -> str:
        """Creates a full-width top/bottom document banner."""
        border = "=" * self.PAGE_WIDTH
        centered_title = title.center(self.PAGE_WIDTH)
        return f"{border}\n{centered_title}\n{border}\n\n"


    def _format_section_header(self, title: str) -> str:
        """Creates a full-width section header with an underline."""
        underline = "-" * self.PAGE_WIDTH
        return f"{title}\n{underline}\n"


    def _format_kv(self, key: str, value: str, indent: int = 3, key_width: int = 24) -> str:
        """Formats a key-value pair with aligned columns and automatic wrapping on the right margin."""
        prefix = " " * indent + f"- {key:<{key_width}} : "
        subsequent = " " * len(prefix)
        return textwrap.fill(
            str(value),
            width=self.PAGE_WIDTH,
            initial_indent=prefix,
            subsequent_indent=subsequent
        ) + "\n"


    def _format_paragraph(self, text: str, initial_indent: str = "   ", subsequent_indent: str = "   ") -> str:
        """Wraps a long text paragraph cleanly within PAGE_WIDTH."""
        return textwrap.fill(
            text,
            width=self.PAGE_WIDTH,
            initial_indent=initial_indent,
            subsequent_indent=subsequent_indent
        ) + "\n"


    def _format_item(self, text: str, indent: int = 6) -> str:
        """One item of a list under a '- Heading:' line."""
        return self._format_paragraph(text, initial_indent=" " * indent + "* ", subsequent_indent=" " * (indent + 2))


    @staticmethod
    def _eng(value: float, unit: str) -> str:
        """A value with its SI prefix, e.g. 1e9 -> '1 GOhm'."""
        for factor, prefix in ((1e12, "T"), (1e9, "G"), (1e6, "M"), (1e3, "k")):
            if abs(value) >= factor:
                return f"{value / factor:g} {prefix}{unit}"
        return f"{value:g} {unit}"


    @staticmethod
    def _fit(value: float, width: int) -> str:
        """A weight in a column of the coverage table: two decimals when they fit, otherwise fewer, otherwise the
        exponent notation with the digits that fit. The columns keep their width whatever the size of the DUT."""
        for decimals in (2, 1, 0):
            text = f"{value:{width}.{decimals}f}"
            if len(text) <= width:
                return text
        for digits in range(width - 5, -1, -1):
            text = f"{value:{width}.{digits}e}"
            if len(text) <= width:
                return text
        return f"{value:.0e}"


    @staticmethod
    def _is_listed_undetectable(info: dict) -> bool:
        """True for a defect with an applied label: potentially undetectable or structurally undetectable."""
        return str(info.get("undetectability_reason") or "").lower() in review.UNDETECTABLE_CATEGORIES


    def _compute_metrics(self, defect_list: list) -> dict:
        """
        Computes all IEEE Std 2427-2025 coverage metrics for a given list of DefectModel objects:
        - Defect Coverage (Rule 3.3a)
        - Unknown Percentage (Rule 3.3b)
        - Undetected Percentage (Rule 3.3d)
        - Unsimulated Percentage (defects with weight > 0 without a simulation; Rules 3.3d, 3.3g)
        - Detectable Defect Coverage (Rules 3.4a & 3.4c)
        """
        total_weight = 0.0
        detected_weight = 0.0
        unknown_weight = 0.0
        undetected_weight = 0.0
        unsimulated_weight = 0.0

        detectable_total_weight = 0.0
        detectable_detected_weight = 0.0

        count_total = 0
        count_detected = 0
        count_unsimulated = 0

        for defect in defect_list:
            record = defect.get_record()
            info = record.get_info()

            weight = float(info.get("weight") or 0.0)
            # Ignore collapsed or excluded defects with weight 0
            if weight <= 0.0:
                continue

            status = str(info.get("detection_status") or "unsimulated").lower()
            listed_undetectable = self._is_listed_undetectable(info)

            count_total += 1
            total_weight += weight

            # 1. Standard Defect Coverage accumulation (Rules 3.3a, 3.3b, 3.3d)
            if status == "detected":
                detected_weight += weight
                count_detected += 1
            elif status == "unknown":
                unknown_weight += weight
            elif status == "undetected" or listed_undetectable:
                # A defect with an applied undetectable label counts as undetected also when it was not simulated
                # (Permission 3.3n)
                undetected_weight += weight
            else:
                # Not simulated and not listed as undetectable: it is not "undetected", which is the result of a
                # simulation (Rule 3.3d). It stays in the denominator of the coverage (Rule 3.3a counts every defect
                # of the application circuitry) and is reported on its own line.
                unsimulated_weight += weight
                count_unsimulated += 1

            # 2. Detectable Defect Coverage accumulation (Rule 3.4c)
            # Excludes structurally_undetectable and potentially_undetectable from denominator
            if not listed_undetectable:
                detectable_total_weight += weight
                if status == "detected":
                    detectable_detected_weight += weight

        def calc_pct(num: float, den: float) -> float:
            return (num / den) * 100.0 if den > 0.0 else 0.0

        return {
            "count_total": count_total,
            "count_detected": count_detected,
            "count_unsimulated": count_unsimulated,
            "total_weight": total_weight,
            "detectable_weight": detectable_total_weight,
            "defect_coverage": calc_pct(detected_weight, total_weight),
            "detectable_coverage": calc_pct(detectable_detected_weight, detectable_total_weight),
            "unknown_pct": calc_pct(unknown_weight, total_weight),
            "undetected_pct": calc_pct(undetected_weight, total_weight),
            "unsimulated_pct": calc_pct(unsimulated_weight, total_weight)
        }


    # ------------------------------------------------------------------------------------------------------------------
    # Data read from the universe
    # ------------------------------------------------------------------------------------------------------------------

    def _infos(self) -> list:
        """get_info() of every defect of the universe: model values plus the defect record."""
        return [defect.get_info() for defect in self._defect_universe]


    @staticmethod
    def _open_scope(info: dict):
        """Scope of an open, when the universe says it: one of M parallel devices, or the whole instance."""
        return info.get("open_scope") or info["defect_record"].get("open_scope")


    @staticmethod
    def _parameters(info: dict) -> list:
        """(name, typical value, corner value) of every parameter that a parametric defect changes: the list
        'parameters' when the universe gives one, otherwise the single parameter of the defect."""
        if info.get("parameters"):
            return [(p.get("name") or p.get("parameter_name"), p.get("typical_value"),
                     p.get("corner_value", p.get("pdk_corner_value"))) for p in info["parameters"] if isinstance(p, dict)]
        if info.get("parameter_name") is not None:
            return [(info["parameter_name"], info.get("typical_value"), info.get("pdk_corner_value"))]
        return []


    def _applied_labels(self, infos: list) -> list:
        """Records of the defects with an applied undetectable label and weight > 0."""
        return [info["defect_record"] for info in infos
                if self._is_listed_undetectable(info["defect_record"]) and float(info["defect_record"].get("weight") or 0.0) > 0.0]


    def _detail_records(self) -> list:
        """Records of the Defect Universe Details, or None when they are not available."""
        if not isinstance(self._universe_details, dict):
            return None
        return [record for records in self._universe_details.values() if isinstance(records, list)
                for record in records if isinstance(record, dict)]


    def _element_categories(self) -> set:
        """Element types of the DUT that have defects, from the universe and, when available, from the Defect
        Universe Details (which also hold the elements whose defects all have weight 0)."""
        categories = {str(info["defect_record"].get("component_category")) for info in self._infos()}
        for record in self._detail_records() or []:
            if "defect_id" in record and not record.get("No_2427_defect"):
                categories.add(str(record.get("component_category")))
        return categories


    def _has_multipliers(self) -> bool:
        """True if some element with defects has a multiplier M other than 1."""
        values = [info["defect_record"].get("multiplier") for info in self._infos()]
        values += [record.get("multiplier") for record in self._detail_records() or [] if "defect_id" in record]
        for value in values:
            try:
                if value is not None and float(value) != 1.0:
                    return True
            except (TypeError, ValueError):
                return True         # an M that is not a number
        return False


    def _elements_without_parametric(self):
        """Elements that have short or open defects and no parametric defect at all: (number of elements with defects,
        {element type: number without parametric defects}), or None without the Defect Universe Details. An element
        whose parametric defects have weight 0 (excluded by the manifest, with their justification) has them."""
        if not isinstance(self._universe_details, dict):
            return None
        elements = {}
        for cell, records in self._universe_details.items():
            for record in records if isinstance(records, list) else []:
                if not isinstance(record, dict) or "defect_id" not in record or record.get("No_2427_defect"):
                    continue
                entry = elements.setdefault((cell, record.get("defect_instance")), [str(record.get("component_category")), False])
                if str(record.get("defect_type")) == str(DefectType.PARAMETRIC):
                    entry[1] = True
        missing = {}
        for category, has_parametric in elements.values():
            if not has_parametric:
                missing[category] = missing.get(category, 0) + 1
        return len(elements), dict(sorted(missing.items()))


    def _duplicate_shorts(self, infos: list) -> tuple:
        """Shorts of the universe that join the same two nodes as another short: (number of them inside one element,
        number of them in one subcircuit, whatever the element). Node names are local to a subcircuit, so shorts of
        different subcircuit copies of a hierarchical DUT are not compared."""
        by_instance, by_cell = {}, {}
        for info in infos:
            record = info["defect_record"]
            if record.get("type") != DefectType.SHORT:
                continue
            nodes = frozenset(str(node) for node in (record.get("node_terminals") or []))
            instance = str(record.get("instance_name"))
            by_instance[(instance, nodes)] = by_instance.get((instance, nodes), 0) + 1
            by_cell[(instance.split(".", 1)[0], nodes)] = by_cell.get((instance.split(".", 1)[0], nodes), 0) + 1
        return (sum(count for count in by_instance.values() if count > 1), sum(count for count in by_cell.values() if count > 1))


    @staticmethod
    def _general_justification(text) -> str:
        """A zero-weight justification without the names that make it differ from defect to defect, so that equal
        reasons can be counted together. The full text of each defect stays in the Defect Universe Details."""
        if not text:
            return "NO JUSTIFICATION GIVEN"
        text = " ".join(str(text).split())
        text = re.sub(r"the same node \([^)]*\)", "the same node (<node>)", text)
        text = re.sub(r"through the ports \S+ and \S+ of \S+", "through the ports <port> and <port> of <cell>", text)
        text = re.sub(r"^(Component|Parameter) \S+ is ", r"\1 <name> is ", text)
        # Justifications written by the defect engine for collapsed shorts, parameters without a value and elements
        # that the tool does not support
        text = re.sub(r"collapsed into \S+?: the terminals \S+ are on the same pair of nodes as the terminals \S+",
                      "collapsed into <defect>: the terminals <pair> are on the same pair of nodes as the terminals <pair>", text)
        text = re.sub(r"^The typical value of parameter \S+ is ", "The typical value of parameter <name> is ", text)
        text = re.sub(r"^Instance of subcircuit \S+, which ", "Instance of subcircuit <cell>, which ", text)
        text = re.sub(r"the element type of \S+ from its name", "the element type of <name> from its name", text)
        text = re.sub(r"no defect is enumerated for \S+$", "no defect is enumerated for <name>", text)
        text = re.sub(r"^\S+ has (\d+) nodes, fewer ", r"<name> has \1 nodes, fewer ", text)
        text = re.sub(r"parameter not found for \S+:", "parameter not found for <name>:", text)
        text = re.sub(r"^\S+ component is excluded by ", "<master> component is excluded by ", text)
        return text


    def _group_by_justification(self, records: list) -> list:
        """[(justification, number of records, element types)] in order of first appearance."""
        groups = {}
        for record in records:
            key = self._general_justification(record.get("z_w_j"))
            count, categories = groups.get(key, (0, []))
            category = str(record.get("component_category") or "unknown")
            if category not in categories:
                categories.append(category)
            groups[key] = (count + 1, categories)
        return [(key, count, categories) for key, (count, categories) in groups.items()]


    # ------------------------------------------------------------------------------------------------------------------
    # Recommendations and permissions (Rule 3.7c)
    # ------------------------------------------------------------------------------------------------------------------

    def recommendation_status(self) -> dict:
        """
        For every recommendation and permission of Annex K: "exercised", "exercised in part" or "not exercised" in
        this run, decided from the manifest and from the universe and its records, never from a fixed list. Each
        entry below has its criterion next to it. A clause that the tool cannot exercise at all (it needs a layout,
        process corners, series merging, user-defined defects) is "not exercised" unconditionally. When the evidence
        is missing the answer is "not exercised": declaring one clause too many is the safe side of Rule 3.7c.
        "Exercised in part" is for a recommendation that the tool follows for some defects or elements only; the
        Summary then says for which (recommendation_notes).
        """
        return self._recommendations()[0]


    def recommendation_notes(self) -> dict:
        """{clause: text} for the clauses whose status needs a qualification: what was done in part, or to what a
        permission was applied."""
        return self._recommendations()[1]


    def _recommendations(self) -> tuple:
        infos = self._infos()
        records = [info["defect_record"] for info in infos]
        optimization = self._manifest.get("perform_optimization", {}) or {}
        collapse_enabled = bool(optimization.get("collapse", False))
        merge_enabled = bool(optimization.get("merge", False))
        notes = {}

        def of_type(defect_type):
            return [info for info in infos if info["defect_record"].get("type") == defect_type]
        shorts, opens, parametric = of_type(DefectType.SHORT), of_type(DefectType.OPEN), of_type(DefectType.PARAMETRIC)
        open_scopes = {self._open_scope(info) for info in opens}
        applied = self._applied_labels(infos)
        applied_codes = {(record.get("undetectability_reason"), record.get("reason_code")) for record in applied}
        series_short_labels = [record for record in applied if record.get("reason_code") == "SHORT_ONE_OF_N_SERIES"]

        # Two shorts with weight > 0 on the same pair of nodes give the same circuit. Inside one element the tool
        # collapses them when collapsing is on; across elements it does not.
        duplicates_in_element, duplicates_in_cell = self._duplicate_shorts(infos)

        def all_models(infos_of_kind, key, test):
            values = [info.get(key) for info in infos_of_kind if info.get(key) is not None]
            return bool(values) and all(test(float(value)) for value in values)
        gate_opens = [info for info in opens if info.get("r1") is not None]

        # 3.1n: parametric defects exist; in part when some elements with defects have none
        parametric_status = bool(parametric)
        without = self._elements_without_parametric()
        if parametric and without is not None and without[1]:
            parametric_status = "part"
            by_type = ", ".join(f"{category}: {count}" for category, count in without[1].items())
            notes["3.1n"] = (f"{sum(without[1].values())} of the {without[0]} elements with defects have no parametric defect "
                             f"({by_type}): see Section 4")

        # 3.1t: collapsing is on and the two terminal opens of some two-terminal element were collapsed into one
        def collapsed_terminal_opens(info):
            record = info["defect_record"]
            if record.get("component_category") not in ("resistor", "capacitor", "inductor", "diode"):
                return False
            if info.get("collapsed_from"):
                return True
            return self._open_scope(info) in (None, "terminal") and (record.get("collapsed") or 0) >= 2
        terminal_opens_collapsed = collapse_enabled and any(collapsed_terminal_opens(info) for info in opens)

        # 3.1x: merging is on and the tool merged something ('merged' of a record is the number of design-intent
        # elements merged into its element; the optimizer also reports them in the manifest)
        merged_instances = {str(record.get("instance_name")) for record in records if (record.get("merged") or 0) >= 2}
        merged_instances |= {str(name) for name in (self._manifest.get("merged_elements") or {})}
        merged = merge_enabled and bool(merged_instances)
        if merged:
            notes["3.1x"] = (f"{len(merged_instances)} element(s) of the universe stand for identical parallel elements that the "
                             f"tool merged; the number merged into each is in the key 'merged' of its records (Rule 3.1l)")

        # 3.1z: bulk opens left out by the manifest, or the bulk (substrate) opens of the single devices of an instance
        # with M >= 2 left out, only the open of the bulk of the whole instance being in the universe
        shared_instance_opens = [info for info in opens if self._open_scope(info) == "instance" and
                                 (info["defect_record"].get("component_category"), tuple(info.get("terminals") or ())) in
                                 (("mosfet", ("B",)), ("bjt", ("S",)))]
        bulk_opens_out = not self._manifest.get("include_bulk_opens", True)
        if bulk_opens_out:
            notes["3.1z"] = "every bulk and substrate open has weight 0 (manifest key include_bulk_opens is false)"
        elif shared_instance_opens:
            notes["3.1z"] = (f"{len(shared_instance_opens)} transistor instance(s) with M of 2 or more have one bulk or substrate "
                             f"open for the whole instance: the bulk opens of their single devices are left out")

        # 3.2p: collapsing is on and no two shorts of one element are left on the same pair of nodes. In part when
        # shorts of different elements join the same two nodes: those are not collapsed.
        same_topology = collapse_enabled and not duplicates_in_element
        # The count is made inside each subcircuit, where node names are comparable. A hierarchical DUT can also have
        # shorts of elements of different subcircuit instances on the same two nodes of the design: not counted here.
        cells = {str(info["defect_record"].get("instance_name")).split(".", 1)[0] for info in shorts}
        across_cells = (" (counted inside each subcircuit instance of the DUT; shorts of elements of different subcircuit "
                        "instances on the same two nodes are not counted and not collapsed either)") if len(cells) > 1 else ""
        if same_topology and duplicates_in_cell:
            same_topology = "part"
            notes["3.2p"] = (f"shorts on the same pair of nodes are collapsed inside one element only: {duplicates_in_cell} of "
                             f"the {len(shorts)} shorts of the universe join two nodes that the short of another element "
                             f"also joins, and are simulated and weighted as separate defects{across_cells}")
        elif same_topology and len(cells) > 1:
            # Nothing found inside the subcircuits, and nothing known across them: the safe statement is "in part"
            same_topology = "part"
            notes["3.2p"] = ("shorts on the same pair of nodes are collapsed inside one element only; inside each subcircuit "
                             "instance of the DUT no two shorts of different elements join the same two nodes, and shorts of "
                             "elements of different subcircuit instances are not compared")
        elif same_topology:
            notes["3.2p"] = ("shorts on the same pair of nodes are collapsed inside one element; no two shorts of different "
                             "elements of the universe join the same two nodes")

        exercised = {
            # --- 3.1 Universe ---
            "3.1n": parametric_status,                        # the universe has parametric defects (see above)
            "3.1o": False,                                    # no threshold for parasitic passives is applied
            "3.1p": False,                                    # needs a layout
            "3.1q": False,                                    # needs a layout
            "3.1r": False,                                    # no process monitor is classified
            # the Analyzer wrote the two flags in the Defect Universe Details (it reports it in analysis_info)
            "3.1s": bool(self._analysis_info.get("universe_details_annotated")),
            "3.1t": terminal_opens_collapsed,                 # opens of two-terminal elements collapsed (see above)
            "3.1u": "one_of_m" in open_scopes,                # the universe has opens of one of M parallel devices
            "3.1v": False,                                    # series elements are not identified
            "3.1w": False,                                    # trimming is not analysed
            "3.1x": merged,                                   # parallel elements merged by the tool (see above)
            "3.1y": False,                                    # series elements are not merged
            "3.1z": bulk_opens_out or bool(shared_instance_opens),        # bulk opens left out (see above)
            "3.1aa": False,                                   # no user-defined defect
            # --- 3.2 Models and injection ---
            "3.2m": all_models(shorts, "r", lambda r: r >= 100.0),        # resistance of every short model in use
            "3.2n": all_models([i for i in opens if i.get("r1") is None], "r", lambda r: r <= 1e9),   # open model
            # gate-open model that puts the gate midway between drain and source: equal resistors to the two
            "3.2o": bool(gate_opens) and all(float(i["r1"]) == float(i.get("r2", 0)) for i in gate_opens),
            "3.2p": same_topology,                            # same-topology shorts collapsed (see above)
            "3.2q": all_models(parametric, "df_pdk", lambda value: value == 2.0),   # DF_PDK of every parametric defect
            "3.2r": bool(parametric),                         # a MIN and a MAX defect model are generated
            "3.2s": {"one_of_m", "instance"} <= open_scopes,  # opens of one device and of the whole instance
            "3.2t": False,                                    # series elements are not identified
            "3.2u": False,                                    # no collapsing by equal behaviour beyond 3.1t and 3.2p
            # the three permissions below are exercised by a label that uses the matching reason
            "3.2v": (review.POTENTIALLY_UNDETECTABLE, "OPEN_ONE_OF_N_PARALLEL") in applied_codes,
            "3.2w": any(r.get("component_category") in ("resistor", "inductor", "capacitor") for r in series_short_labels),
            "3.2x": any(r.get("component_category") == "mosfet" for r in series_short_labels),
            "3.2y": False,                                    # both gate-open models are always simulated, also for M > 1
            # --- 3.3 Coverage ---
            "3.3i": True,                                     # the table has the combined coverage of shorts and opens
            "3.3j": False,                                    # one process corner only
            "3.3k": False,                                    # one process corner only
            "3.3l": bool(self._manifest.get("simulator_accuracy")),       # declared in the manifest
            # every unknown defect has the cause that the Analyzer determined
            "3.3m": all(record.get("unknown_cause") for record in records if str(record.get("detection_status")) == "unknown"),
            # a defect listed as undetectable without having been simulated
            "3.3n": any(str(record.get("detection_status")) == "unsimulated" for record in applied),
            # --- 3.5 Weights ---
            "3.5c": True,                                     # weights follow element type and size (section 3)
            "3.5d": False,                                    # needs a layout
            "3.5e": False,                                    # needs a layout
            "3.5f": False,                                    # needs a layout
            "3.5g": len({float(info["defect_record"].get("weight") or 0.0) for info in parametric}) <= 1,   # one weight
            # --- 3.6 Redundancy ---
            "3.6a": any(code == "YIELD_REDUNDANCY" for _, code in applied_codes),   # a label uses that reason
            # --- 3.7 Summary ---
            "3.7d": bool(self._manifest.get("test_description")),         # the manifest describes the tests
        }
        status = {clause: "exercised in part" if value == "part" else "exercised" if value else "not exercised"
                  for clause, value in exercised.items()}
        return status, {clause: note for clause, note in notes.items() if status[clause] != "not exercised"}


    # ------------------------------------------------------------------------------------------------------------------
    # Parts of the Summary
    # ------------------------------------------------------------------------------------------------------------------

    def _general_information(self, dut_name) -> str:
        out = ""
        info = self._analysis_info
        dut_text = ", ".join(dut_name) if isinstance(dut_name, (list, tuple)) else str(dut_name)
        # Rule 3.7a: which netlist and which test, by file name
        original = info.get("original_netlist_file") or info.get("netlist_file")
        if original:
            out += self._format_kv("Circuit Netlist", f"{Path(original).name} (DUT subcircuit: {dut_text})")
            used = info.get("netlist_file")
            if used and Path(used).name != Path(original).name:
                out += self._format_kv("Netlist Simulated", f"{Path(used).name}, written by the tool from the circuit netlist")
            if self._manifest.get("dut_instance"):
                out += self._format_kv("DUT Instance", self._manifest["dut_instance"])
        else:
            out += self._format_kv("Circuit Netlist", dut_text)
            out += self._format_kv("Testbench Name", f"tb_{dut_text}")
        out += self._format_kv("Netlist Origin", "Schematic (design-intent) netlist. The defect universe is not derived "
                                                 "from a layout: Rules 3.1c and 3.1d do not apply")
        if info.get("entry_point_file"):
            out += self._format_kv("Test Entry Point", Path(info["entry_point_file"]).name)

        # Test description details (Recommendation 3.7d)
        cmp_vars = self._manifest.get("cmp_vars", [])
        cmp_vars_str = ", ".join(cmp_vars) if cmp_vars else "None specified"
        tolerance = self._manifest.get("tolerance_limit", "N/A")
        out += self._format_kv("Test Description", self._manifest.get("test_description") or "Not given in the manifest (key test_description)")
        out += self._format_kv("Tested Variables", cmp_vars_str)
        test_limits = self._manifest.get("test_limits") or {}
        ignored_vars = info.get("ignored_vars") or []
        for var in cmp_vars:
            if var in ignored_vars:
                out += self._format_kv(f"Limit {var}", "NOT COMPARED: no value in the defect-free simulation")
            elif var in test_limits:
                lo = (test_limits[var] or {}).get("lower"); hi = (test_limits[var] or {}).get("upper")
                out += self._format_kv(f"Limit {var}", f"[{lo if lo is not None else '-inf'}, {hi if hi is not None else '+inf'}] (absolute)")
            else:
                out += self._format_kv(f"Limit {var}", f"golden ±{tolerance}%")
        for var in info.get("golden_outside_limits") or []:
            out += self._format_paragraph(f"WARNING: the defect-free circuit is outside the limits of {var}; every defect "
                                          f"then fails this test.", initial_indent="   ", subsequent_indent="   ")

        # Simulator settings (Recommendation 3.3l) and what the campaign recorded about itself
        out += self._format_kv("Simulator Accuracy", self._manifest.get("simulator_accuracy") or "Not declared in the manifest (key simulator_accuracy)")
        meta = info.get("campaign_meta") or {}
        version = str(meta.get("ngspice_version") or "")
        simulator = meta.get("simulator") or (version if version.lower().startswith("ngspice") else f"ngspice {version}" if version else None)
        if simulator:
            out += self._format_kv("Simulator", simulator)
        # The settings that the tool sends to the simulator for every simulation, as the campaign recorded them in
        # its signature (they bear on the accuracy of Recommendation 3.3l, whatever the manifest declares)
        commands = [str(command).split(": ", 1)[-1] for command in ((meta.get("signature_inputs") or {}).get("simulator_commands") or [])]
        if commands:
            out += self._format_kv("Simulator Settings", f"sent by the tool for every simulation: {'; '.join(commands)}. Every "
                                                         f"other setting is the simulator's default or comes from the entry point")
        # The time-out is a fact of each stored result (key timeout_s): a later pass of the campaign with a longer
        # time-out simulates again only the time-outs of the pass before, so the results of one campaign can have
        # different time-outs. Results that do not record theirs leave what the campaign recorded for its last run.
        result_timeouts = info.get("result_timeouts") or {}
        timeout = meta.get("timeout_s", meta.get("timeout"))
        # With a second pass, these are the results of the first entry point; those of the second are stated below
        two_passes = bool((info.get("second_pass") or {}).get("selected"))
        if len(result_timeouts) == 1:
            (seconds, count), = result_timeouts.items()
            out += self._format_kv("Simulation Time-out", f"{seconds} s for each defect {'of the first pass ' if two_passes else ''}({count} results)")
        elif result_timeouts:
            parts = ", ".join(f"{count} with {seconds} s" for seconds, count in
                              sorted(result_timeouts.items(), key=lambda item: float(item[0])))
            out += self._format_kv("Simulation Time-out", f"the results were obtained with different time-outs: {parts}. A "
                                   f"run of the campaign with a longer time-out simulates again only the defects that "
                                   f"timed out before; each result carries its own time-out (key timeout_s)")
        elif timeout is not None:
            out += self._format_kv("Simulation Time-out", f"{timeout} s, as recorded for the last run of the campaign (the "
                                   f"results do not record their own)")
        out += self._second_pass_information()

        process_model_info = self._manifest.get("process_model", {})
        if not process_model_info:
            out += self._format_kv("Process Model", "Unknown")
        else:
            pdk_name = process_model_info.get("pdk_name")
            corner = process_model_info.get("corner")
            out += self._format_kv("Process Model", f"{pdk_name} (Corner: {corner})")

            for key, value in process_model_info.items():
                if key in ["pdk_name", "corner"]:
                    continue

                formatted_key = key.replace("_", " ").title()
                if isinstance(value, list):
                    value_str = ", ".join(str(v) for v in value)
                else:
                    value_str = str(value)

                out += self._format_kv(formatted_key, value_str)
        return out


    def _circuitry_partition(self, dut_name) -> str:
        dut_text = ", ".join(dut_name) if isinstance(dut_name, (list, tuple)) else str(dut_name)
        out = self._format_kv("Application Circuitry", dut_text)

        # Rule 3.7b: the unused circuitry is stated, also when there is none
        unused = [item for item in (self._manifest.get("unused_circuitry") or []) if isinstance(item, dict) and item.get("name")]
        if unused:
            out += "   - Unused Circuitry:\n"
            for item in unused:
                out += self._format_kv(item["name"], item.get("rationale") or "No rationale given", indent=9, key_width=18)
        else:
            out += self._format_kv("Unused Circuitry", "None declared in the manifest (key unused_circuitry)")

        excluded_target = self._manifest.get("excluded_target", {})
        if excluded_target:
            categories = [
                ("contents", "Component Masters"),
                ("components", "Components"),
                ("parameters", "Parameters")
            ]

            target_lines = ""
            for key, label in categories:
                items = excluded_target.get(key, [])
                # Filter out invalid, empty, or None entries
                valid_items = [
                    item for item in items
                    if isinstance(item, dict) and item.get("name")
                ]

                if valid_items:
                    target_lines += f"      - {label}:\n"
                    for item in valid_items:
                        name = item.get("name")
                        reason = item.get("exclusion_reason") or "No reason specified"
                        target_lines += self._format_kv(name, reason, indent=9, key_width=18)

            # Print header only if at least one valid excluded target exists
            if target_lines:
                out += "   - Excluded Target:\n" + target_lines

        # Elements of the netlist that carry no defect at all (No_2427_defect in the Defect Universe Details, Rule
        # 3.1f), each group with its rationale
        records = self._detail_records()
        if records is not None:
            excluded = [record for record in records if record.get("No_2427_defect")]
            if excluded:
                out += "   - Elements without defects (No_2427_defect):\n"
                for rationale, count, categories in self._group_by_justification(excluded):
                    out += self._format_item(f"{count} element(s) [{', '.join(categories)}]: {rationale}")
            else:
                out += self._format_kv("Elements without defects", "None (no element is marked No_2427_defect)")

        # What the defect universe does not cover, as reported by the defect engine: elements of a type that the tool
        # cannot handle, and instances whose multiplier is not a whole number of devices
        info = self._analysis_info
        element_file = Path(info["element_list_file"]).name if info.get("element_list_file") else "the element list"
        if info.get("unsupported_elements") is not None:
            unsupported = list(info["unsupported_elements"])
            if unsupported:
                sample = ", ".join(str(name) for name in unsupported[:5]) + (", ..." if len(unsupported) > 5 else "")
                out += self._format_kv("Unsupported Elements", f"{len(unsupported)} element(s) of a kind that the tool cannot "
                                       f"handle ({sample}): none of their defects is in the defect universe, so the "
                                       f"coverage stated here does not cover them. They are marked No_2427_defect above and "
                                       f"'supported': false in {element_file}")
            else:
                out += self._format_kv("Unsupported Elements", "None: the tool enumerates the defects of every element of "
                                                               "the DUT that is not excluded above")
        if info.get("unresolved_multipliers") is not None:
            unresolved = list(info["unresolved_multipliers"])
            if unresolved:
                sample = ", ".join(str(name) for name in unresolved[:5]) + (", ..." if len(unresolved) > 5 else "")
                out += self._format_kv("Unresolved Multipliers", f"{len(unresolved)} instance(s) with a multiplier M that is not "
                                       f"a whole number of devices ({sample}): their opens disconnect the whole instance, "
                                       f"no open of a single device is enumerated, and their weights use the integer part "
                                       f"of M (key 'note' of their records)")
            else:
                out += self._format_kv("Unresolved Multipliers", "None: every multiplier M is a whole number of devices")
        return out


    def _weighting_and_sampling(self, m_all: dict) -> str:
        out = self._format_kv("Weighting Method", "Based on circuit element type and or model name")
        # Rule 3.5b: the expressions in use, for the element types that this DUT has
        out += "   - Weight expressions (Rule 3.5b):\n"
        categories = self._element_categories()
        collapse_enabled = bool((self._manifest.get("perform_optimization", {}) or {}).get("collapse", False))
        for element, when, expression in WEIGHT_EXPRESSIONS:
            if when == "multiplier":
                if not self._has_multipliers():
                    expression = "every element with defects has M = 1: no weight is multiplied"
            elif when == "collapse":
                if not collapse_enabled:
                    expression = "no defect is collapsed (manifest key perform_optimization.collapse is false)"
            elif when != "always" and not categories & set(when):
                continue
            out += self._format_item(f"{element}: {expression}")
        out += self._format_kv("Parametric Weight", "Uniform weight = 1.0")
        # Rule 3.3g: when only a part of the universe was simulated, the Summary says so and what it does to the
        # stated coverage. Two cases can be seen from here: defects of the universe without a simulation, and a
        # universe given to this Summary that is smaller than the Defect Universe Details.
        records = self._detail_records()
        left_out, left_out_weight = 0, 0.0
        if records is not None:
            weighted = [float(record.get("weight") or 0.0) for record in records
                        if "defect_id" in record and not record.get("No_2427_defect") and float(record.get("weight") or 0.0) > 0.0]
            left_out = len(weighted) - m_all["count_total"]
            left_out_weight = sum(weighted) - m_all["total_weight"]
        if left_out > 0:
            share = 100.0 * left_out_weight / (left_out_weight + m_all["total_weight"]) if left_out_weight > 0 else 0.0
            out += self._format_kv("Sampling Method", f"SUBSET: this Summary covers {m_all['count_total']} of the "
                                   f"{m_all['count_total'] + left_out} defects with weight > 0 of the Defect Universe Details. "
                                   f"The other {left_out} ({share:.2f}% of the total weight) were left out by whoever "
                                   f"ran the campaign: the method of selection and its effect on the precision of the "
                                   f"stated coverage are not known to the tool and have to be stated with this Summary")
        elif m_all["count_unsimulated"] == 0:
            out += self._format_kv("Sampling Method", "Complete universe simulation (No sampling applied)")
        else:
            out += self._format_kv("Sampling Method", f"No sampling was applied, but {m_all['count_unsimulated']} defect(s) with "
                                   f"weight > 0 ({m_all['unsimulated_pct']:.2f}% of the total weight) have no simulation. "
                                   f"They count as not detected, so each stated coverage is a lower bound: the true value "
                                   f"is at most the stated one plus the unsimulated percentage of its column")

        # Rule 3.1m: why defects have weight 0
        out += "   - Zero-weight defects and their justification (Rule 3.1m):\n"
        if records is None:
            out += self._format_paragraph("The justification of each zero-weight defect is in its record of the Defect Universe "
                                          "Details (defect_universe_details.json, key z_w_j).",
                                          initial_indent="      ", subsequent_indent="      ")
            return out
        zero = [record for record in records if "defect_id" in record and not record.get("No_2427_defect")
                and float(record.get("weight") or 0.0) == 0.0]
        if not zero:
            out += "      None: every defect of the universe has weight > 0\n"
            return out
        for justification, count, categories in self._group_by_justification(zero):
            out += self._format_item(f"{count} defect(s) [{', '.join(categories)}]: {justification}")
        out += self._format_paragraph("Names of nodes, ports, cells, defects and terminal pairs are replaced by <...>; the text "
                                      "for each defect is in the Defect Universe Details (key z_w_j).",
                                      initial_indent="      ", subsequent_indent="      ")
        return out


    def _defect_models(self, infos: list) -> str:
        out = ""

        def values(infos_of_kind, key, default=None):
            found = sorted({float(info.get(key, default)) for info in infos_of_kind if info.get(key, default) is not None})
            return found

        shorts = [info for info in infos if info["defect_record"].get("type") == DefectType.SHORT]
        opens = [info for info in infos if info["defect_record"].get("type") == DefectType.OPEN and info.get("r1") is None]
        gate_opens = [info for info in infos if info.get("r1") is not None]
        parametric = [info for info in infos if info["defect_record"].get("type") == DefectType.PARAMETRIC]

        # Rule 3.2i: resistance and series inductance of the short model
        if shorts:
            r = " / ".join(self._eng(value, "Ohm") for value in values(shorts, "r"))
            l = " / ".join(self._eng(value, "H") for value in values(shorts, "l", 0.0))
            out += self._format_kv("Short Model", f"R = {r} in series with L = {l} (short_model: a resistor between the two nodes)")
        else:
            out += self._format_kv("Short Model", "No short defect in the universe")
        # Rule 3.2j: parameters of the open model and topology of the gate-open model
        if opens:
            r = " / ".join(self._eng(value, "Ohm") for value in values(opens, "r"))
            c = " / ".join(self._eng(value, "F") for value in values(opens, "c", 0.0))
            out += self._format_kv("Open Model", f"R = {r} in parallel with C = {c} (open_model: a resistor in series with the opened terminal)")
        else:
            out += self._format_kv("Open Model", "No open defect in the universe")
        if gate_opens:
            r1, r2, r3 = (" / ".join(self._eng(value, "Ohm") for value in values(gate_opens, key)) for key in ("r1", "r2", "r3"))
            out += self._format_kv("Open Gate Model", f"3-terminal resistive divider (K = 0.5): the gate is disconnected from its "
                                   f"node and tied to an internal node n through {r3}; n is tied to the drain through {r1} "
                                   f"and to the source through {r2} (open_gate_model, second model of every MOS gate open)")
        else:
            out += self._format_kv("Open Gate Model", "No MOS gate open in the universe")

        # Rule 3.2k: DF_PDK and the parameters that the parametric defects change
        if parametric:
            out += self._parametric_models(parametric)
        else:
            out += self._format_kv("Parametric Model", "No parametric defect in the universe")
        # Recommendation 3.1n asks for parametric defects in each element: the elements that have none are stated
        without = self._elements_without_parametric()
        if without is not None and (parametric or without[1]):
            total, missing = without
            if missing:
                by_type = ", ".join(f"{category}: {count}" for category, count in missing.items())
                out += self._format_kv("Without Parametric", f"{sum(missing.values())} of the {total} elements with defects have "
                                       f"no parametric defect ({by_type}): none of the parameters that the tool deviates for "
                                       f"their element type is a number on their instance line (e.g. it is set in the device "
                                       f"model). Recommendation 3.1n is followed for the other elements only")
            else:
                out += self._format_kv("Without Parametric", f"None: each of the {total} elements with defects has its two "
                                                             f"parametric defects")
        return out


    def _parametric_models(self, parametric: list) -> str:
        """DF_PDK, the principal quantity of each element type with the instance parameter through which it is
        deviated, and the PDK corners with their origin (Rule 3.2k). The corners come from the defect engine
        (analysis_info["parametric_setup"], i.e. DefectEngine.get_parametric_setup()); without it they are computed
        back from the values that the defects carry."""
        out = ""
        setup = self._analysis_info.get("parametric_setup") or {}
        corners = setup.get("corners") or {}
        found_df = sorted({float(info["df_pdk"]) for info in parametric if info.get("df_pdk") is not None})
        df_values = found_df or ([float(setup["df_pdk"])] if setup.get("df_pdk") is not None else [])
        df_pdk = " / ".join(f"{value:g}" for value in df_values) or "not available"
        out += self._format_kv("Parametric Model", f"DF_PDK = {df_pdk}; one MIN and one MAX defect for each element that "
                               f"has parametric defects (Recommendations 3.1n, 3.2r), which move its principal quantity "
                               f"below and above typical. MAX: typical + DF_PDK x (corner on that side - typical), Rule 3.2d; MIN: "
                               f"typical - DF_PDK x (typical - corner on that side), but not below that corner / DF_PDK, "
                               f"Rule 3.2e")

        source_words = {"assumed": "assumed by the tool", "manifest": "manifest key pdk_corners"}

        def corner_text(key: str):
            corner = corners.get(key)
            if not corner:
                return None
            return (f"corners {corner['low'] * 100:+g}% / {corner['high'] * 100:+g}% from typical "
                    f"({source_words.get(str(corner.get('source')), str(corner.get('source')))})")

        # What the defects of the universe change, by element type
        by_category = {}
        for info in parametric:
            category = str(info["defect_record"].get("component_category"))
            entry = by_category.setdefault(category, {"quantities": set(), "names": set(), "deviations": {}, "sources": set()})
            if info.get("principal_quantity"):
                entry["quantities"].add(str(info["principal_quantity"]))
            if info.get("corner_source"):
                entry["sources"].add(str(info["corner_source"]))
            for name, typical, corner in self._parameters(info):
                entry["names"].add(str(name).lower())
                try:
                    deviation = round((float(corner) - float(typical)) / abs(float(typical)) * 100.0, 2)
                    entry["deviations"].setdefault(str(name).lower(), set()).add(deviation)
                except (TypeError, ValueError, ZeroDivisionError):
                    pass

        out += "   - Principal quantity of each element type, PDK corners:\n"
        sources = set()
        for category, entry in sorted(by_category.items()):
            names = sorted(entry["names"])
            single = [quantity for quantity in entry["quantities"] if f"{category}.{quantity}" in corners]
            if len(entry["quantities"]) == 1 and single:
                # One principal quantity, deviated through one instance parameter
                quantity = single[0]
                through = ", ".join(names)
                text = f"{category}: {QUANTITY_NAMES.get(quantity, quantity)}, deviated through the instance parameter {through}"
                if quantity == "w_over_l":
                    text += " with L as it is"
                text += f"; {corner_text(f'{category}.{quantity}')}"
                sources.add(str(corners[f"{category}.{quantity}"].get("source")))
                out += self._format_item(text)
            elif corners and names and all(f"{category}.{name}" in corners for name in names):
                # Several principal parameters, each with its corners, moved together
                parts = "; ".join(f"{name}: {corner_text(f'{category}.{name}')}" for name in names)
                sources.update(str(corners[f"{category}.{name}"].get("source")) for name in names)
                out += self._format_item(f"{category}: the instance parameters {', '.join(names)}, moved together, each in the "
                                         f"direction that lowers (MIN) or raises (MAX) the current of the transistor. {parts}")
            else:
                # No corner table from the defect engine: the deviations of the corner values that the defects carry
                parts = "; ".join(f"{name}: corners at " + (", ".join(f"{deviation:+g}%" for deviation in sorted(entry["deviations"].get(name, ()))) or "not available")
                                  for name in names)
                sources.update(entry["sources"])
                out += self._format_item(f"{category}: {parts}")

        # Where the corners come from (no PDK corner file is read)
        sources.discard("None")
        if sources == {"assumed"}:
            source_text = ("All assumed by the tool, the same on both sides of typical: 27.5% for the W/L of a MOSFET, 25% for "
                           "the other quantities. No PDK corner file is read; the manifest can give them (key pdk_corners)")
        elif sources == {"manifest"}:
            source_text = "All given by the manifest (key pdk_corners)"
        elif sources:
            source_text = ("Given by the manifest (key pdk_corners) where marked so above; the others are assumed by the tool "
                           "(27.5% for the W/L of a MOSFET, 25% for the other quantities)")
        elif self._manifest.get("pdk_corners"):
            source_text = "The manifest gives PDK corners (key pdk_corners); corners not given there are assumed defaults of the tool"
        else:
            source_text = "The corner deviations are assumed defaults of the tool; PDK corners are not read"
        out += self._format_kv("PDK Corner Source", source_text)
        return out


    def _second_pass_information(self) -> str:
        """The second pass of the campaign, when the manifest declares one (second_pass.py): which defects take their
        status from a simulation with another entry point, why, in what the two entry points differ and what changed.
        The simulator settings bear on the reported coverage (Recommendation 3.3l), so the Summary states both sets."""
        second = self._analysis_info.get("second_pass")
        if not second:
            return ""
        out = ""
        first_name = Path(self._analysis_info.get("entry_point_file") or "first entry point").name
        second_name = Path(second.get("entry_point_file") or "second entry point").name
        selected = second.get("selected") or 0
        if not selected:
            out += self._format_kv("Second Pass", f"declared in the manifest (key second_pass, entry point {second_name}); it "
                                   f"selected no defect: every status comes from the simulations with {first_name}")
            return out
        simulated = sum(1 for info in self._infos() if info["defect_record"].get("simulation_pass"))
        out += self._format_kv("Second Pass", f"{selected} of the {simulated} simulated defects take their status from a second "
                               f"simulation of the same test with the entry point {second_name} (manifest key second_pass), "
                               f"compared with the defect-free simulation of that entry point; the others from {first_name}. "
                               f"In defect_coverage_details.json: simulation_pass, second_pass_reason, first_pass_status")
        out += self._format_kv("Second Pass Reason", f"{second.get('reason')} (statement of the manifest)")
        # Why each defect was selected
        by_reason = second.get("by_reason") or {}
        models = {reason.split(":", 1)[1]: count for reason, count in by_reason.items() if reason.startswith("model:")}
        causes = {reason.split(":", 1)[1]: count for reason, count in by_reason.items() if reason.startswith("unknown:")}
        parts = []
        if models:
            parts.append(f"{sum(models.values())} by defect model ({', '.join(f'{name}: {count}' for name, count in sorted(models.items()))})")
        if causes:
            parts.append(f"{sum(causes.values())} because their first simulation gave no result "
                         f"({', '.join(f'cause {name}: {count}' for name, count in sorted(causes.items()))})")
        out += self._format_kv("Second Pass Selection", "; ".join(parts))
        # What "other settings" means, read from the two files
        differences = second.get("differences") or {}

        def listed(lines):
            shown = "; ".join(f'"{line}"' for line in lines[:12])
            return shown + (f"; and {len(lines) - 12} more" if len(lines) > 12 else "")

        only_first, only_second = differences.get("only_first") or [], differences.get("only_second") or []
        text = []
        if only_first:
            text.append(f"only in {first_name}: {listed(only_first)}")
        if only_second:
            text.append(f"only in {second_name}: {listed(only_second)}")
        out += self._format_kv("Entry Point Difference", (". ".join(text) + ". Comments apart, every other statement of the two "
                                                          "files is the same") if text else
                               "none: comments apart, the two entry points hold the same statements")
        # What the second pass changed
        transitions = second.get("transitions") or {}
        parts = []
        by_model = transitions.get("model") or {}
        if by_model:
            changed = {key: count for key, count in by_model.items()
                       if key.split(" -> ")[0].split(" (")[0] != key.split(" -> ")[1]}
            kept = sum(by_model.values()) - sum(changed.values())
            text = f"selected by defect model: {kept} have the status of the first pass, {sum(changed.values())} another one"
            if changed:
                text += f" ({', '.join(f'{key}: {count}' for key, count in sorted(changed.items()))})"
            parts.append(text)
        by_unknown = transitions.get("unknown") or {}
        if by_unknown:
            finals = {}
            for key, count in by_unknown.items():
                final = key.split(" -> ")[1]
                finals[final] = finals.get(final, 0) + count
            parts.append(f"without a result in the first pass: {', '.join(f'{count} {final}' for final, count in sorted(finals.items()))}")
        if parts:
            out += self._format_kv("Second Pass Outcome", "; ".join(parts))
        # Simulator and time-out of the second pass
        meta = second.get("campaign_meta") or {}
        timeouts = second.get("result_timeouts") or {}
        text = []
        if meta.get("ngspice_version"):
            version = str(meta["ngspice_version"])
            text.append(version if version.lower().startswith("ngspice") else f"ngspice {version}")
        if timeouts:
            text.append("time-out " + ", ".join(f"{seconds} s ({count} results)" for seconds, count in
                                                sorted(timeouts.items(), key=lambda item: float(item[0]))))
        golden = meta.get("golden") or {}
        if golden.get("duration_s") is not None:
            text.append(f"defect-free simulation completed in {golden['duration_s']} s")
        if text:
            out += self._format_kv("Second Pass Simulator", "; ".join(text))
        for var in second.get("golden_outside_limits") or []:
            out += self._format_paragraph(f"WARNING: with the second entry point the defect-free circuit is outside the limits "
                                          f"of {var}; every defect of the second pass then fails this test.",
                                          initial_indent="   ", subsequent_indent="   ")
        return out

    def _coverage_notes(self, infos: list) -> str:
        """What follows the coverage table: causes of the unknown defects (Recommendation 3.3m) and the defects listed
        as potentially or structurally undetectable with their reasons and who gave them (Rules 3.4a, 3.4d, 3.4e)."""
        out = ""
        records = [info["defect_record"] for info in infos if float(info["defect_record"].get("weight") or 0.0) > 0.0]

        unknown = [record for record in records if str(record.get("detection_status")) == "unknown"]
        out += "   - Unknown defects by cause (Recommendation 3.3m):\n"
        if not unknown:
            out += "      None: no defect has status unknown\n"
        else:
            for cause, meaning in (("simulator", "the simulator gave up: convergence, time step or singular matrix"),
                                   ("computer", "time-out, or job ended without a result"),
                                   ("test", "simulation completed, a measurement gave no value"),
                                   (None, "cause not determined")):
                group = [record for record in unknown if record.get("unknown_cause") == cause]
                if group:
                    weight = sum(float(record.get("weight") or 0.0) for record in group)
                    out += self._format_item(f"{cause or 'not stated'}: {len(group)} defect(s), weight {weight:.2f}. {meaning[0].upper()}{meaning[1:]}")

        applied = [record for record in records if self._is_listed_undetectable(record)]
        out += "   - Potentially/structurally undetectable (Rules 3.4d, e):\n"
        if not applied:
            out += self._format_paragraph("None listed: the detectable defect coverage equals the defect coverage.",
                                          initial_indent="      ", subsequent_indent="      ")
        else:
            groups = {}
            for record in applied:
                groups.setdefault((record.get("undetectability_reason"), record.get("reason_code")), []).append(record)
            for (category, code), group in groups.items():
                weight = sum(float(record.get("weight") or 0.0) for record in group)
                reason = review.REASON_CODES.get(category, {}).get(code, {}).get("text", "reason not in the lists")
                engineer = sum(1 for record in group if record.get("label_source") != "llm")
                confirmed = sum(1 for record in group if record.get("llm_review_status") == "confirmed")
                unreviewed = sum(1 for record in group if record.get("llm_review_status") == "accepted_without_review")
                out += self._format_item(f"{category}, {code}: {len(group)} defect(s), weight {weight:.2f}. Reason: {reason}. "
                                         f"Label by an engineer: {engineer}; proposed by an LLM and confirmed by a reviewer: "
                                         f"{confirmed}; proposed by an LLM and applied without review: {unreviewed}")
            out += self._format_paragraph("The reason code and the explanation of each defect are in defect_coverage_details.json "
                                          "and in the Defect Universe Details.", initial_indent="      ", subsequent_indent="      ")
            by_id_only = self._analysis_info.get("labels_by_id_only_applied") or 0
            if by_id_only:
                out += self._format_paragraph(f"{by_id_only} of the labels by an engineer applied here identify their defect by "
                                              f"its id only (no instance_name in the triage file): the tool could not check "
                                              f"that they were written for the defects that have those ids in this universe.",
                                              initial_indent="      ", subsequent_indent="      ")

        # LLM proposals: waiting, or applied on the manifest switch
        pending = [record for record in records if record.get("pending_llm_proposal")]
        review_file = Path(self._analysis_info.get("review_file") or review.REVIEW_FILE_NAME).name
        out += "   - LLM proposals awaiting review:\n"
        if pending:
            weight = sum(float(record.get("weight") or 0.0) for record in pending)
            out += self._format_paragraph(f"{len(pending)} defect(s), weight {weight:.2f}, listed in {review_file}. Until a person "
                                          f"confirms them they count as detectable: they stay in the detectable defect coverage "
                                          f"and are not flagged in the Defect Universe Details.",
                                          initial_indent="      ", subsequent_indent="      ")
        else:
            out += "      None\n"
        rejected = [record for record in records if record.get("llm_review_status") == "rejected"]
        if rejected:
            out += self._format_paragraph(f"{len(rejected)} proposal(s) of the LLM were rejected in the review: those defects "
                                          f"stay detectable.", initial_indent="      ", subsequent_indent="      ")
        accepted = [record for record in records if record.get("llm_review_status") == "accepted_without_review"]
        if self._manifest.get("accept_unreviewed_llm_classification") or self._analysis_info.get("accept_unreviewed_llm_classification") or accepted:
            weight = sum(float(record.get("weight") or 0.0) for record in accepted)
            out += self._format_paragraph(f"NOTICE: accept_unreviewed_llm_classification is ON. {len(accepted)} defect(s), weight "
                                          f"{weight:.2f}, carry a potentially or structurally undetectable label on the proposal "
                                          f"of an LLM that NO person has reviewed, and are excluded from the detectable defect "
                                          f"coverage.", initial_indent="   ", subsequent_indent="   ")
        discarded = [record for record in records if record.get("label_status") in ("rejected_by_tool", "not_applied", "stale")]
        if discarded:
            out += "   - Labels not applied:\n"
            out += self._format_paragraph(f"{len(discarded)} triage file(s) were discarded by the tool (contradiction with the defect "
                                          f"or its status, missing reason or explanation, or written for another defect): see "
                                          f"label_note in defect_coverage_details.json.",
                                          initial_indent="      ", subsequent_indent="      ")
        return out


    def build_coverage_report(self):
        print("[CoverageReportBuilder::build_coverage_report] Generating coverage report...")
        coverage_report = self._format_banner("IEEE Std 2427™-2025 DEFECT COVERAGE SUMMARY")
        infos = self._infos()

        # =====================================================================
        # 1. GENERAL INFORMATION
        # =====================================================================
        coverage_report += self._format_section_header("1. GENERAL INFORMATION")
        dut_name = self._manifest.get("dut", "Unknown")
        coverage_report += self._general_information(dut_name)
        coverage_report += "\n\n\n"

        # =====================================================================
        # 2. CIRCUITRY PARTITION AND EXCLUSIONS
        # =====================================================================
        coverage_report += self._format_section_header("2. CIRCUITRY PARTITION AND EXCLUSIONS")
        coverage_report += self._circuitry_partition(dut_name)
        coverage_report += "\n\n\n"

        shorts = []
        opens = []
        parametric = []
        for defect in self._defect_universe:
            d_type = defect.get_record().get_info().get("type")
            if d_type == DefectType.OPEN:
                opens.append(defect)
            elif d_type == DefectType.SHORT:
                shorts.append(defect)
            elif d_type == DefectType.PARAMETRIC:
                parametric.append(defect)

        combined_hard = shorts + opens

        # Compute metrics for each category
        m_shorts = self._compute_metrics(shorts)
        m_opens = self._compute_metrics(opens)
        m_hard = self._compute_metrics(combined_hard)
        m_param = self._compute_metrics(parametric)
        m_all = self._compute_metrics(combined_hard + parametric)

        # =====================================================================
        # 3. WEIGHTING AND SAMPLING METHODOLOGY
        # =====================================================================
        coverage_report += self._format_section_header("3. WEIGHTING AND SAMPLING METHODOLOGY")
        coverage_report += self._weighting_and_sampling(m_all)
        coverage_report += "\n\n\n"

        # =====================================================================
        # 4. DEFECT MODELS AND PARAMETERS
        # =====================================================================
        coverage_report += self._format_section_header("4. DEFECT MODELS AND PARAMETERS")
        coverage_report += self._defect_models(infos)
        coverage_report += "\n\n\n"

        # =====================================================================
        # 5. COVERAGE RESULTS
        # =====================================================================
        coverage_report += self._format_section_header("5. COVERAGE RESULTS")
        corner_label = self._manifest.get("process_model", {}).get("corner", "Typical")
        coverage_report += self._format_kv("Process Corner Evaluated", corner_label)
        coverage_report += "\n"

        # Pre-format counts to avoid nested f-string syntax errors
        shorts_counts = f"{m_shorts['count_detected']}/{m_shorts['count_total']}"
        opens_counts = f"{m_opens['count_detected']}/{m_opens['count_total']}"
        hard_counts = f"{m_hard['count_detected']}/{m_hard['count_total']}"
        param_counts = f"{m_param['count_detected']}/{m_param['count_total']}"

        # Full-width (65 chars) Summary Table: 1+22+1+9+1+9+1+10+1+9+1 = 65
        table_sep = "+" + "-" * 22 + "+" + "-" * 9 + "+" + "-" * 9 + "+" + "-" * 10 + "+" + "-" * 9 + "+\n"
        coverage_report += table_sep
        coverage_report += f"| {'Metric':<20} | {'Shorts':>7} | {'Opens':>7} | {'CombHard':>8} | {'Param.':>7} |\n"
        coverage_report += table_sep
        coverage_report += (
            f"| {'Defect Coverage':<20} | "
            f"{m_shorts['defect_coverage']:6.2f}% | "
            f"{m_opens['defect_coverage']:6.2f}% | "
            f"{m_hard['defect_coverage']:7.2f}% | "
            f"{m_param['defect_coverage']:6.2f}% |\n"
        )
        coverage_report += (
            f"| {'Detectable Coverage':<20} | "
            f"{m_shorts['detectable_coverage']:6.2f}% | "
            f"{m_opens['detectable_coverage']:6.2f}% | "
            f"{m_hard['detectable_coverage']:7.2f}% | "
            f"{m_param['detectable_coverage']:6.2f}% |\n"
        )
        coverage_report += (
            f"| {'Unknown Status':<20} | "
            f"{m_shorts['unknown_pct']:6.2f}% | "
            f"{m_opens['unknown_pct']:6.2f}% | "
            f"{m_hard['unknown_pct']:7.2f}% | "
            f"{m_param['unknown_pct']:6.2f}% |\n"
        )
        coverage_report += (
            f"| {'Undetected Status':<20} | "
            f"{m_shorts['undetected_pct']:6.2f}% | "
            f"{m_opens['undetected_pct']:6.2f}% | "
            f"{m_hard['undetected_pct']:7.2f}% | "
            f"{m_param['undetected_pct']:6.2f}% |\n"
        )
        # Rules 3.3b, 3.3d: defects with weight > 0 and no simulation are neither detected, nor undetected, nor
        # unknown. The line appears only when there are any; with it the four percentages of a column add up to 100 %.
        if m_all["count_unsimulated"] > 0:
            coverage_report += (
                f"| {'Unsimulated':<20} | "
                f"{m_shorts['unsimulated_pct']:6.2f}% | "
                f"{m_opens['unsimulated_pct']:6.2f}% | "
                f"{m_hard['unsimulated_pct']:7.2f}% | "
                f"{m_param['unsimulated_pct']:6.2f}% |\n"
            )
        coverage_report += table_sep
        coverage_report += (
            f"| {'Active (Det/Tot)':<20} | "
            f"{shorts_counts:>7} | "
            f"{opens_counts:>7} | "
            f"{hard_counts:>8} | "
            f"{param_counts:>7} |\n"
        )
        coverage_report += (
            f"| {'Total Weight':<20} | "
            f"{self._fit(m_shorts['total_weight'], 7)} | "
            f"{self._fit(m_opens['total_weight'], 7)} | "
            f"{self._fit(m_hard['total_weight'], 8)} | "
            f"{self._fit(m_param['total_weight'], 7)} |\n"
        )
        coverage_report += (
            f"| {'Detectable Weight':<20} | "
            f"{self._fit(m_shorts['detectable_weight'], 7)} | "
            f"{self._fit(m_opens['detectable_weight'], 7)} | "
            f"{self._fit(m_hard['detectable_weight'], 8)} | "
            f"{self._fit(m_param['detectable_weight'], 7)} |\n"
        )
        coverage_report += table_sep + "\n"

        coverage_report += self._format_paragraph(
            "Defect Coverage is the share of the total weight that belongs to detected defects; with Unknown, "
            "Undetected and, when present, Unsimulated, each column adds up to 100%.", initial_indent="   ", subsequent_indent="   ") + "\n"
        coverage_report += self._coverage_notes(infos) + "\n"

        note_text = (
            "NOTE: The status of every defect, the cause of each unknown status and the reason of each "
            "potentially or structurally undetectable defect (Rules 3.4d & 3.4e) are in "
            "defect_coverage_details.json (referenced in Section 7 pursuant to Rule 3.3f). The justification of "
            "each zero-weight defect (Rule 3.1m) is summarised in Section 3 and given per defect in the Defect "
            "Universe Details (defect_universe_details.json, key z_w_j)."
        )
        coverage_report += self._format_paragraph(note_text, initial_indent="   ", subsequent_indent="         ") + "\n\n\n"

        # =====================================================================
        # 6. RECOMMENDATIONS AND PERMISSIONS OF THE STANDARD
        # =====================================================================
        # The Summary reports what was done and what was not (Rule 3.7c): it makes no statement of conformity.
        coverage_report += self._format_section_header("6. RECOMMENDATIONS AND PERMISSIONS OF THE STANDARD")
        coverage_report += self._format_kv("Standard", "IEEE Std 2427™-2025 (Standard for Analog Defect Modeling and Coverage)")
        coverage_report += "\n"

        # Clauses not exercised in this run, computed from the manifest, the universe and the results (Rule 3.7c)
        status, notes = self._recommendations()
        not_exercised_clauses = [f"{clause})" for clause, value in status.items() if value == "not exercised"]
        exercised_clauses = [f"{clause})" for clause, value in status.items() if value == "exercised"]
        partial_clauses = [f"{clause})" for clause, value in status.items() if value == "exercised in part"]

        def sort_key(clause_str):
            parts = clause_str.rstrip(")").split(".")
            sec = int(parts[0])
            m = re.match(r"(\d+)([a-z]+)", parts[1])
            subsec = int(m.group(1))
            letter = m.group(2)
            return (sec, subsec, len(letter), letter)

        sorted_clauses = sorted(set(not_exercised_clauses), key=sort_key)
        not_exercised_str = ", ".join(sorted_clauses)

        coverage_report += self._format_paragraph(
            "- IEEE Std 2427™-2025 recommendations and permissions not exercised for this Summary:",
            initial_indent="   ",
            subsequent_indent="     "
        )
        coverage_report += self._format_paragraph(not_exercised_str or "None", initial_indent="     ", subsequent_indent="     ") + "\n"
        coverage_report += self._format_paragraph(
            "- Recommendations and permissions exercised (decided from the manifest, the defect universe and the results of this run):",
            initial_indent="   ",
            subsequent_indent="     "
        )
        coverage_report += self._format_paragraph(", ".join(sorted(set(exercised_clauses), key=sort_key)) or "None",
                                                  initial_indent="     ", subsequent_indent="     ") + "\n"
        # A recommendation followed for some defects or elements only is neither of the two: it is listed apart, with
        # what was done and what was not
        coverage_report += self._format_paragraph(
            "- Recommendations and permissions exercised in part (see the notes):",
            initial_indent="   ",
            subsequent_indent="     "
        )
        coverage_report += self._format_paragraph(", ".join(sorted(set(partial_clauses), key=sort_key)) or "None",
                                                  initial_indent="     ", subsequent_indent="     ") + "\n"
        coverage_report += "   - Notes on the clauses above:\n"
        if notes:
            for clause in sorted(notes, key=lambda c: sort_key(f"{c})")):
                coverage_report += self._format_item(f"{clause}) {notes[clause]}")
        else:
            coverage_report += "      None\n"
        coverage_report += "\n"

        # Limits of this run that the user declares (manifest key known_limitations)
        known_limitations = []
        for item in self._manifest.get("known_limitations") or []:
            text = item.get("description") if isinstance(item, dict) else item
            if text:
                known_limitations.append(str(text))
        coverage_report += "   - Known limitations (manifest key known_limitations):\n"
        if known_limitations:
            for text in known_limitations:
                coverage_report += self._format_item(text)
        else:
            coverage_report += "      None declared\n"
        coverage_report += "\n"

        # Structured Annex K items for clean text wrapping (Rule 3.7c)
        annex_k_sections = [
            ("3.1 Defect universe", [
                ("n)", "Each circuit element should be site of potential parametric defect models, having a high and a low element performance."),
                ("o)", "Passive elements having resistance, capacitance, or inductance below specified threshold values should be assumed parasitic."),
                ("p)", "If space between nodes in application circuitry and unused circuitry is small but contains intervening power/ground rail, then only a short to ground."),
                ("q)", "If space between nodes in application circuitry and unused circuitry is small enough, with no intervening power/ground rail, then a short between the nodes."),
                ("r)", "Process/characterization monitors that are sufficiently far, should be classified as unused circuitry."),
                ("s)", "Defect Universe Details should indicate for each defect: potentially or structurally undetectable."),
                ("t)", "Opens injected in each terminal of a two-terminal element should be collapsed to a single open."),
                ("u)", "Open in each same terminal of N identical elements in parallel should be collapsed to a single open."),
                ("v)", "Short across 1 of N identical circuit elements in series should be collapsed to a single short."),
                ("w)", "If trimming will cause any circuit elements to become unused circuitry, may exclude all but one set of circuit elements."),
                ("x)", "Parallel design-intent circuit elements may be merged."),
                ("y)", "For parametric defect coverage, series identical design-intent circuit elements may be merged."),
                ("z)", "If the bulk node of a transistor is connected to a shared substrate, an open defect in this terminal may be omitted."),
                ("aa)", "A user-defined defect may be included.")
            ]),
            ("3.2 Defect models and defect injection", [
                ("m)", "Short defect should have a resistance of 100 Ohm or more."),
                ("n)", "Open defect should have a resistance of 1 GOhm or less, and a second model should have an infinite resistance."),
                ("o)", "Model or subcircuit specified by open_gate_model should have infinite resistance or apply Vg=(Vd+Vs)/2."),
                ("p)", "Defect[s] that result in the same CUT topology should be collapsed into a single defect for simulations."),
                ("q)", "Value for DF_PDK should be 2.0."),
                ("r)", "Parametric defects in each circuit element should have a positive and a negative number of standard deviations."),
                ("s)", "If N identical elements are in parallel, open defects may be in one of them and in the merged node."),
                ("t)", "If N identical R, L, C, or D elements are in series, a short defect may be injected in only one of them."),
                ("u)", "Any two defects that produce the same behavior may be collapsed into a single defect."),
                ("v)", "Elements connected in parallel, and open in one indistinguishable from variation in all, may be denoted potentially undet."),
                ("w)", "R,L,C in series, and short in one indistinguishable from variation in all, may be denoted potentially undet."),
                ("x)", "MOS in series, short defect in one indistinguishable from variation in all, may be denoted potentially undet."),
                ("y)", "Complete open and resistive open in gate of N MOS transistors in parallel may be collapsed to complete open.")
            ]),
            ("3.3 Defect coverage", [
                ("i)", "A coverage should be reported that combines coverage for shorts and opens."),
                ("j)", "In addition to 'typical' process, defect coverage should be stated at one or more representative process corners."),
                ("k)", "If Defect Coverage Summary reports coverage at corners, it should describe each and report the union coverage."),
                ("l)", "Simulator accuracy should be approximately equal to the accuracy used during design verification."),
                ("m)", "If a defect's status is listed as 'unknown,' the reason should be stated as due to the simulator, computer, or test."),
                ("n)", "Potentially and structurally undetectable defects may be counted as undetected without simulating them.")
            ]),
            ("3.5 Defect weighting", [
                ("c)", "Weight for a defect should be proportional to the defect's likelihood of occurrence."),
                ("d)", "Weight for short across critical-area gap should be proportional to gap's length and inversely to distance across gap."),
                ("e)", "Weight for open in a critical-area polygon should be proportional to polygon's length and inversely to its width."),
                ("f)", "Weight for open in a via should be inversely related to via's area."),
                ("g)", "All parametric defects should be assigned the same weight.")
            ]),
            ("3.6 Redundancy and defect tolerance", [
                ("a)", "Defect in element added for redundancy to improve yield may be potentially or structurally undetectable.")
            ]),
            ("3.7 Defect Coverage Summary", [
                ("d)", "The Defect Coverage Summary should include a description of the tests.")
            ])
        ]

        coverage_report += self._format_paragraph(
            "- List of IEEE Std 2427™-2025 recommendations and permissions, paraphrased (Annex K):",
            initial_indent="   ",
            subsequent_indent="     "
        ) + "\n"
        for sec_title, clauses in annex_k_sections:
            coverage_report += f"     [{sec_title}]\n"
            for letter, desc in clauses:
                init_ind = f"       {letter:<4}"
                sub_ind = "           "
                coverage_report += self._format_paragraph(desc, initial_indent=init_ind, subsequent_indent=sub_ind)
            coverage_report += "\n\n\n"

        # =====================================================================
        # 7. DETAILED LOG ATTACHMENTS
        # =====================================================================
        coverage_report += self._format_section_header("7. DETAILED LOG ATTACHMENTS")
        coverage_report += self._format_kv("Per-defect Status Log", "See defect_coverage_details.json file")
        # The Defect Universe Details are two files: the defects of each element (Rule 3.1g) and the list of the circuit
        # elements with the node on each terminal (Rule 3.1f)
        element_file = self._analysis_info.get("element_list_file")
        if element_file:
            coverage_report += self._format_kv("Defect Universe Details", f"See defect_universe_details.json file (the defects "
                                               f"of each element, Rule 3.1g) and {Path(element_file).name} file (every circuit "
                                               f"element of the DUT with its type, model, multiplier and the node on each "
                                               f"terminal, Rule 3.1f)")
        else:
            coverage_report += self._format_kv("Defect Universe Details", "See defect_universe_details.json file")
        if self._analysis_info.get("review_file_exists"):
            coverage_report += self._format_kv("LLM Proposal Review", f"See {Path(self._analysis_info['review_file']).name} file")

        print("[CoverageReportBuilder::build_coverage_report] Report successfully generated")
        return coverage_report
