# @author: Christian Checchetti (chris22checchetti@gmail.com)
# utility defines a set of enumerations and useful components

from enum import Enum, StrEnum
from typing import List, Optional
import hashlib
import re

import sys
from pathlib import Path
edacurry_exec_path = Path(__file__).resolve().parent.parent.parent.parent/"build"
sys.path.append(str(edacurry_exec_path))
import edacurry

from collections import defaultdict


def dut_subckt_names(manifest: dict) -> set:
    """Names of the subcircuits whose elements are enumerated. 'dut_subckts' is set by the tool for a hierarchical
    DUT (one copy per instance, see hierarchy.py); otherwise 'dut' is used, as a name or a list of names.
    A set gives exact matches: with a string, 'name in manifest["dut"]' was a substring test."""
    duts = manifest.get("dut_subckts") or manifest["dut"]
    if isinstance(duts, str):
        duts = [duts]
    return set(duts)


# Merge of parallel equivalent elements (Permission 3.1x): 'kept' stands for 'count' elements. Its parameter M tells how
# many components are merged (Rule 3.1l); an M that the element already had is multiplied.
def set_merged_multiplier(kept, count : int):
    parameters = kept.parameters
    found_M = False
    for parameter in parameters:
        if parameter.type == edacurry.ParameterType.param_assign:
            # A positional value (`R1 a b 1k`) has no name.
            if isinstance(parameter.left, edacurry.Identifier) and parameter.left.name.lower() == 'm':
                existing_m = ParamValueAnalyzer.get_param_info(parameter.right)
                base_m = int(existing_m) if existing_m is not None else 1
                parameter.right = edacurry.Double(base_m * count)
                found_M = True
    if not found_M:
        parameters.append(edacurry.Parameter(edacurry.Identifier("M"), edacurry.Double(count), edacurry.ParameterType.param_assign))


# Repeats on a circuit just read from the netlist the merges that Optimizer.optimize_merge made on the circuit of the
# defect universe ('merge_plan': {subcircuit: [{"element": kept element, "removed": [elements merged into it]}]}).
# The defects are injected into a circuit prepared in this way, so that the defect universe, the golden simulation and
# every defective netlist describe the same circuit: the same steps on the same netlist give the same elements.
def apply_merge_plan(circuit, merge_plan : dict):
    for subckt_name, groups in (merge_plan or {}).items():
        subckt = edacurry.find_subckt(circuit, subckt_name)
        if subckt is None:
            raise ValueError(f"[apply_merge_plan] Unable to find subckt {subckt_name}\n")
        for group in groups:
            kept = edacurry.find_component(subckt, group["element"])
            removed = [edacurry.find_component(subckt, name) for name in group["removed"]]
            if kept is None or None in removed:
                raise ValueError(f"[apply_merge_plan] Unable to find the elements merged into {group['element']} in {subckt_name}\n")
            for component in removed:
                subckt.content.remove(component)
            set_merged_multiplier(kept, len(removed) + 1)


# Value of a resistor, capacitor or inductor written without a name, as in "R1 a b 10k": (name, index), where name is
# the name under which the tool knows that value ('r', 'c' or 'l') and index the position of the value among the
# parameters of the element. It is the first value without a name on the instance line: the values that SPICE dialects
# allow after it without a name are temperature coefficients. (None, None) for another element type, for an element
# that gives the value by name, and when the first unnamed value is not a number (an expression, which the tool does
# not evaluate): such an element keeps the default weights and has no parametric defect.
# The defect universe (Optimizer.get_structure) and the injection (ParametricModel.inject) both use this function, so
# that the parametric defect changes the same value that set the weights.
def positional_value(component):
    category = ComponentCategory.from_string(str(component.name), True)
    name = {ComponentCategory.RESISTOR: "r", ComponentCategory.CAPACITOR: "c",
            ComponentCategory.INDUCTOR: "l"}.get(category[0] if category else None)
    if name is None:
        return None, None
    first = None
    for index, parameter in enumerate(component.parameters):
        left = ParamValueAnalyzer.get_param_info(parameter.left)
        if isinstance(left, str) and left.lower() == name:
            return None, None
        if first is None and parameter.left is None:
            first = index
    if first is None:
        return None, None
    value = ParamValueAnalyzer.get_param_info(component.parameters[first].right)
    if isinstance(value, bool) or not isinstance(value, (int, float)):
        return None, None
    return name, first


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

"""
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
            return cls.OTHER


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
            return cls.OTHER
"""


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
    _technical_reason: Optional[str]                                # if undetectable must be specified
    _0_weight_justification: Optional[str]                          # the reason behind a 0 weighted element must be
                                                                    # provided (Rule 3.1m)
    _detection_status: DetectionStatus                              # defect detection status. Default is unsimulated (Rule 3.3f)
    _suggested_remediation: Optional[str]                           # suggestions to detect undetectable defects

    # Fields written by the Analyzer after the campaign. They are separate from the fields above so that the files
    # read by other scripts keep their keys: see get_info().
    _unknown_cause: Optional[str]                                   # "simulator", "computer" or "test" for an unknown
                                                                    # status, decided by the tool (Recommendation 3.3m)
    _unknown_detail: Optional[str]                                  # the evidence for the cause (message of the log)
    _unsimulated_detail: Optional[str]                              # why a simulation was not attempted (Rule 3.3f)
    _reason_code: Optional[str]                                     # reason of an applied potentially/structurally
                                                                    # undetectable label (closed lists of Rules 3.4d, e)
    _category_explanation: Optional[str]                            # explanation that some of those reasons require
    _label_source: Optional[str]                                    # "engineer" or "llm": who wrote the triage file
    _label_status: Optional[str]                                    # what the tool did with the triage file
    _label_note: Optional[str]                                      # why a triage file was not applied
    _llm_generated_text: bool                                       # True if the record carries text written by an LLM
    _llm_review_status: Optional[str]                               # review state of that text (see review.py)
    _pending_llm_proposal: Optional[dict]                           # LLM proposal that no person has confirmed yet
    _reviewer: Optional[str]                                        # who confirmed or rejected the LLM proposal
    _reviewer_note: Optional[str]                                   # note of the reviewer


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
            if weight == 0:
                if zero_weight_justification:
                    self._0_weight_justification = zero_weight_justification
                else:
                    raise Exception("the reason behind a zero-weighted defect must be provided\n")
            else:
                self._0_weight_justification = zero_weight_justification
            self._detection_status = DetectionStatus.UNSIMULATED
            self._suggested_remediation = None
            self.reset_analysis()
        except (Exception) as e:
            raise Exception(f"[DefectRecord] Initialization error: {e}\n")


    # Back to the state before any analysis: default status "unsimulated" (Rule 3.3f, NOTE 2) and no label. The
    # Analyzer calls it first, so that analysing the same universe twice gives the same records.
    def reset_analysis(self):
        self._detection_status = DetectionStatus.UNSIMULATED
        self._undetectability_reason = None
        self._technical_reason = None
        self._suggested_remediation = None
        self._unknown_cause = None
        self._unknown_detail = None
        self._unsimulated_detail = None
        self._reason_code = None
        self._category_explanation = None
        self._label_source = None
        self._label_status = None
        self._label_note = None
        self._llm_generated_text = False
        self._llm_review_status = None
        self._pending_llm_proposal = None
        self._reviewer = None
        self._reviewer_note = None
        self._simulation_pass = None
        self._second_pass_reason = None
        self._first_pass_status = None


    # Which simulation the status comes from: 1, or 2 for a defect of the second pass of the campaign (second_pass.py).
    # For those: why the defect was selected ("model:<name>", "unknown:<cause>") and what the first pass had found.
    def set_simulation_pass(self, simulation_pass : int, reason : Optional[str] = None, first_pass_status : Optional[str] = None):
        self._simulation_pass = simulation_pass
        self._second_pass_reason = reason
        self._first_pass_status = first_pass_status


    def set_technical_reason(self, reason : str):
        self._technical_reason = reason


    def set_detection_status(self, status : DetectionStatus):
        self._detection_status = status


    def get_detection_status(self):
        return self._detection_status


    def set_suggested_remediation(self, remediation : str):
        self._suggested_remediation = remediation


    def set_undetectability_reason(self, undetectability_reason : str):
        self._undetectability_reason = TechnicalReason.from_str(undetectability_reason)


    def get_undetectability_reason(self) -> Optional[str]:
        return self._undetectability_reason.value if self._undetectability_reason else None


    # Cause of an "unknown" status, one of UNKNOWN_CAUSES, with the evidence found in the saved result. The tool
    # decides it from the run (Recommendation 3.3m and its NOTE): no label can change it.
    UNKNOWN_CAUSES = ("simulator", "computer", "test")

    def set_unknown_cause(self, cause : str, detail : Optional[str] = None):
        if cause not in self.UNKNOWN_CAUSES:
            raise ValueError(f"'{cause}' is not a cause of an unknown status: use one of {self.UNKNOWN_CAUSES}")
        self._unknown_cause = cause
        self._unknown_detail = detail


    def get_unknown_cause(self) -> Optional[str]:
        return self._unknown_cause


    def set_unsimulated_detail(self, detail : Optional[str]):
        self._unsimulated_detail = detail


    # Reason, from the closed lists of Rules 3.4d and 3.4e, of the label set with set_undetectability_reason(), and
    # the explanation that some reasons require. Checking the code against the lists is the caller's job (review.py).
    def set_reason_code(self, reason_code : Optional[str], category_explanation : Optional[str] = None):
        self._reason_code = reason_code
        self._category_explanation = category_explanation or None


    def get_reason_code(self) -> Optional[str]:
        return self._reason_code


    # Who wrote the triage file of this defect and what the tool did with it
    def set_label_info(self, source : Optional[str], status : Optional[str], note : Optional[str] = None):
        self._label_source = source
        self._label_status = status
        self._label_note = note


    LLM_REVIEW_STATUSES = ("unreviewed", "confirmed", "rejected", "rejected_by_tool", "accepted_without_review")

    # Every record that carries text written by an LLM says so, with the state of its review by a person
    def set_llm_provenance(self, llm_generated_text : bool, review_status : Optional[str]):
        if review_status is not None and review_status not in self.LLM_REVIEW_STATUSES:
            raise ValueError(f"'{review_status}' is not a review status: use one of {self.LLM_REVIEW_STATUSES}")
        self._llm_generated_text = bool(llm_generated_text)
        self._llm_review_status = review_status


    def set_pending_llm_proposal(self, proposal : Optional[dict]):
        self._pending_llm_proposal = dict(proposal) if proposal else None


    def get_pending_llm_proposal(self) -> Optional[dict]:
        return self._pending_llm_proposal


    def set_review(self, reviewer : Optional[str], reviewer_note : Optional[str]):
        self._reviewer = reviewer or None
        self._reviewer_note = reviewer_note or None


    def get_type(self) -> DefectType:
        return self._type


    def get_weight(self) -> float:
        return self._weight


    def get_info(self):
        undet_reason = None
        if self._undetectability_reason:
            undet_reason = self._undetectability_reason.value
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
            "technical_reason": self._technical_reason,
            "suggested_remediation": self._suggested_remediation,
            # Keys added after the existing ones, which keep their names, order and meaning
            "unknown_cause": self._unknown_cause,
            "unknown_detail": self._unknown_detail,
            "unsimulated_detail": self._unsimulated_detail,
            "reason_code": self._reason_code,
            "category_explanation": self._category_explanation,
            "label_source": self._label_source,
            "label_status": self._label_status,
            "label_note": self._label_note,
            "llm_generated_text": self._llm_generated_text,
            "llm_review_status": self._llm_review_status,
            "pending_llm_proposal": self._pending_llm_proposal,
            "reviewer": self._reviewer,
            "reviewer_note": self._reviewer_note,
            "simulation_pass": self._simulation_pass,
            "second_pass_reason": self._second_pass_reason,
            "first_pass_status": self._first_pass_status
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
        try:
            self._ok_to_optimize = self._manifest_file["perform_optimization"]
        except KeyError:
            print("[Optimizer] Initialization error: missing 'perform_optimization' parameter in the manifest file. False assumed as default\n")
            self._ok_to_optimize = {
                "merge": False,
                "collapse": False
            }


    # Parameters that set the weights of an element without being principal parameters: the area of a diode or a BJT
    # (DefectEngine._area_weights). They reach the defect universe and the merge signature, but get no parametric defect.
    weight_parameters = {
        "diode": ["area"],
        "bjt": ["area"]
    }

    def _is_really_a_param(self, param_tuple : tuple, comp_name : str):
        comp_category = ComponentCategory.from_string(comp_name, True)[0].value
        target_parameters = {
            "resistor": ["r", "value", "l", "w", "rhs"],
            "capacitor": ["c", "cap", "area", "tox", "thick"],
            "inductor": ["l"],
            "diode": ["is"],
            "mosfet": ["w", "l", "vth0", "tox", "thick"],
            "mesfet": ["vt0", "beta", "alpha", "lambda", "rd", "rs", "is"],
            "jfet": ["vto", "vt0", "beta", "lambda", "rd", "rs", "is", "cgs", "cgd"],
            "bjt": ["is", "bf", "vaf", "rb", "rc", "re", "cje", "cjc"]
        }
        # Parameters without a name (e.g. "DC 0" in "V1 a b DC 0") and categories without principal parameters
        # (e.g. independent sources) are not principal parameters
        if param_tuple[0] is None:
            return False
        name = param_tuple[0].lower()
        return (name == "m" or name in target_parameters.get(comp_category, ())
                or name in self.weight_parameters.get(comp_category, ()))


    @staticmethod
    def _name_positional_area(comp_name : str, params : list, master : str = "") -> list:
        """A diode or a BJT can give its area as the first value without a name after its model, as in
        "Q1 c b e qmod 8" (SPICE syntax). Name that value 'area', unless the element has an 'area=' parameter.
        The parser puts the model in the master; in a tree whose model is still among the parameters, it is the
        last identifier without a value, and a value before it (e.g. a numeric node) is left alone."""
        if comp_name[:1].upper() not in ("D", "Q"):
            return params
        if any(isinstance(name, str) and name.lower() == "area" for name, _ in params):
            return params
        named = list(params)
        after_model = bool(master)
        for i, (name, value) in enumerate(named):
            if isinstance(name, str) and value is None:
                after_model = True          # an identifier without a value: the model (or a misread node)
            elif name is None and after_model and isinstance(value, (int, float)):
                named[i] = ("area", value)
                break
        return named


    def get_structure(self):

        structure = []
        dut_names = dut_subckt_names(self._manifest_file)

        for cont in self._circuit.content:
            # Analyze only the design under test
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
                    extracted_params = []
                    for parameter in component.parameters:
                        # Collect parameters based on their type
                        #parameters.append((ParamValueAnalyzer.get_param_info(parameter.left), ParamValueAnalyzer.get_param_info(parameter.right)))
                        extracted_params.append((ParamValueAnalyzer.get_param_info(parameter.left),ParamValueAnalyzer.get_param_info(parameter.right)))
                    # The value of a resistor, capacitor or inductor is usually written without a name ("R1 a b 10k"):
                    # it gets the name of the principal parameter, so that it sets the weights and has parametric
                    # defects like a value written as "r=10k"
                    value_name, value_index = positional_value(component)
                    if value_name is not None:
                        extracted_params[value_index] = (value_name, extracted_params[value_index][1])
                    parameters = []
                    for extracted_param in self._name_positional_area(str(component.name), extracted_params, comp_master or ""):
                        # Check if param ia really a param for the given component
                        if self._is_really_a_param(extracted_param, str(component.name)):
                            parameters.append(extracted_param)

                    parameters = tuple(parameters)
                    signatures.append((comp_master, nodes, parameters))
                    components.append(component)
                structure.append((cont, components, signatures))

        return structure


    # Two elements are merged only if they are the same element apart from the name: same type, nodes in the same
    # order, master and parameters, principal or not, with or without a name. The rest of the instance line, as
    # written, is compared: the element signature of get_structure keeps the principal parameters only, so that e.g. a
    # resistor and a capacitor on the same nodes, each with a value without a name, would look alike.
    @staticmethod
    def _merge_key(component):
        name = str(component.name)
        category = ComponentCategory.from_string(name, True)
        line = edacurry.write_eldo(component).split(None, 1)
        return (category[0] if category else name[:1].upper(), line[1].strip() if len(line) > 1 else "")


    def optimize_merge(self) -> edacurry.Circuit:

        print("[Optimizer::optimize_merge] Optimizing circuit...")

        if not self._ok_to_optimize.get("merge", False):
            print("[Optimizer::optimize_merge] No optimization operation has been required. Nothing to do\n")
            return self._circuit

        structure = self.get_structure()
        has_been_optimized = False
        merged_elements = {}        # "<subcircuit>.<element>": number of design-intent elements merged into it
        merge_plan = {}             # subcircuit: [{"element": kept element, "removed": [elements merged into it]}]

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
                for component in components:
                    equivalent_components.setdefault(self._merge_key(component), []).append(component)
                equivalent_components = {key: group for key, group in equivalent_components.items() if len(group) > 1}

                # If no components can be merged, skip
                if len(equivalent_components) > 0:
                    print(f"[Optimizer::optimize_merge] Optimizing {subckt_name}...")
                    for signature in equivalent_components:
                        group = equivalent_components[signature]
                        eq_comp = len(group)
                        merged_elements[f"{subckt_name}.{group[0].name}"] = eq_comp
                        merge_plan.setdefault(subckt_name, []).append({"element": str(group[0].name), "removed": [str(c.name) for c in group[1:]]})
                        # Remove equivalent components
                        for component in group[1:]:
                            subckt.content.remove(component)
                        # Adjust M parameter to indicate how many components are merged (Rule 3.1l)
                        set_merged_multiplier(group[0], eq_comp)
                    has_been_optimized = True
                    print("[Optimizer::optimize_merge] Done\n")
            else:
                print(f"[Optimizer::optimize_merge] Optimizer for {element_type} is still under development\n")

        if has_been_optimized:
            # Save the optimized netlist file
            optimized_dir = Path(__file__).resolve().parent.parent/"optimized netlists"
            Path(optimized_dir).mkdir(parents=True, exist_ok=True)
            optimized_filename = str(self._circuit_filename).split("/")[-1]
            optimized_filename = f"{optimized_dir}/optimized_{optimized_filename}"
            with open(optimized_filename, "w") as f:
                f.write(edacurry.write_eldo(self._circuit))

            # The defect universe is built on the merged circuit: the manifest tells the defect engine which elements
            # the tool merged (Rule 3.1l) and how to repeat the merges on the netlist before a defect is injected (see
            # apply_merge_plan), so that universe, golden simulation and defective netlists describe the same circuit.
            # The saved netlist is for the user: read back, it has the same elements with some values written in
            # another form (e.g. 4e-07 for 400n).
            self._manifest_file["merged_elements"] = merged_elements
            self._manifest_file["merge_plan"] = merge_plan
            self._manifest_file["merged_netlist"] = optimized_filename

            print(f"[Optimizer::optimize_merge] Circuit has been optimized and the netlist file has been saved in {optimized_dir}\n")
        else:
            print(f"[Optimizer::optimize_merge] Nothing to do")

        return self._circuit


    # Analyses the data inside the universe details and collapses equivalent defects (IEEE 2427 Rec. 3.1t & Rule 3.5a):
    # - the opens in the two terminals of a two-terminal element (Recommendation 3.1t);
    # - the shorts between pairs of terminals of one element that are on the same pair of nodes, e.g. D-S and G-S of
    #   a diode-connected MOSFET: one short site (Rule 3.1b) and one topology (Recommendation 3.2p).
    # The first defect of each group stands for the group: it takes the sum of the weights (Rule 3.5a), the number of
    # collapsed defects ('collapsed') and their list ('collapsed_from'). The others stay in the Defect Universe Details
    # with weight 0, the identifier of the defect that stands for them ('collapsed_into') and that justification.
    # Defects with weight 0 (terminals on one node, defects excluded on purpose: Rule 3.1m) are never collapsed.
    # node_of(cell, node) gives the node of the design behind the local node of a cell (hierarchical DUT); by default
    # the local name.
    def optimize_collapse(self, universe_details : dict, node_of=None):
        print("[Optimizer::optimize_collapse] Collapsing equivalent defects...")
        # Check if optimization is requested
        if not self._ok_to_optimize.get("collapse", False):
            print("[Optimizer::optimize_collapse] No optimization operation has been required. Nothing to do\n")
            return universe_details

        if node_of is None:
            node_of = lambda cell, node: node

        dipole_categories = {
            ComponentCategory.RESISTOR.value,
            ComponentCategory.INDUCTOR.value,
            ComponentCategory.CAPACITOR.value,
            ComponentCategory.DIODE.value
        }

        for content in universe_details:
            # Group the defects of each element (instance names are unique in a subcircuit); excluded elements have
            # a record without defects
            groups = {}
            for d in universe_details[content]:
                if d.get("No_2427_defect", False) or not d.get("weight"):
                    continue
                if d["defect_type"] == DefectType.OPEN and d["component_category"] in dipole_categories:
                    # Opens of a two-terminal element, separately for the open in one of its M parallel devices and
                    # for the open of the whole instance (see DefectEngine)
                    key = (d["defect_instance"], "open", d.get("open_scope"))
                elif d["defect_type"] == DefectType.SHORT:
                    key = (d["defect_instance"], "short", frozenset((node_of(content, d["n1"]), node_of(content, d["n2"]))))
                else:
                    continue
                groups.setdefault(key, []).append(d)

            for key, group in groups.items():
                if len(group) < 2:
                    continue
                # Apply weight summation to the first defect and zero-out the collapsed equivalents
                first = group[0]
                first["collapsed_from"] = [{"defect_id": d["defect_id"], "terminals": d.get("terminals"), "weight": d["weight"]}
                                           for d in group]
                # An open in one of M parallel devices already stands for M opens (Recommendation 3.1u)
                first["collapsed"] = sum(d.get("collapsed") or 1 for d in group)
                first["weight"] = sum(d["weight"] for d in group)
                for d in group[1:]:
                    d["weight"] = 0
                    d["collapsed"] = None
                    d["collapsed_into"] = first["defect_id"]
                    if key[1] == "open":
                        d["z_w_j"] = "Defect has been collapsed"
                    else:
                        d["z_w_j"] = (f"Defect has been collapsed into {first['defect_id']}: the terminals {'-'.join(d.get('terminals') or [])} "
                                      f"are on the same pair of nodes as the terminals {'-'.join(first.get('terminals') or [])}")

        print("[Optimizer::optimize_collapse] Done")
        return universe_details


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


    @classmethod
    def get_corner_value(cls, category, dev_dir : str, typical_value : float, params : List[str]):

        if dev_dir is None or (dev_dir != "MIN" and dev_dir != "MAX"):
            raise ValueError(f"[ComponentCategory::get_corner_value] {dev_dir} is not a valid deviation direction. Only 'MIN' and 'MAX' are admitted\n")

        # IEEE Std 2427-2025 Annex E (Table E.3): standard ±25% process corner assumption for general principal parameters
        if category in (
            ComponentCategory.RESISTOR,
            ComponentCategory.CAPACITOR,
            ComponentCategory.INDUCTOR,
            ComponentCategory.DIODE,
            ComponentCategory.BJT,
            ComponentCategory.MESFET,
            ComponentCategory.JFET
        ):
            deviation_corner = "±25%"
            if dev_dir == "MIN":
                return (deviation_corner, typical_value * 0.75)
            elif dev_dir == "MAX":
                return (deviation_corner, typical_value * 1.25)

        elif category == ComponentCategory.MOSFET:
            w_param = None
            l_param = None
            tox_param = None
            vth0_param = None

            if params is not None:
                for param in params:
                    if param is not None:
                        if param[0].lower() == "w":
                            w_param = param
                        elif param[0].lower() == "l":
                            l_param = param
                        elif param[0].lower() == "tox" or param[0].lower() == "thick":
                            tox_param = param
                        elif param[0].lower() == "vth0":
                            vth0_param = param

            # Different according to the parameter (IEEE Std 2427-2025 Table E.3)
            if w_param is None and l_param is None and tox_param is None and vth0_param is None:
                raise ValueError("[ComponentCategory::get_corner_value] Missing param values for MOSFET\n")
            if w_param is not None and l_param is not None:
                deviation_corner = "±27.5%"
                if dev_dir == "MIN":
                    return (deviation_corner, typical_value * 0.725)
                elif dev_dir == "MAX":
                    return (deviation_corner, typical_value * 1.275)
            elif vth0_param is not None:
                deviation_corner = "±13.5%"
                if dev_dir == "MIN":
                    return (deviation_corner, typical_value * 0.865)
                elif dev_dir == "MAX":
                    return (deviation_corner, typical_value * 1.135)
            elif tox_param is not None:
                deviation_corner = "±10%"
                if dev_dir == "MIN":
                    return (deviation_corner, typical_value * 0.9)
                elif dev_dir == "MAX":
                    return (deviation_corner, typical_value * 1.10)
            else:
                print(f"[ComponentCategory::get_corner_value] Support for parameter is still under development\n")
                return (None, None)

        else:
            print(f"[ComponentCategory::get_corner_value] Support for category {category} is still under development\n")
            return (None, None)


class ComponentCategorizer:

    @classmethod
    def get_category(cls, component : edacurry.Component, base_only : bool = False):
        if component is None:
            print("[ComponentCategory::get_category] Missing component name\n")
            return None
        return ComponentCategory.from_string(component.name, base_only)

    @classmethod
    def get_pdk_corner_value(cls, category : ComponentCategory, dev_dir : str, typical_value : float, params : List[str]):
        return ComponentCategory.get_corner_value(category, dev_dir, typical_value, params)

    @classmethod
    def calculate_defective_param_value(cls, typical_value: float, pdk_corner_value: float, dev_dir: str, df_pdk: float = 2.0) -> float:
        """
        Calculates the defective parameter value according to IEEE Std 2427-2025 Rules 3.2d, 3.2e and Recommendation 3.2q.
        - Rule 3.2d (Increase in magnitude / MAX):
          defective_value = typical_value + (pdk_corner_value - typical_value) * DF_PDK
        - Rule 3.2e (Decrease in magnitude / MIN):
          defective_value = max(typical_value - (typical_value - pdk_corner_value) * DF_PDK, pdk_corner_value / DF_PDK)
        """
        if dev_dir == "MAX":
            return typical_value + (pdk_corner_value - typical_value) * df_pdk
        elif dev_dir == "MIN":
            if typical_value >= 0:
                val1 = typical_value - (typical_value - pdk_corner_value) * df_pdk
                val2 = pdk_corner_value / df_pdk
                return max(val1, val2)
            else:
                # Preserve negative sign for negative parameters (Rule 3.2c Note 4 / Rule 3.2d Example 2)
                val1 = typical_value - (typical_value - pdk_corner_value) * df_pdk
                val2 = pdk_corner_value / df_pdk
                return min(val1, val2)
        else:
            raise ValueError(f"[ComponentCategorizer::calculate_defective_param_value] Invalid deviation direction '{dev_dir}'")