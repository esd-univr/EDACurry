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
# INTEGRATION NOTE - weight expressions printed in the Summary (Rule 3.5b)
# The Summary states the weighting method and, with it, the expressions that the tool uses. This list describes what
# DefectEngine.process_defects (universe.py) computes; it is plain text and it is the only place to update when a
# weight changes there. Each entry: (element type, expressions).
# ======================================================================================================================
WEIGHT_EXPRESSIONS = [
    ("Resistor", "open = R / 800 Ohm for each terminal; short = 800 Ohm / R; both 1 for a resistor without an 'r=' parameter"),
    ("Capacitor", "open = 1 for each terminal; short = C / 100 fF, or 1 for a capacitor without a 'c=' parameter"),
    ("Inductor", "open = 1 for each terminal; short = 1"),
    ("Diode", "short = sqrt(A), open = (1 / A) / 2 for each terminal, where A = area / 1 um^2 for an area in square "
              "metres, A = area for an area given as a factor of the unit device, A = 1 without an area"),
    ("MOSFET", "drain-gate and gate-source short = W in um; drain-source short = 0.35 x W / L, or 0 for L > 2 um; "
               "short to bulk = 1; drain open = source open = 1; gate open = 0.5 with open_model and 0.5 with "
               "open_gate_model; bulk open = 0.2, not multiplied by M"),
    ("BJT", "short = sqrt(A) and open = 1 / A for each terminal, with A as for the diode; short to substrate = 1; "
            "substrate open = 0.2, not multiplied by M"),
    ("JFET, MESFET", "with W and L: short to gate = W, drain-source short = 0.35 x W / L, or 0 for L > 2 um; with an area "
                     "only: short = sqrt(area / 1 um^2); otherwise short = 1; open = 1 for each terminal"),
    ("All elements", "the weights above are multiplied by the multiplier M of the instance, except where stated; a "
                     "collapsed defect weighs as much as the defects it stands for, added together (Rule 3.5a)"),
    ("Parametric", "1 for every parametric defect (Recommendation 3.5g)"),
]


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
        For every recommendation and permission of Annex K: "exercised" or "not exercised" in this run, decided from
        the manifest and from the universe and its records, never from a fixed list. Each entry below has its
        criterion next to it. A clause that the tool cannot exercise at all (it needs a layout, process corners,
        series merging, user-defined defects) is "not exercised" unconditionally. When the evidence is missing the
        answer is "not exercised": declaring one clause too many is the safe side of Rule 3.7c.
        """
        infos = self._infos()
        records = [info["defect_record"] for info in infos]
        optimization = self._manifest.get("perform_optimization", {}) or {}
        collapse_enabled = bool(optimization.get("collapse", False))
        merge_enabled = bool(optimization.get("merge", False))

        def of_type(defect_type):
            return [info for info in infos if info["defect_record"].get("type") == defect_type]
        shorts, opens, parametric = of_type(DefectType.SHORT), of_type(DefectType.OPEN), of_type(DefectType.PARAMETRIC)
        open_scopes = {self._open_scope(info) for info in opens}
        applied = self._applied_labels(infos)
        applied_codes = {(record.get("undetectability_reason"), record.get("reason_code")) for record in applied}
        series_short_labels = [record for record in applied if record.get("reason_code") == "SHORT_ONE_OF_N_SERIES"]

        # Two shorts with weight > 0 on the same pair of nodes of one instance give the same circuit: if any is left,
        # same-topology defects have not been collapsed
        short_sites = [(info["defect_record"].get("instance_name"), frozenset(info["defect_record"].get("node_terminals") or []))
                       for info in shorts]
        duplicate_shorts = len(short_sites) != len(set(short_sites))

        def all_models(infos_of_kind, key, test):
            values = [info.get(key) for info in infos_of_kind if info.get(key) is not None]
            return bool(values) and all(test(float(value)) for value in values)
        gate_opens = [info for info in opens if info.get("r1") is not None]

        exercised = {
            # --- 3.1 Universe ---
            "3.1n": bool(parametric),                         # the universe has parametric defects
            "3.1o": False,                                    # no threshold for parasitic passives is applied
            "3.1p": False,                                    # needs a layout
            "3.1q": False,                                    # needs a layout
            "3.1r": False,                                    # no process monitor is classified
            # the Analyzer wrote the two flags in the Defect Universe Details (it reports it in analysis_info)
            "3.1s": bool(self._analysis_info.get("universe_details_annotated")),
            "3.1t": collapse_enabled,                         # opens of two-terminal elements collapsed (manifest)
            "3.1u": "one_of_m" in open_scopes,                # the universe has opens of one of M parallel devices
            "3.1v": False,                                    # series elements are not identified
            "3.1w": False,                                    # trimming is not analysed
            "3.1x": merge_enabled,                            # parallel elements merged (manifest)
            "3.1y": False,                                    # series elements are not merged
            "3.1z": not self._manifest.get("include_bulk_opens", True),   # bulk opens left out (manifest)
            "3.1aa": False,                                   # no user-defined defect
            # --- 3.2 Models and injection ---
            "3.2m": all_models(shorts, "r", lambda r: r >= 100.0),        # resistance of every short model in use
            "3.2n": all_models([i for i in opens if i.get("r1") is None], "r", lambda r: r <= 1e9),   # open model
            # gate-open model that puts the gate midway between drain and source: equal resistors to the two
            "3.2o": bool(gate_opens) and all(float(i["r1"]) == float(i.get("r2", 0)) for i in gate_opens),
            # collapse is on and no two shorts of the universe have the same topology (see duplicate_shorts)
            "3.2p": collapse_enabled and not duplicate_shorts,
            "3.2q": all_models(parametric, "df_pdk", lambda value: value == 2.0),   # DF_PDK of every parametric defect
            "3.2r": bool(parametric),                         # a MIN and a MAX defect model are generated
            "3.2s": {"one_of_m", "instance"} <= open_scopes,  # opens of one device and of the whole instance
            "3.2t": False,                                    # series elements are not identified
            "3.2u": False,                                    # no collapsing by equal behaviour beyond 3.1t and 3.2p
            # the three permissions below are exercised by a label that uses the matching reason
            "3.2v": (review.POTENTIALLY_UNDETECTABLE, "OPEN_ONE_OF_N_PARALLEL") in applied_codes,
            "3.2w": any(r.get("component_category") in ("resistor", "inductor", "capacitor") for r in series_short_labels),
            "3.2x": any(r.get("component_category") == "mosfet" for r in series_short_labels),
            "3.2y": False,                                    # both gate-open models are always simulated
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
        return {clause: "exercised" if value else "not exercised" for clause, value in exercised.items()}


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
        simulator = meta.get("simulator") or (f"ngspice {meta['ngspice_version']}" if meta.get("ngspice_version") else None)
        if simulator:
            out += self._format_kv("Simulator", simulator)
        timeout = meta.get("timeout_s", meta.get("timeout"))
        if timeout is not None:
            out += self._format_kv("Simulation Time-out", f"{timeout} s for each defect")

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
        return out


    def _weighting_and_sampling(self, m_all: dict) -> str:
        out = self._format_kv("Weighting Method", "Based on circuit element type and or model name")
        out += "   - Weight expressions (Rule 3.5b):\n"
        for element, expression in WEIGHT_EXPRESSIONS:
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
        out += self._format_paragraph("Names of nodes, ports and cells are replaced by <...>; the text for each defect is in the "
                                      "Defect Universe Details (key z_w_j).", initial_indent="      ", subsequent_indent="      ")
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
            df_pdk = " / ".join(f"{value:g}" for value in values(parametric, "df_pdk"))
            out += self._format_kv("Parametric Model", f"DF_PDK = {df_pdk}; one MIN and one MAX defect for each affected parameter set listed below")
            by_element = {}
            for info in parametric:
                category = str(info["defect_record"].get("component_category"))
                for name, typical, corner in self._parameters(info):
                    entry = by_element.setdefault((category, str(name).lower()), set())
                    try:
                        entry.add(round((float(corner) - float(typical)) / abs(float(typical)) * 100.0, 2))
                    except (TypeError, ValueError, ZeroDivisionError):
                        pass
            out += "   - Parametric Params and PDK corner deviations from typical:\n"
            for (category, name), deviations in sorted(by_element.items()):
                corner_text = ", ".join(f"{deviation:+g}%" for deviation in sorted(deviations)) or "not available"
                out += self._format_item(f"{category} {name}: corners at {corner_text}")
            # Where the corners come from: the universe says it per defect when it can; otherwise they are the values
            # that the tool assumes (no PDK corner file is read)
            sources = sorted({str(info.get("corner_source")) for info in parametric if info.get("corner_source")})
            if sources:
                source_text = ("Source of the corners, as recorded by the defect universe: " + ", ".join(sources) +
                               " ('manifest' = manifest key pdk_corners; 'assumed' = default of the tool)")
            elif self._manifest.get("pdk_corners"):
                source_text = "The manifest gives PDK corners (key pdk_corners); corners not given there are assumed defaults of the tool"
            else:
                source_text = "The corner deviations are assumed defaults of the tool (after the Annex E example); PDK corners are not read"
            out += self._format_kv("PDK Corner Source", source_text)
        else:
            out += self._format_kv("Parametric Model", "No parametric defect in the universe")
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
            f"{m_shorts['total_weight']:7.2f} | "
            f"{m_opens['total_weight']:7.2f} | "
            f"{m_hard['total_weight']:8.2f} | "
            f"{m_param['total_weight']:7.2f} |\n"
        )
        coverage_report += (
            f"| {'Detectable Weight':<20} | "
            f"{m_shorts['detectable_weight']:7.2f} | "
            f"{m_opens['detectable_weight']:7.2f} | "
            f"{m_hard['detectable_weight']:8.2f} | "
            f"{m_param['detectable_weight']:7.2f} |\n"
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
        status = self.recommendation_status()
        not_exercised_clauses = [f"{clause})" for clause, value in status.items() if value == "not exercised"]
        exercised_clauses = [f"{clause})" for clause, value in status.items() if value == "exercised"]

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
        coverage_report += self._format_kv("Defect Universe Details", "See defect_universe_details.json file")
        if self._analysis_info.get("review_file_exists"):
            coverage_report += self._format_kv("LLM Proposal Review", f"See {Path(self._analysis_info['review_file']).name} file")

        print("[CoverageReportBuilder::build_coverage_report] Report successfully generated")
        return coverage_report
