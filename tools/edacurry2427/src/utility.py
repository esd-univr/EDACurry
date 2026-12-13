# @author: Christian Checchetti (chris22checchetti@gmail.com)
# utility defines a set of enumerations and useful components
#
# Revision proposing the IEEE Std 2427-2025 compliance fixes: see the [U n] comments and CORREZIONI_UTILITY_IEEE2427.md

from enum import Enum, StrEnum
from typing import List, Optional
import hashlib
import re
import copy

import sys
from pathlib import Path
edacurry_exec_path = Path(__file__).resolve().parent.parent.parent.parent/"build"
sys.path.append(str(edacurry_exec_path))
import edacurry

from collections import defaultdict


class DefectType (StrEnum):
    SHORT = "short"
    OPEN = "open"
    PARAMETRIC = "parametric"


class TechnicalReason (Enum):
    SIMULATOR_ISSUE = "simulator_issue"
    COMPUTER_ISSUE = "computer_issue"
    TEST_ISSUE = "test_issue"
    STRUCTURALLY_UNDETECTABLE = "structurally_undetectable"
    POTENTIALLY_UNDETECTABLE = "potentially_undetectable"
    WITHIN_TOLERANCE = "within_tolerance"

    @classmethod
    def from_str(cls, value_str: str):
        try:
            return cls(value_str)
        except ValueError:
            raise ValueError("Unable to identify a valid undetectability reason")

# [U9] Re-enabled (they were commented out). With detectable coverage stated in the Summary, the reason for each
#      potentially / structurally undetectable defect "shall be one of the following" (Rules 3.4d and 3.4e, p. 56).
#      from_str no longer falls back to OTHER for any text: an unrecognized text is an error, otherwise free
#      descriptions (e.g. "the device is cut off") would silently end up in "Other" without control.
class PotentiallyUndetectabilityReason (StrEnum):
    # IEEE Std 2427-2025 Rule 3.4d
    OPEN_IN_PARALLEL = "Open in one of N in parallel"
    SHORT_IN_SERIES = "Short in one of N in series"
    TEST_ACCESS = "Detection is prevented by impact of test access"
    REDUNDANCY = "Defect in circuitry that is redundant to improve yield"
    OTHER = "Other"

    @classmethod
    def from_str(cls, value_str : str):
        try:
            return cls(value_str)
        except ValueError:
            try:
                return cls[str(value_str).strip().upper()]
            except KeyError:
                raise ValueError(f"'{value_str}' is not one of the reasons listed in IEEE 2427 Rule 3.4d")


class StructuralUndetectabilityReason (StrEnum):
    # IEEE Std 2427-2025 Rule 3.4e
    REDUNDANCY = "Defect in circuitry that is redundant to improve yield"
    UNUSED_OUTPUT = "Open to an unused output"
    TIE_INPUT_SHORT = "Short across a resistor that ties an input to a rail"
    EQUAL_POTENTIAL_SHORT = "Short between two nodes that are logically prevented from having differing voltages"
    DISALLOWED_STIMULUS = "Could only be detected by a stimulus that is not allowed"
    OTHER = "Other"

    @classmethod
    def from_str(cls, value_str: str):
        try:
            return cls(value_str)
        except ValueError:
            try:
                return cls[str(value_str).strip().upper()]
            except KeyError:
                raise ValueError(f"'{value_str}' is not one of the reasons listed in IEEE 2427 Rule 3.4e")


# Reasons for which the standard requires a stated explanation/impact (Rules 3.4d and 3.4e, p. 56)
REASONS_REQUIRING_EXPLANATION = {
    PotentiallyUndetectabilityReason.TEST_ACCESS,       # "(impact shall be stated)"
    PotentiallyUndetectabilityReason.OTHER,             # "(explanation shall be stated)"
    StructuralUndetectabilityReason.DISALLOWED_STIMULUS,  # "(reason shall be stated)"
    StructuralUndetectabilityReason.OTHER,              # "(explanation shall be stated)"
}

# [U9] If True, DefectRecord.get_info() raises an exception on any non-compliance; if False it only reports it
#      in the "compliance_issues" field (useful until the triage module is updated).
STRICT_DEFECT_RECORD_CHECKS = False


class DetectionStatus(StrEnum):
    UNDETECTED = "undetected"
    DETECTED = "detected"
    UNKNOWN = "unknown"
    UNSIMULATED = "unsimulated"


class DefectRecord:

    _id: str                                                        # defect id
    _component_category: str                                        # Circuit's element type, such as Diode, Resistor, MOSFET, etc.
    _type: DefectType                                               # defect type
    _instance_name: str                                             # component full name (e.g. X1.M1)
    _node_terminals: List[str]                                      # nodes affected by the defect
    _model_name: str                                                # defect's model name (e.g. open_model,
                                                                    # MAX/MIN for parametrics)
    _multiplier: Optional[int]                                      # multiplication parameter M used when parallel
                                                                    # elements are encountered
    _weight: float                                                  # statistical weight associated to the defect
    _collapsed: Optional[int]                                       # indicates the optional total number of a collapsed
                                                                    # group of equivalent defects
    _merged: Optional[int]                                          # indicates the optional number of parallel elements
                                                                    # merged before injection
    _undetectability_reason: Optional[TechnicalReason]              # to be specified in case of undetectability
                                                                    # Default is None (pre-simulation)
    _undetectability_category: Optional[StrEnum]                    # [U9] reason from the list of Rule 3.4d / 3.4e
    _technical_reason: Optional[str]                                # if undetectable must be specified
    _0_weight_justification: Optional[str]                          # the reason behind a 0 weighted element must be
                                                                    # provided (Rule 3.1m)
    _detection_status: DetectionStatus                              # defect detection status. Default is unsimulated (Rule 3.3f)
    _suggested_remediation: Optional[str]                           # suggestions to detect undetectable defects
    _llm_text: bool                                                 # [U13] technical_reason/remediation contain LLM-generated text
    _llm_review_status: Optional[str]                               # [U13] unreviewed / confirmed / rejected / rejected_by_tool
    _pending_llm_proposal: Optional[str]                            # [U13] potentially/structurally proposal awaiting review


    def __init__ (self, id, component_category, type, instance_name, node_terminals, model_name, multiplier, weight, collapsed,
                  merged, zero_weight_justification):
        try:
            self._id = id
            self._component_category = component_category
            self._type = type
            self._instance_name = instance_name
            self._node_terminals = node_terminals
            self._model_name = model_name
            if multiplier:
                self._multiplier = multiplier
            else:
                self._multiplier = None
            self._weight = weight
            if collapsed:
                self._collapsed = collapsed
            else:
                self._collapsed = None
            if merged:
                self._merged = merged
            else:
                self._merged = None
            self._technical_reason = None
            self._undetectability_reason = None
            self._undetectability_category = None
            if weight == 0:
                if zero_weight_justification:
                    self._0_weight_justification = zero_weight_justification
                else:
                    raise Exception("the reason behind a zero-weighted defect must be provided\n")
            else:
                self._0_weight_justification = zero_weight_justification
            self._detection_status = DetectionStatus.UNSIMULATED
            self._suggested_remediation = None
            self._llm_text = False
            self._llm_review_status = None
            self._pending_llm_proposal = None
        except (Exception) as e:
            raise Exception(f"[DefectRecord] Initialization error: {e}\n")


    def set_technical_reason(self, reason : str):
        self._technical_reason = reason


    def set_detection_status(self, status : DetectionStatus):
        self._detection_status = status


    def get_detection_status(self):
        return self._detection_status


    # [U13] Provenance of the text and state of the human review. The LLM text is not verified data: whoever reads the
    #       Defect Coverage Details must be able to tell it apart from what the tool determines (status, weight, unknown reason).
    def set_llm_provenance(self, llm_text : bool, review_status : Optional[str] = None, pending_proposal : Optional[str] = None):
        self._llm_text = bool(llm_text)
        self._llm_review_status = review_status
        self._pending_llm_proposal = pending_proposal


    def get_pending_llm_proposal(self) -> Optional[str]:
        return self._pending_llm_proposal


    def set_suggested_remediation(self, remediation : str):
        self._suggested_remediation = remediation


    # [U9] category: reason from the list of Rule 3.4d (potentially) or 3.4e (structurally undetectable).
    #      It is optional for compatibility with the current triage module, but without it the record is not compliant.
    def set_undetectability_reason(self, undetectability_reason : str, category : Optional[str] = None):
        self._undetectability_reason = TechnicalReason.from_str(undetectability_reason)
        self._undetectability_category = None
        if category is not None:
            if self._undetectability_reason == TechnicalReason.POTENTIALLY_UNDETECTABLE:
                self._undetectability_category = PotentiallyUndetectabilityReason.from_str(category)
            elif self._undetectability_reason == TechnicalReason.STRUCTURALLY_UNDETECTABLE:
                self._undetectability_category = StructuralUndetectabilityReason.from_str(category)


    def get_type(self) -> DefectType:
        return self._type


    def get_weight(self) -> float:
        return self._weight


    # [U9] Consistency checks between status and reason
    def get_compliance_issues(self) -> List[str]:
        issues = []
        reason = self._undetectability_reason
        status = self._detection_status
        unknown_reasons = {TechnicalReason.SIMULATOR_ISSUE, TechnicalReason.COMPUTER_ISSUE, TechnicalReason.TEST_ISSUE}

        if status == DetectionStatus.UNKNOWN and reason not in unknown_reasons:
            issues.append("Rec. 3.3m (p. 55): an 'unknown' status must state whether it is due to the simulator, "
                          "the computer system or the test")
        if status != DetectionStatus.UNKNOWN and reason in unknown_reasons:
            issues.append("Rule 3.3f (p. 54): simulator/computer/test reasons only apply to defects with 'unknown' status")
        if status == DetectionStatus.DETECTED and reason is not None:
            issues.append("A 'detected' defect cannot have an undetectability reason")
        if reason == TechnicalReason.POTENTIALLY_UNDETECTABLE and not isinstance(self._undetectability_category, PotentiallyUndetectabilityReason):
            issues.append("Rule 3.4d (p. 56): the reason for a potentially undetectable defect must be one of the listed ones")
        if reason == TechnicalReason.STRUCTURALLY_UNDETECTABLE and not isinstance(self._undetectability_category, StructuralUndetectabilityReason):
            issues.append("Rule 3.4e (p. 56): the reason for a structurally undetectable defect must be one of the listed ones")
        if self._undetectability_category in REASONS_REQUIRING_EXPLANATION and not self._technical_reason:
            issues.append(f"Rules 3.4d/3.4e (p. 56): the reason '{self._undetectability_category.value}' requires a stated explanation")
        return issues


    def get_info(self):
        undet_reason = None
        if self._undetectability_reason:
            undet_reason = self._undetectability_reason.value
        issues = self.get_compliance_issues()
        if issues and STRICT_DEFECT_RECORD_CHECKS:
            raise ValueError(f"[DefectRecord] {self._id} is not compliant with IEEE 2427: {issues}")
        dr_dict = {
            "id": self._id,
            "component_category": self._component_category,
            "type": self._type,
            "instance_name": self._instance_name,
            "node_terminals": self._node_terminals,
            "model_name": self._model_name,
            "multiplier": self._multiplier,
            "weight": self._weight,
            "0_weight_justification": self._0_weight_justification,
            "collapsed": self._collapsed,
            "merged": self._merged,
            "detection_status": self._detection_status,
            "undetectability_reason": undet_reason,
            "undetectability_category": self._undetectability_category.value if self._undetectability_category else None,
            "technical_reason": self._technical_reason,
            "suggested_remediation": self._suggested_remediation,
            # [U13] origin of the text and human review
            "llm_generated_text": self._llm_text,
            "llm_review_status": self._llm_review_status,
            "pending_llm_proposal": self._pending_llm_proposal,
            "compliance_issues": issues
        }
        return dr_dict


class SpiceScaleFactors(Enum):
    T = 1e12
    G = 1e9
    MEG = 1e6
    K = 1e3
    MIL = 25.4e-6
    M = 1e-3
    U = 1e-6
    N = 1e-9
    P = 1e-12
    F = 1e-15
    A = 1e-18

    @classmethod
    def from_prefix(cls, unit):
        if not unit:
            return None
        u = unit.lower()
        if u.startswith("meg"):
            return cls.MEG.value
        elif u.startswith("mil"):
            return cls.MIL.value
        elif u[0] == "t":
            return cls.T.value
        elif u[0] == "g":
            return cls.G.value
        elif u[0] == "k":
            return cls.K.value
        elif u[0] == "m":
            return cls.M.value
        elif u[0] == "u":
            return cls.U.value
        elif u[0] == "n":
            return cls.N.value
        elif u[0] == "p":
            return cls.P.value
        elif u[0] == "f":
            return cls.F.value
        elif u[0] == "a":
            return cls.A.value
        else:
            return None


class ParamValueAnalyzer:
    @classmethod
    def get_param_info(cls, param : edacurry.Value):
        """
            - Identifier: name --> Done
            - Expression: operator, first, second
            - ExpressionUnary: operator, value
            - FunctionCall: name, parameters
            - Number: value, unit --> Done
            - String: string
            - ValueList: values, delimiter
            - ValuePair: first, second
        """
        if param is not None:
            if type(param) == edacurry.Identifier:
                value = param.name
                # A numeric value can be parsed by EDACurry as an identifier, so it's possible to have a value like 400n
                # Verify the presence of a unit
                pattern_capture = r"^([+-]?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)([a-zA-Z]+)$"
                data = re.match(pattern_capture, value)
                unit = None

                if data:
                    value, unit = data.groups()

                # Cast to float if numeric
                try:
                    value = float(value)
                except ValueError:
                    return value

                unit_value = SpiceScaleFactors.from_prefix(unit)
                if unit_value is not None:
                    value *= unit_value

                return value

            elif type(param) == edacurry.Int or type(param) == edacurry.Double:
                return param.value
            elif hasattr(param, "value") and hasattr(param, "unit"):
                val = float(param.value)
                unit_value = SpiceScaleFactors.from_prefix(param.unit)
                if unit_value is not None:
                    val *= unit_value
                return val

        return None


class Optimizer:

    _circuit : edacurry.Circuit
    _circuit_filename : Path | str                    # Initial netlist filename
    _manifest_file : dict                             # Manifest configuration file
    _ok_to_optimize : dict                            # Flag specified in the manifest configuration file

    def __init__(self, circuit: edacurry.Circuit, filename : Path | str, manifest : dict):
        self._circuit = circuit
        if circuit is None:
            raise ValueError("[Optimizer] Initialization error: invalid circuit\n")
        if filename is None:
            raise ValueError("[Optimizer] Initialization error: invalid filename for initial netlist\n")
        self._circuit_filename = filename
        if manifest is None:
            raise ValueError("[Optimizer] Initialization error: no manifest configuration file provided\n")
        self._manifest_file = manifest
        self._optimized_filename = None           # [U11]
        try:
            self._ok_to_optimize = self._manifest_file["perform_optimization"]
        except KeyError:
            print("[Optimizer] Initialization error: missing 'perform_optimization' parameter in the manifest file. False assumed as default\n")
            self._ok_to_optimize = {
                "merge": False,
                "collapse": False
            }
        # [U3] PDK process corners (Rules 3.2d/3.2e, pp. 42-43) configurable from the manifest
        if "pdk_corners" in self._manifest_file:
            ComponentCategory.configure_corners(self._manifest_file["pdk_corners"])


    def _is_really_a_param(self, param_tuple : tuple, comp_name : str):
        name = str(param_tuple[0]).lower()
        # [U4] M (multiplier) must reach the universe: without it, merged elements and parallel instances end up
        #      with M=1, the "merged" count is lost (Rule 3.1l, p. 32) and the weights are not multiplied by M
        #      (Annex E.2, p. 87: "40 kΩ / 800 Ω × 2 parallel resistors"). The universe does not create parametric defects for M.
        if name == "m":
            return True
        category = ComponentCategory.from_string(comp_name, True)
        # [U5] categories not listed (sources, switches, ...) or not recognized: before -> KeyError / TypeError
        if category is None:
            return False
        target_parameters = {
            "resistor": ["r", "value", "l", "w", "rhs"],
            "capacitor": ["c", "cap", "area", "tox", "thick"],
            "inductor": ["l"],
            "diode": ["is", "area"],
            "mosfet": ["w", "l", "vth0", "tox", "thick"],
            "mesfet": ["vt0", "beta", "alpha", "lambda", "rd", "rs", "is", "area", "w", "l"],
            "jfet": ["vto", "vt0", "beta", "lambda", "rd", "rs", "is", "cgs", "cgd", "area", "w", "l"],
            "bjt": ["is", "bf", "vaf", "rb", "rc", "re", "cje", "cjc", "area"]
        }
        return name in target_parameters.get(category[0].value, [])


    def get_structure(self):

        structure = []

        for cont in self._circuit.content:
            # Analyze only the design under test
            # [U10] exact match on the DUT name ("dut" is a string: `in` also matched substrings)
            dut = self._manifest_file["dut"]
            dut_names = {dut} if isinstance(dut, str) else set(dut)
            if hasattr(cont, "name") and cont.name in dut_names:

                signatures = []
                components = []

                # Get components
                for component in cont.content:
                    # Get component master
                    comp_master = component.master
                    # Get nodes
                    nodes = []
                    for node in component.nodes:
                        nodes.append(node.name)
                    nodes = tuple(nodes)
                    # Get parameters
                    parameters = []
                    for parameter in component.parameters:
                        # Collect parameters based on their type
                        #parameters.append((ParamValueAnalyzer.get_param_info(parameter.left), ParamValueAnalyzer.get_param_info(parameter.right)))
                        extracted_param = ((ParamValueAnalyzer.get_param_info(parameter.left),ParamValueAnalyzer.get_param_info(parameter.right)))
                        # Check if param ia really a param for the given component
                        if self._is_really_a_param(extracted_param, str(component.name)):
                            parameters.append(extracted_param)

                    parameters = tuple(parameters)
                    signatures.append((comp_master, nodes, parameters))
                    components.append(component)
                structure.append((cont, components, signatures))

        return structure


    def optimize_merge(self) -> edacurry.Circuit:

        print("[Optimizer::optimize_merge] Optimizing circuit...")

        if not self._ok_to_optimize.get("merge", False):
            print("[Optimizer::optimize_merge] No optimization operation has been required. Nothing to do\n")
            return self._circuit

        structure = self.get_structure()
        has_been_optimized = False

        for element in structure:
            equivalent_components = {}
            element_type, components, signatures = type(element[0]), element[1], element[2]

            if "edacurry.Subckt" in str(element_type):
                # Extract subckt name
                subckt_name = element[0].name
                if subckt_name is None:
                    raise ValueError("[Optimizer::optimize_merge] Unable to retrieve subckt name\n")

                # Find subckt
                subckt = edacurry.find_subckt(self._circuit, subckt_name)
                if subckt is None:
                    raise ValueError(f"[Optimizer::optimize_merge] Unable to find subckt {subckt_name}\n")

                # Find equivalent parallel components that can be merged (IEEE 2427 Permission 3.1x & Rule 3.1l)
                i = 0
                while i < len(components):
                    if signatures[i] in equivalent_components:
                        i += 1
                        continue

                    j = 0
                    while j < len(signatures):
                        if i != j and signatures[i] == signatures[j]:
                            if signatures[i] not in equivalent_components:
                                equivalent_components[signatures[i]] = [components[i]]
                            equivalent_components[signatures[i]].append(components[j])
                        j += 1
                    i += 1

                # If no components can be merged, skip
                if len(equivalent_components) > 0:
                    print(f"[Optimizer::optimize_merge] Optimizing {subckt_name}...")
                    for signature in equivalent_components:
                        eq_comp = len(equivalent_components[signature])
                        i = 1
                        # Remove equivalent components
                        while i < len(equivalent_components[signature]):
                            subckt.content.remove(equivalent_components[signature][i])
                            i += 1
                        # Adjust M parameter to indicate how many components are merged (Rule 3.1l)
                        parameters = equivalent_components[signature][0].parameters
                        found_M = False
                        for parameter in parameters:
                            if parameter.type == edacurry.ParameterType.param_assign:
                                if parameter.left.name.lower() == 'm':
                                    existing_m = ParamValueAnalyzer.get_param_info(parameter.right)
                                    base_m = int(existing_m) if existing_m is not None else 1
                                    parameter.right = edacurry.Double(base_m * eq_comp)
                                    found_M = True
                        if not found_M:
                            parameters.append(edacurry.Parameter(edacurry.Identifier("M"), edacurry.Double(eq_comp), edacurry.ParameterType.param_assign))
                    has_been_optimized = True
                    print("[Optimizer::optimize_merge] Done\n")
            else:
                print(f"[Optimizer::optimize_merge] Optimizer for {element_type} is still under development\n")

        if has_been_optimized:
            # [U11] The optimized netlist is saved NEXT TO the original (same folder: any relative .include keep
            #       working) and its path is exposed with get_optimized_filename(): the campaign must inject the defects
            #       into THIS netlist, the one the universe is built on (Perm. 3.1x, Rule 3.1l, p. 32). Before it ended up
            #       in "optimized netlists" of the tool and was not used by anyone.
            optimized_dir = Path(self._circuit_filename).resolve().parent
            optimized_filename = optimized_dir / f"optimized_{Path(self._circuit_filename).name}"     # [U6] also works with Windows paths
            with open(optimized_filename, "w", encoding="utf-8") as f:
                f.write(edacurry.write_eldo(self._circuit))
            self._optimized_filename = str(optimized_filename)

            print(f"[Optimizer::optimize_merge] Circuit has been optimized and the netlist file has been saved as {optimized_filename}\n")
        else:
            print(f"[Optimizer::optimize_merge] Nothing to do")

        return self._circuit


    # [U11] Path of the optimized netlist, or None if the merge changed nothing
    def get_optimized_filename(self):
        return self._optimized_filename


    # Analyses the data inside the universe details and collapses equivalent defects (IEEE 2427 Rec. 3.1t & Rule 3.5a)
    def optimize_collapse(self, universe_details : dict):
        print("[Optimizer::optimize_collapse] Collapsing equivalent defects...")
        # Check if optimization is requested
        if not self._ok_to_optimize.get("collapse", False):
            print("[Optimizer::optimize_collapse] No optimization operation has been required. Nothing to do\n")
            return universe_details

        dipole_categories = {
            ComponentCategory.RESISTOR.value,
            ComponentCategory.INDUCTOR.value,
            ComponentCategory.CAPACITOR.value,
            ComponentCategory.DIODE.value
        }

        for content in universe_details:
            defects_list = universe_details[content]
            defects_n = len(defects_list)
            defects_index = 0
            absorbed_indices = set()          # [U12] defects absorbed by the collapse, removed at the end

            while defects_index < defects_n:
                current_defect = defects_list[defects_index]

                # Skip excluded records that have no 'defect_instance' or 'defect_type'
                if current_defect.get("No_2427_defect", False):
                    defects_index += 1
                    continue

                instance_name = current_defect["defect_instance"]
                open_indices = []
                cumulative_weight = 0.0

                # Group all defects belonging to the same component instance
                while defects_index < defects_n and not defects_list[defects_index].get("No_2427_defect", False) and defects_list[defects_index]["defect_instance"] == instance_name:
                    d = defects_list[defects_index]

                    # Collapsing opens on two-terminal dipoles (Recommendation 3.1t & Rule 3.5a)
                    if d["component_category"] in dipole_categories and d["defect_type"] == DefectType.OPEN:
                        open_indices.append(defects_index)
                        cumulative_weight += d["weight"]

                    defects_index += 1

                # Apply weight summation to the first open defect and remove the collapsed equivalents
                if len(open_indices) > 1 and cumulative_weight > 0:
                    first_open_idx = open_indices[0]
                    defects_list[first_open_idx]["weight"] = cumulative_weight
                    defects_list[first_open_idx]["collapsed"] = len(open_indices)

                    # [U12] (replaces U7) Rec. 3.1t (p. 34): the opens "should be collapsed to a single open defect in either
                    #       terminal in the Defect Universe Details" -> ONE entry with collapsed = N, as in the examples of
                    #       the standard (pp. 26-27 and Annex E, Table E.1, p. 85). Before the absorbed opens stayed in the file with
                    #       weight 0 and a justification. Now they are removed; to keep the trace, the remaining entry
                    #       lists their IDs and terminals in "collapsed_from". The total weight does not change (Rule 3.5a, p. 58).
                    defects_list[first_open_idx]["collapsed_from"] = [
                        {"defect_id": defects_list[i]["defect_id"],
                         "terminal": defects_list[i].get("terminal", defects_list[i].get("terminal_index"))}
                        for i in open_indices[1:]
                    ]
                    absorbed_indices.update(open_indices[1:])

            if absorbed_indices:
                universe_details[content] = [d for i, d in enumerate(defects_list) if i not in absorbed_indices]

        print("[Optimizer::optimize_collapse] Done")
        return universe_details


# [U3] PDK process-corner tables (see ComponentCategory.get_corner_value)
_DEFAULT_PDK_CORNERS = {
    "resistor":  {"*": (-25.0, 25.0)},          # Table E.3: "R_typ ± 25%  (assumption)"
    "capacitor": {"*": (-25.0, 25.0)},          # Table E.3: "C_typ ± 25%  (assumption)"
    "inductor":  {"*": (-25.0, 25.0)},          # assumption (not in Table E.3)
    "diode":     {"*": (-25.0, 25.0)},          # Table E.3: "Is_typ ± 25% (assumption)"
    "bjt":       {"*": (-25.0, 25.0)},          # assumption (not in Table E.3)
    "mesfet":    {"*": (-25.0, 25.0)},          # assumption (not in Table E.3)
    "jfet":      {"*": (-25.0, 25.0)},          # assumption (not in Table E.3)
    "mosfet": {                                 # values already used by the tool (assumptions)
        "w": (-27.5, 27.5),
        "l": (-27.5, 27.5),
        "vth0": (-13.5, 13.5),
        "tox": (-10.0, 10.0),
        "thick": (-10.0, 10.0),
    },
}
_PDK_CORNERS = copy.deepcopy(_DEFAULT_PDK_CORNERS)


class ComponentCategory(Enum):
    # Following SPICE standard
    # Passive components
    RESISTOR = "resistor"
    CAPACITOR = "capacitor"
    INDUCTOR = "inductor"
    MUTUAL_INDUCTOR = "mutual_inductor"

    # Semiconductor (both active and passive)
    MOSFET = "mosfet"
    BJT = "bjt"
    JFET = "jfet"
    MESFET = "mesfet"
    DIODE = "diode"

    # Generators and independent sources
    VOLTAGE_SOURCE = "voltage_source"
    CURRENT_SOURCE = "current_source"
    BEHAVIORAL_SOURCE = "behavioral_source"

    # Linear controlled sources
    VCVS = "vcvs"   # Voltage Controlled Voltage Source
    VCCS = "vccs"   # Voltage Controlled Current Source
    CCCS = "cccs"   # Current Controlled Current Source
    CCVS = "ccvs"   # Current Controlled Voltage Source

    # Transmission lines and Distributed nets
    TRANSMISSION_LINE_IDEAL = "transmission_line_ideal"
    TRANSMISSION_LINE_LOSSY = "transmission_line_lossy"
    CPL_LINE = "cpl_line"   # Coupled Multiconductor Line
    TXL_LINE = "txl_line"   # Single Lossy Transmission Line
    URC_LINE = "urc_line"   # Uniformly Distributed RC Line

    # Subcircuits and extended models
    SUBCIRCUIT = "subcircuit"
    XSPICE_MODEL = "xspice_model"
    VERILOG_A_MODEL = "verilog_a_model"
    VOLTAGE_SWITCH = "voltage_switch"
    CURRENT_SWITCH = "current_switch"


    @classmethod
    def from_string(cls, name : str, base_only : bool):
        # SPICE standard provides that instance component name first letter indicates the component category
        if not name:
            print("[ComponentCategory::from_string] Missing component name\n")
            return None

        target = name[0].upper()
        if target == 'R':
            return [ComponentCategory.RESISTOR, "passive"]
        elif target == 'C':
            return [ComponentCategory.CAPACITOR, "passive"]
        elif target == 'L':
            return [ComponentCategory.INDUCTOR, "passive"]
        elif target == 'K':
            return [ComponentCategory.MUTUAL_INDUCTOR, "passive"]
        elif target == 'M':
            return [ComponentCategory.MOSFET, "active"]
        elif target == 'Q':
            return [ComponentCategory.BJT, "active"]
        elif target == 'J':
            return [ComponentCategory.JFET, "active"]
        elif target == 'Z':
            return [ComponentCategory.MESFET, "active"]
        elif target == 'D':
            return [ComponentCategory.DIODE, "active"] # from a physical perspective it's passive, but treated as active by fault injection techniques
        elif target == 'V':
            return [ComponentCategory.VOLTAGE_SOURCE, "active"]
        elif target == 'I':
            return [ComponentCategory.CURRENT_SOURCE, "active"]
        elif target == 'B':
            return [ComponentCategory.BEHAVIORAL_SOURCE, "active"]
        elif target == 'E':
            return [ComponentCategory.VCVS, "active"]
        elif target == 'G':
            return [ComponentCategory.VCCS, "active"]
        elif target == 'F':
            return [ComponentCategory.CCCS, "active"]
        elif target == 'H':
            return [ComponentCategory.CCVS, "active"]
        elif target == 'T':
            return [ComponentCategory.TRANSMISSION_LINE_IDEAL, "passive"]
        elif target == 'O':
            return [ComponentCategory.TRANSMISSION_LINE_LOSSY, "passive"]
        elif target == 'P':
            return [ComponentCategory.CPL_LINE, "passive"]
        elif target == 'Y':
            return [ComponentCategory.TXL_LINE, "passive"]
        elif target == 'U':
            return [ComponentCategory.URC_LINE, "passive"]
        elif target == 'X':
            if not base_only:
                return [ComponentCategory.SUBCIRCUIT, "hybrid"]
            else:
                next_name = name[1:]
                if next_name.startswith("_") or next_name.startswith("."):
                    next_name = next_name[1:]
                return cls.from_string(next_name, base_only)
        elif target == 'A':
            if not base_only:
                return [ComponentCategory.XSPICE_MODEL, "hybrid"]
            else:
                next_name = name[1:]
                if next_name.startswith("_") or next_name.startswith("."):
                    next_name = next_name[1:]
                return cls.from_string(next_name, base_only)
        elif target == 'N':
            if not base_only:
                return [ComponentCategory.VERILOG_A_MODEL, "hybrid"]
            else:
                next_name = name[1:]
                if next_name.startswith("_") or next_name.startswith("."):
                    next_name = next_name[1:]
                return cls.from_string(next_name, base_only)
        elif target == 'S':
            return [ComponentCategory.VOLTAGE_SWITCH, "passive"]
        elif target == 'W':
            return [ComponentCategory.CURRENT_SWITCH, "passive"]


    # [U2][U3] Process-corner table: (% deviation of the MIN corner, % deviation of the MAX corner) from typical.
    # Rules 3.2d/3.2e (pp. 42-43): the deviation to use is that of the PDK PROCESS CORNER from typical.
    # The defaults are the values used so far by the tool: they are NOT taken from the PDK, and Table E.3 (Annex E,
    # p. 86) is an example with its own process (and gives W/L, not W and L separately). Replace them with the PDK
    # values through the manifest key "pdk_corners", e.g.: {"mosfet": {"vth0": [-34, 14]}, "resistor": {"*": [-20, 20]}}
    # "*" = any parameter of that category.
    # (the tables are at module level, _DEFAULT_PDK_CORNERS / _PDK_CORNERS: inside an Enum they would become members)


    @classmethod
    def configure_corners(cls, overrides : dict):
        # [U3] Overrides the defaults with the PDK corners declared in the manifest (asymmetric values are allowed)
        _PDK_CORNERS.clear()
        _PDK_CORNERS.update(copy.deepcopy(_DEFAULT_PDK_CORNERS))
        for cat, params in (overrides or {}).items():
            table = _PDK_CORNERS.setdefault(str(cat).lower(), {})
            for p, (pct_min, pct_max) in params.items():
                table[str(p).lower()] = (float(pct_min), float(pct_max))


    @classmethod
    def get_corner_value(cls, category, dev_dir : str, typical_value : float, params : List[str], param_name : Optional[str] = None):

        if dev_dir is None or (dev_dir != "MIN" and dev_dir != "MAX"):
            raise ValueError(f"[ComponentCategory::get_corner_value] {dev_dir} is not a valid deviation direction. Only 'MIN' and 'MAX' are admitted\n")

        table = _PDK_CORNERS.get(category.value)
        if table is None:
            print(f"[ComponentCategory::get_corner_value] Support for category {category} is still under development\n")
            return (None, None)

        # [U2] The corner depends on the parameter BEING DEVIATED (param_name). Before, for the MOSFETs, the
        #      branch was chosen on the parameters PRESENT in the component (params): having W and L, every
        #      parameter (vth0 and tox included) received the ±27.5% of W/L.
        key = str(param_name).lower() if param_name is not None else None
        if key is not None and key in table:
            pct_min, pct_max = table[key]
        elif "*" in table:
            pct_min, pct_max = table["*"]
        else:
            print(f"[ComponentCategory::get_corner_value] No PDK corner defined for parameter '{param_name}' of category {category.value}\n")
            return (None, None)

        pct = pct_min if dev_dir == "MIN" else pct_max
        # [U1] Signed deviation of the direction actually applied ("-27.5%" for MIN, "+27.5%" for MAX).
        #      Before it was "±27.5%" for both: ambiguous, since each parametric defect deviates in one
        #      direction only (Rules 3.2d/3.2e, Rec. 3.2r). Plain ASCII characters only: no more "\u00b1" in the JSON.
        deviation_corner = f"{pct:+.1f}%"
        return (deviation_corner, typical_value * (1.0 + pct / 100.0))


class ComponentCategorizer:

    @classmethod
    def get_category(cls, component : edacurry.Component, base_only : bool = False):
        if component is None:
            print("[ComponentCategory::get_category] Missing component name\n")
            return None
        return ComponentCategory.from_string(component.name, base_only)

    @classmethod
    def get_pdk_corner_value(cls, category : ComponentCategory, dev_dir : str, typical_value : float, params : List[str], param_name : Optional[str] = None):
        return ComponentCategory.get_corner_value(category, dev_dir, typical_value, params, param_name)

    @classmethod
    def calculate_defective_param_value(cls, typical_value: float, pdk_corner_value: float, dev_dir: str, df_pdk: float = 2.0) -> float:
        """
        Calculates the defective parameter value according to IEEE Std 2427-2025 Rules 3.2d, 3.2e and Recommendation 3.2q.
        [U8] The rules distinguish an "increase in magnitude" from a "decrease in magnitude" (pp. 42-43), not MAX/MIN:
             the formula is now chosen by comparing |corner| with |typical|, so it stays correct for negative
             parameters (e.g. PMOS Vth0) and for asymmetric corners. dev_dir is only validated.
        - Rule 3.2d (increase in magnitude):
          defective_value = typical_value + (pdk_corner_value - typical_value) * DF_PDK
        - Rule 3.2e (decrease in magnitude), in magnitude, keeping the sign (Rule 3.2c, Note 4):
          |defective_value| = max(|typical| - |corner - typical| * DF_PDK, |corner| / DF_PDK)
        """
        if dev_dir not in ("MIN", "MAX"):
            raise ValueError(f"[ComponentCategorizer::calculate_defective_param_value] Invalid deviation direction '{dev_dir}'")

        deviation = pdk_corner_value - typical_value
        if abs(pdk_corner_value) >= abs(typical_value):
            # Rule 3.2d (p. 42)
            return typical_value + deviation * df_pdk

        # Rule 3.2e (p. 43)
        sign = -1.0 if typical_value < 0 else 1.0
        magnitude = max(abs(typical_value) - abs(deviation) * df_pdk, abs(pdk_corner_value) / df_pdk)
        return sign * magnitude