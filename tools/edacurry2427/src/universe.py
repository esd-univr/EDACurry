# @author: Christian Checchetti (chris22checchetti@gmail.com
# The universe class analyses the circuit and provide the defect universe details and the defect universe

from .utility import Optimizer, ComponentCategorizer, ComponentCategory, DefectType
from .models import DefectModel, OpenModel, OpenGateModel, ShortModel, ParametricModel

import sys
from pathlib import Path
edacurry_exec_path = Path(__file__).resolve().parent.parent.parent.parent/"build"
sys.path.append(str(edacurry_exec_path))
import edacurry

from typing import List
import math


# =============================================================================================
# Constants for the weighting algorithm of hard defects.
# Source: IEEE Std 2427-2025, Annex E (informative), E.2 "Algorithm for weighting hard defects"
# The weighting methodology must be declared in the Defect Coverage Summary (Rule 3.5b).
# =============================================================================================
UM = 1e-6                                   # 1 µm in metres: the netlist W/L are in metres
SHORT_WEIGHT_ANY_TO_BULK = 1.0              # Annex E.2: "any-to-bulk short  1" (not multiplied by M, see D41 = 350 + 1)
DS_SHORT_DS_FACTOR = 0.35                   # Annex E.2: "Drain-source short  (total Width) / Length x 0.35"
DS_SHORT_MAX_L = 2e-6                       # Rule 3.1m, Example 2 (p. 32)
DS_LONG_GATE_ZWJ = ("Source-drain shorts are assigned a weight of 0 in this design for transistors with gates "
                    "longer than 2 µm, since defects larger than 1.5 µm are not considered reasonably likely")
CAP_DESIGN_INTENT_MIN = 20e-15              # Annex E.2: threshold C >= 20 fF / C < 20 fF
CAP_SHORT_REF_DESIGN = 100e-15              # Annex E.2: "capacitance / 100 fF (design-intent capacitors)"
CAP_SHORT_REF_PARASITIC = 50e-15            # Annex E.2: "capacitance / 50 fF (parasitics between interconnects)"

#Pairs of TERMINALS (roles)
MOS_SHORT_PAIRS = (("D", "G"), ("D", "S"), ("D", "B"), ("G", "S"), ("G", "B"), ("S", "B"))
FET3_SHORT_PAIRS = (("D", "G"), ("D", "S"), ("G", "S"))

# If True, any defect with weight 0 and no justification stops the generation (Rule 3.1m)
STRICT_RULE_3_1M = True

# Direction of the element "characteristic performance" for each principal parameter (+1: the performance increases when the parameter increases in magnitude, -1: it decreases).
# Rec. 3.1n: one parametric defect with "excessively high" performance and one with "excessively low".
# The standard does not prescribe how to choose the principal parameters (Rec. 3.2r, NOTE 2,): this table is the tool's choice and is declared in the Defect Coverage Summary.
#   - resistor: performance = resistance (Rec. 3.1n NOTE 1: longer L or narrower W -> higher R)
#   - capacitor: performance = capacitance (Rec. 3.1n NOTE 2: smaller area -> lower C; thicker dielectric -> lower C)
#   - MOS: performance = drive current (Annex E.3, p. 87: "MOS MIN: Vth0 +27% and W/L -55%")
#   - BJT/JFET/MESFET: performance = current gain/drive; parasitic resistances and capacitances work against it
PERFORMANCE_SIGN = {
    "resistor": {"r": 1, "value": 1, "rhs": 1, "l": 1, "w": -1},
    "capacitor": {"c": 1, "cap": 1, "area": 1, "tox": -1, "thick": -1},
    "inductor": {"l": 1},
    "diode": {"is": 1},
    "mosfet": {"w": 1, "l": -1, "vth0": -1, "tox": -1, "thick": -1},
    "bjt": {"is": 1, "bf": 1, "vaf": 1, "rb": -1, "rc": -1, "re": -1, "cje": -1, "cjc": -1},
    "mesfet": {"beta": 1, "is": 1, "alpha": 1, "vt0": 1, "lambda": -1, "rd": -1, "rs": -1},
    "jfet": {"beta": 1, "is": 1, "vto": 1, "vt0": 1, "lambda": -1, "rd": -1, "rs": -1, "cgs": -1, "cgd": -1},
}

# Terminal names by category, in the order of the SPICE nodes (Rules 3.1f2 and 3.1g4)
TERMINAL_NAMES = {
    "mosfet": ("D", "G", "S", "B"),
    "bjt": ("C", "B", "E", "S"),
    "mesfet": ("D", "G", "S"),
    "jfet": ("D", "G", "S"),
    "diode": ("A", "K"),
    "resistor": ("1", "2"),
    "capacitor": ("1", "2"),
    "inductor": ("1", "2"),
}

class IdGenerator:
    _defect_number : int

    def __init__(self):
        self._defect_number = -1


    def generate_id(self, defect_type : DefectType):

        if defect_type == DefectType.SHORT or defect_type == DefectType.OPEN:
            self._defect_number += 1
            return f"D{self._defect_number}"
        elif defect_type == DefectType.PARAMETRIC:
            self._defect_number += 1
            return f"DP{self._defect_number}"


class DefectEngine:

    _circuit : edacurry.Circuit
    _manifest_data : dict
    _optimizer : Optimizer
    _excluded_target : dict
    _dut : str
    _id_generator : IdGenerator
    _universe_details : List = []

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

    def __init__(self, circuit: edacurry.Circuit, filename : Path | str, manifest_data: dict):
        if circuit is None:
            raise ValueError("[DefectEngine] Invalid circuit")
        self._circuit = circuit
        if filename is None:
            raise ValueError("[DefectEngine] Invalid filename for initial netlist")
        self._optimizer = Optimizer(self._circuit, filename, manifest_data)
        if manifest_data is None:
            raise ValueError("[DefectEngine] No manifest provided")
        self._manifest_data = manifest_data
        try:
            self._dut = manifest_data["dut"]
        except KeyError:
            raise ValueError("[DefectEngine] Missing dut target on which to perform the analysis")
        self._dut_names = {self._dut} if isinstance(self._dut, str) else set(self._dut)
        try:
            self._excluded_target = manifest_data["excluded_target"]
        except KeyError:
            raise ValueError("[DefectEngine] Missing excluded target on which to perform the analysis")
        self._id_generator = IdGenerator()
        try:
            self._universe_details = self.process_defects()
        except Exception as e:
            raise Exception(f"[DefectEngine] Unable to analyze circuit to extract defect details: {e}")


    # Analyses circuit and extract defects metadata
    def process_defects(self):
        print("[DefectEngine::process_defects] Analysing circuit to extract defect details...")
        # Get circuit structure
        structure = self._optimizer.get_structure()

        defect_universe_raw = {} # Contains raw metadata about all the injectable defects, categorized by content

        # Metadata : retrieve possible defects only for the elements precised in the manifest
        for element in structure:
            content = element[0]
            # Check if analysis must be performed
            if content.name in self._dut_names:
                components = element[1]
                signatures = element[2]

                comp_num = len(components)
                index = 0
                defect_metadata = []
                while index < comp_num:
                    # Follow Rule 3.1m to exclude (weight 0 + justification) every component marked as excluded in the manifest file
                    excluded_reason = None
                    first_defect_idx = len(defect_metadata)

                    # Get component category
                    category = ComponentCategorizer.get_category(components[index], True)[0]
                    if category is None:
                        raise ValueError(f"[DefectEngine] Unable to determine category for component {components[index]} in {content.name}")

                    # Check if component is marked as excluded in the manifest file
                    #calculate_weight = True
                    no_2427_defect = False
                    z_w_j = None
                    excluded_components = self._excluded_entries("components")
                    if components[index].name in excluded_components:
                        no_2427_defect = True
                        z_w_j = self._exclusion_text(f"Component {components[index].name} is marked as excluded from analysis by the manifest file", excluded_components[components[index].name])

                    # Defect generation
                    # TWO-TERMINAL DIPOLE
                    if category == ComponentCategory.RESISTOR or category == ComponentCategory.CAPACITOR or category == ComponentCategory.INDUCTOR:

                        # Get nodes
                        nodes = signatures[index][1]
                        # Ignore bulk terminal
                        if len(nodes) > 2:
                            nodes = (nodes[0], nodes[1])

                        # Find parameters
                        parameters = signatures[index][2]
                        m_param = None
                        r_param = None
                        c_param = None
                        for parameter in parameters:
                            if parameter[0].lower() == "m":
                                m_param = parameter
                            if parameter[0].lower() == "r":
                                r_param = parameter
                            if parameter[0].lower() == "c":
                                c_param = parameter
                        if m_param is None:
                            m_param = ('M', 1)

                        # Find weight for short and open using formulas defined by IEEE 2427
                        calculate_weight = True
                        if no_2427_defect: calculate_weight = False
                        short_weight = 0
                        open_weight = 0

                        if calculate_weight:
                            if category == ComponentCategory.RESISTOR:
                                if r_param is not None:
                                    open_weight = float(r_param[1]) / 800
                                    short_weight = 800 / float(r_param[1])
                                else:
                                    # Default fallback value precised by the standard
                                    open_weight = 1
                                    short_weight = 1
                            elif category == ComponentCategory.CAPACITOR:
                                open_weight = 1                 # Annex E.2: "Capacitor open: 1 (per terminal)"
                                if c_param is not None:
                                    # Follow Annex E.2 to define weight according to condenser's capacity: C >= 20 fF -> C / 100 fF ; C < 20 fF -> C / 50 fF
                                    c_val = float(c_param[1])
                                    if c_val >= CAP_DESIGN_INTENT_MIN:
                                        short_weight = c_val / CAP_SHORT_REF_DESIGN
                                    else:
                                        short_weight = c_val / CAP_SHORT_REF_PARASITIC
                                else:
                                    short_weight = 1
                            elif category == ComponentCategory.INDUCTOR:
                                open_weight = 1
                                short_weight = 1

                        # Components merged during optimization or specified as merged in the DUT
                        merged = None
                        merged = m_param[1]

                        if not no_2427_defect:
                            # Short model between nodes
                            short_defect = {
                                "No_2427_defect" : no_2427_defect,
                                "component_category" : category.value,
                                "defect_type" : DefectType.SHORT,
                                "open_gate" : False,
                                #"circuit": self._circuit,
                                "defect_id" : self._id_generator.generate_id(DefectType.SHORT),
                                "defect_instance" : f"{content.name}.{components[index].name}",
                                "name" : "short_model",
                                "multiplier" : str(int(m_param[1])),
                                "weight" : short_weight * int(m_param[1]),
                                "collapsed" : None,     # not considered at this stage
                                "merged" : merged,
                                "z_w_j" : z_w_j,
                                "n1" : nodes[0],
                                "n2" : nodes[1],
                            }
                            defect_metadata.append(short_defect)

                            # Open model between nodes
                            open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                #"circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": open_weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": nodes[0],
                                "n2": nodes[0],
                                "terminal_index": 0,
                            }
                            defect_metadata.append(open_defect)

                            open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                #"circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": open_weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": nodes[1],
                                "n2": nodes[1],
                                "terminal_index": 1,
                            }
                            defect_metadata.append(open_defect)

                            # Parametric model
                            suitable_params = []
                            if category == ComponentCategory.RESISTOR:
                                # Check any matches between parameters and target params defined for the resistor
                                for parameter in parameters:
                                    if parameter[0].lower() in self.target_parameters["resistor"]:
                                        suitable_params.append(parameter)
                            elif category == ComponentCategory.CAPACITOR:
                                for parameter in parameters:
                                    if parameter[0].lower() in self.target_parameters["capacitor"]:
                                        suitable_params.append(parameter)
                            elif category == ComponentCategory.INDUCTOR:
                                for parameter in parameters:
                                    if parameter[0].lower() in self.target_parameters["inductor"]:
                                        suitable_params.append(parameter)

                            weight = 1.0
                            calculate_weight = True
                            for parameter in parameters:
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                # Parametric defects only on the principal parameters (Rec. 3.2r, Note 3) and non-principal parameters (e.g. area) are skipped
                                if str(parameter[0]).lower() == "m" or parameter not in suitable_params:
                                    continue
                                # Check if parameter is marked as excluded
                                for excluded_param in self._excluded_target["parameters"]:
                                    if excluded_param["name"] is not None and parameter[0].lower() == excluded_param[
                                        "name"].lower():
                                        calculate_weight = False
                                        weight = 0
                                        z_w_j = self._exclusion_text(f"Parameter {parameter[0]} is excluded from analysis by the manifest file", excluded_param.get("exclusion_reason"))
                                        break

                                # Check if parameter is a parasitic element
                                if calculate_weight and parameter not in suitable_params:
                                    weight = 0
                                    if parameter[0].lower() != "m":
                                        z_w_j = "Nominal value is below the specified threshold for design-intent elements and is assumed to be a parasitic element"
                                    else:
                                        z_w_j = "Multiplier parameter"

                                # For every parameter, both deviation directions have to be defined
                                # MIN
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(category, "MIN", float(parameter[1]), None, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_min = 0

                                if pdk_corner_value_min is not None:
                                    parametric_defect_min = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        "open_gate": False,
                                        #"circuit": self._circuit,
                                        "defect_id" : self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance" : f"{content.name}.{components[index].name}",
                                        "name" : "MIN",
                                        "multiplier" : str(int(m_param[1])),
                                        "weight" : weight,                      # Parametric defects have uniform weight
                                        "collapsed" : None,
                                        "merged" : merged,
                                        "z_w_j" : z_w_j,
                                        "parameter_name" : parameter[0],
                                        "typical_value" : float(parameter[1]),
                                        "deviation_corner" : deviation_corner,
                                        "pdk_corner_value" : pdk_corner_value_min
                                    }
                                    defect_metadata.append(parametric_defect_min)

                                # MAX
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_max = ComponentCategorizer.get_pdk_corner_value(category, "MAX", float(parameter[1]), None, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_max = 0

                                if pdk_corner_value_max is not None:
                                    parametric_defect_max = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        #"circuit": self._circuit,
                                        "open_gate": False,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MAX",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,
                                        "collapsed": None,
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner" : deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_max
                                    }
                                    defect_metadata.append(parametric_defect_max)

                        else:
                            record = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "z_w_j": z_w_j
                            }
                            defect_metadata.append(record)

                    # MOSFETS
                    elif category == ComponentCategory.MOSFET:

                        # Get nodes
                        nodes = signatures[index][1]
                        # nodes order: D G S B
                        drain = nodes[0]
                        gate = nodes[1]
                        source = nodes[2]
                        bulk = nodes[3]

                        calculate_weight = True
                        short_weight = 0

                        # Find parameters
                        parameters = signatures[index][2]
                        m_param = None
                        w_param = None                          # Channel width
                        l_param = None                          # Channel length
                        vth0_param = None                       # Tension
                        tox_param = None                        # Thickness of the insulating oxide layer

                        for parameter in parameters:
                            if parameter[0].lower() == "m":
                                m_param = parameter
                            if parameter[0].lower() == "w":
                                w_param = parameter
                            if parameter[0].lower() == "l":
                                l_param = parameter
                            if parameter[0].lower() == "vth0":
                                vth0_param = parameter
                            if parameter[0].lower() == "tox" or parameter[0].lower() == "thick":
                                tox_param = parameter

                        if m_param is None:
                            m_param = ('M', 1)

                        if w_param is None:
                            print(f"[DefectEngine::process_defects] Channel width parameter not found for component {components[index].name}. Ignored from the defect universe\n")
                            index += 1          # (Prevent an infinite while loop)
                            continue

                        if l_param is None:
                            print(f"[DefectEngine::process_defects] Channel length parameter not found for component {components[index].name}. Ignored from the defect universe\n")
                            index += 1
                            continue

                        # Get component master, if component is allowed to be analysed
                        if not no_2427_defect:
                            comp_master = signatures[index][0]
                            # Check if the component instance (throw the component master) have to be excluded in reference of the manifest
                            excluded_contents = self._excluded_target["contents"]
                            for excl_cont in excluded_contents:
                                if comp_master == excl_cont["name"]:
                                    excluded_reason = self._exclusion_text(f"{comp_master} component is excluded by the analysis as indicated in the manifest file", excl_cont.get("exclusion_reason"))
                                    break

                        # Components merged during optimization (Rule 3.1l)
                        merged = m_param[1]

                        if not no_2427_defect:
                            # Short
                            # Rule 3.1b: "each pair of circuit nodes connected to terminals of a circuit element shall be the site of a short defect".
                            #  - pairs are identified by terminal ROLE (D,G,S,B);
                            #  - two terminals on the same node do not form a pair of nodes -> no short site
                            #  - pairs that land on the same pair of nodes are the same CUT topology -> one single defect (Rec. 3.2p, / Perm. 3.2u) with summed weight (Rule 3.5a, p. 58).
                            m = int(m_param[1])
                            w_val = float(w_param[1])
                            l_val = float(l_param[1])

                            def mos_short_weight(a, b):
                                pair = {a, b}
                                if "B" in pair:
                                    # Annex E.2: "any-to-bulk short 1" -- shared bulk, not multiplied by M
                                    return SHORT_WEIGHT_ANY_TO_BULK, None
                                if pair == {"D", "S"}:
                                    if l_val > DS_SHORT_MAX_L:
                                        return 0.0, DS_LONG_GATE_ZWJ                     # Rule 3.1m
                                    # Annex E.2: "(total Width) / Length x 0.35"; Sec. 3.5: W/L x scaling factor
                                    return (w_val / l_val) * DS_SHORT_DS_FACTOR * m, None
                                # D-G and G-S: Annex E.2 "Drain-gate short / Source-gate short: total Width in µm"
                                return (w_val / UM) * m, None

                            for site in self._short_sites(
                                    {"D": drain, "G": gate, "S": source, "B": bulk}, MOS_SHORT_PAIRS, mos_short_weight):
                                short_defect = {
                                    "No_2427_defect": no_2427_defect,
                                    "component_category": category.value,
                                    "defect_type": DefectType.SHORT,
                                    "open_gate": False,
                                    #"circuit": self._circuit,
                                    "defect_id": self._id_generator.generate_id(DefectType.SHORT),
                                    "defect_instance": f"{content.name}.{components[index].name}",
                                    "name": "short_model",
                                    "multiplier": str(int(m_param[1])),
                                    "weight": site["weight"],
                                    "collapsed": site["collapsed"],
                                    "merged": merged,
                                    "z_w_j": site["z_w_j"],
                                    "terminals": site["terminals"],     # Rule 3.1g4: terminal names of the short
                                    "n1": site["n1"],
                                    "n2": site["n2"],
                                }
                                defect_metadata.append(short_defect)

                            # Open
                            # Each open carries "terminal_index": the injection must disconnect only that terminal (Rule 3.1a: an open in each terminal), even when two terminals share the same node.
                            # Inject an open on every terminal with uniform weight. Bulk needs a reduced weight of 0.2 because it is the least likely defect.
                            # Gate open must be modeled as two separate defects (OpenModel and OpenGateModel), each with a weight of 0.5

                            # Drain
                            weight = 1.0
                            z_w_j = None

                            drain_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                #"circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * (int(m_param[1])),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": drain,
                                "n2": drain,
                                "terminal_index": 0,
                            }
                            defect_metadata.append(drain_open_defect)

                            # Gate
                            weight = 0.5

                            gate_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                #"circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": gate,
                                "n2": gate,
                                "terminal_index": 1,
                            }
                            defect_metadata.append(gate_open_defect)

                            gate_open_gate_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": True,
                                #"circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_gate_model",      # Rule 3.2h: keyword open_gate_model
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "d_node": drain,
                                "g_node": gate,
                                "s_node" : source,
                                "g_new_node" : f"{gate}_open",
                                "terminal_index": 1     # gate = terminal 1 (D G S B)
                            }
                            defect_metadata.append(gate_open_gate_defect)

                            # Source
                            weight = 1.0

                            source_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                #"circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": source,
                                "n2": source,
                                "terminal_index": 2,
                            }
                            defect_metadata.append(source_open_defect)

                            # Bulk
                            weight = 0.2
                            z_w_j = None
                            if not self._manifest_data["include_bulk_opens"]:
                                weight = 0
                                z_w_j = "Since transistors share a common bulk, opens in the bulk connection are deemed reasonably unlikely and assigned a weight of 0, as indicated in the manifest file"

                            bulk_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                #"circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight,     # Bulk is a shared elements, so its weight has not to be multiplied by M
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": bulk,
                                "n2": bulk,
                                "terminal_index": 3,
                            }
                            defect_metadata.append(bulk_open_defect)


                            # Parametric
                            parametric_defects_params = [w_param, l_param, vth0_param, tox_param]
                            suitable_params = []
                            for parameter in parameters:
                                if parameter[0].lower() in self.target_parameters["mosfet"]:
                                    suitable_params.append(parameter)

                            weight = 1.0
                            calculate_weight = True
                            for parameter in parameters:
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                if str(parameter[0]).lower() == "m" or parameter not in suitable_params:
                                    continue
                                # Check if parameter is marked as excluded
                                if len(self._excluded_target["parameters"]) > 0:
                                    for excluded_param in self._excluded_target["parameters"]:
                                        if excluded_param["name"] is not None and parameter[0].lower() == excluded_param["name"].lower():
                                            calculate_weight = False
                                            weight = 0
                                            z_w_j = self._exclusion_text(f"Parameter {parameter[0]} is excluded from analysis by the manifest file", excluded_param.get("exclusion_reason"))
                                            break

                                # Check if parameter is a parasitic element
                                if calculate_weight and parameter not in suitable_params:
                                    weight = 0
                                    if parameter[0].lower() != "m":
                                        z_w_j = "Nominal value is below the specified threshold for design-intent elements and is assumed to be a parasitic element"
                                    else:
                                        z_w_j = "Multiplier parameter"
                                # MIN
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(category, "MIN", float(parameter[1]), parametric_defects_params, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_min = 0

                                if pdk_corner_value_min is not None:
                                    parametric_defect_min = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        "open_gate": False,
                                        #"circuit": self._circuit,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MIN",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,
                                        "collapsed": None,
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner": deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_min
                                    }
                                    defect_metadata.append(parametric_defect_min)

                                # MAX
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_max = ComponentCategorizer.get_pdk_corner_value(category, "MAX", float(parameter[1]), parametric_defects_params, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_max = 0

                                if pdk_corner_value_max is not None:
                                    parametric_defect_max = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        #"circuit": self._circuit,
                                        "open_gate": False,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MAX",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,
                                        "collapsed": None,
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner": deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_max
                                    }
                                    defect_metadata.append(parametric_defect_max)

                        else:
                            record = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "z_w_j": z_w_j
                            }
                            defect_metadata.append(record)

                    elif category == ComponentCategory.DIODE:
                        # Get nodes
                        nodes = signatures[index][1]
                        # Ignore bulk terminal, if present
                        if len(nodes) > 2:
                            nodes = (nodes[0], nodes[1])

                        # Find parameters
                        parameters = signatures[index][2]
                        # Find area which is used to determine defect weight
                        area_param = None
                        m_param = None
                        for parameter in parameters:
                            if parameter[0].lower() == "area":
                                area_param = parameter
                            if parameter[0].lower() == "m":
                                m_param = parameter
                        if area_param is None:
                            print(f"[DefectEngine::process_defects] Area parameter not found for component {components[index].name}. Ignored from the defect universe\n")
                            index += 1
                            continue
                        if m_param is None:
                            m_param = ("M", 1)

                        merged = None
                        merged = m_param[1]

                        # Short defect
                        if not no_2427_defect:
                            short_weight = math.sqrt(float(area_param[1]) / (1e-6 ** 2))
                            short_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.SHORT,
                                "open_gate": False,
                                #"circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.SHORT),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "short_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": short_weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": nodes[0],
                                "n2": nodes[1],
                            }
                            defect_metadata.append(short_defect)

                            # Open defect
                            # Annex E.2: "Diode open: (1µm)^2 / area"; Rule 3.2g: keyword open_model
                            open_weight = (1e-6 ** 2) / float(area_param[1])
                            open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                #"circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": open_weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": nodes[0],
                                "n2": nodes[0],
                                "terminal_index": 0,
                            }
                            defect_metadata.append(open_defect)

                            open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                #"circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": open_weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": nodes[1],
                                "n2": nodes[1],
                                "terminal_index": 1,
                            }
                            defect_metadata.append(open_defect)

                            # Parametric model
                            suitable_params = []
                            for parameter in parameters:
                                if parameter[0].lower() in self.target_parameters["diode"]:
                                    suitable_params.append(parameter)

                            weight = 1.0
                            calculate_weight = True
                            for parameter in parameters:
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                if str(parameter[0]).lower() == "m" or parameter not in suitable_params:
                                    continue
                                # Check if parameter is marked as excluded
                                for excluded_param in self._excluded_target["parameters"]:
                                    if excluded_param["name"] is not None and parameter[0].lower() == excluded_param[
                                        "name"].lower():
                                        calculate_weight = False
                                        weight = 0
                                        z_w_j = self._exclusion_text(f"Parameter {parameter[0]} is excluded from analysis by the manifest file", excluded_param.get("exclusion_reason"))
                                        break

                                # Check if parameter is a parasitic element
                                if calculate_weight and parameter not in suitable_params:
                                    weight = 0
                                    if parameter[0].lower() != "m":
                                        z_w_j = "Nominal value is below the specified threshold for design-intent elements and is assumed to be a parasitic element"
                                    else:
                                        z_w_j = "Multiplier parameter"

                                # For every parameter, both deviation directions have to be defined
                                # MIN
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(category, "MIN", float(parameter[1]), None, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_min = 0

                                if pdk_corner_value_min is not None:
                                    parametric_defect_min = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        "open_gate": False,
                                        #"circuit": self._circuit,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MIN",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,  # Parametric defects have uniform weight
                                        "collapsed": None,  # In this fase collapse is not considered
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner": deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_min
                                    }
                                    defect_metadata.append(parametric_defect_min)

                                # MAX
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_max = ComponentCategorizer.get_pdk_corner_value(category, "MAX", float(parameter[1]), None, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_max = 0

                                if pdk_corner_value_max is not None:
                                    parametric_defect_max = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        #"circuit": self._circuit,
                                        "open_gate": False,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MAX",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,
                                        "collapsed": None,
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner": deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_max
                                    }
                                    defect_metadata.append(parametric_defect_max)

                        else:
                            record = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "z_w_j": z_w_j
                            }
                            defect_metadata.append(record)

                    elif category == ComponentCategory.VCCS or category == ComponentCategory.VCVS or category == ComponentCategory.CCVS or category == ComponentCategory.CCCS or category == ComponentCategory.CURRENT_SOURCE or category == ComponentCategory.VOLTAGE_SOURCE:
                        # Controlled sources (dependent) are considered to be a modeling artifacts and have to be marked as 'No_2427_defects'. Current source and voltage source follows the same rule since they are external components and, consequently, they are not part of the circuitry application
                        no_2427_defect = True
                        record = {
                            "No_2427_defect": no_2427_defect,
                            "component_category": category.value,
                            "defect_instance": f"{content.name}.{components[index].name}",
                            # Maintaining 'z_w_j' key name for parsing reasons. 'rationale' would be more appropriate
                            "z_w_j": "Excluded from defect injection because this controlled source is an abstract mathematical modeling artifact with no physical layout realization on silicon"
                        }
                        defect_metadata.append(record)


                    # MESFETS
                    elif category == ComponentCategory.MESFET:
                        # Get nodes
                        nodes = signatures[index][1]

                        # nodes order: D G S
                        drain = nodes[0]
                        gate = nodes[1]
                        source = nodes[2]
                        calculate_weight = True
                        short_weight = 0

                        # Find parameters
                        parameters = signatures[index][2]
                        m_param = None
                        area_param = None
                        w_param = None
                        l_param = None

                        for parameter in parameters:
                            if parameter[0].lower() == "m":
                                m_param = parameter
                            if parameter[0].lower() == "area":
                                area_param = parameter
                            if parameter[0].lower() == "w":
                                w_param = parameter
                            if parameter[0].lower() == "l":
                                l_param = parameter

                        if m_param is None:
                            m_param = ('M', 1)

                        # Get component master, if component is allowed to be analysed
                        if not no_2427_defect:
                            comp_master = signatures[index][0]
                            # Check if the component instance (through the component master) has to be excluded in reference of the manifest
                            excluded_contents = self._excluded_target["contents"]
                            for excl_cont in excluded_contents:
                                if comp_master == excl_cont["name"]:
                                    excluded_reason = self._exclusion_text(f"{comp_master} component is excluded by the analysis as indicated in the manifest file", excl_cont.get("exclusion_reason"))
                                    break

                        # Components merged during optimization
                        merged = m_param[1]

                        if not no_2427_defect:
                            # Shorts follow the same logic as the MOS transistors (Rule 3.1b, Rec. 3.2p, Rule 3.5a)
                            m = int(m_param[1])

                            def fet3_short_weight(a, b):
                                if w_param is not None and l_param is not None:
                                    if {a, b} == {"D", "S"}:
                                        if float(l_param[1]) > DS_SHORT_MAX_L:
                                            return 0.0, DS_LONG_GATE_ZWJ
                                        return (float(w_param[1]) / float(l_param[1])) * DS_SHORT_DS_FACTOR * m, None
                                    return (float(w_param[1]) / UM) * m, None
                                if area_param is not None:
                                    return math.sqrt(float(area_param[1]) / (UM ** 2)) * m, None
                                return 1.0 * m, None                                          # Annex E.2: "Default short or open: 1"

                            for site in self._short_sites({"D": drain, "G": gate, "S": source}, FET3_SHORT_PAIRS, fet3_short_weight):
                                short_defect = {
                                    "No_2427_defect": no_2427_defect,
                                    "component_category": category.value,
                                    "defect_type": DefectType.SHORT,
                                    "open_gate": False,
                                    # "circuit": self._circuit,
                                    "defect_id": self._id_generator.generate_id(DefectType.SHORT),
                                    "defect_instance": f"{content.name}.{components[index].name}",
                                    "name": "short_model",
                                    "multiplier": str(int(m_param[1])),
                                    "weight": site["weight"],
                                    "collapsed": site["collapsed"],
                                    "merged": merged,
                                    "z_w_j": site["z_w_j"],
                                    "terminals": site["terminals"],
                                    "n1": site["n1"],
                                    "n2": site["n2"]
                                }
                                defect_metadata.append(short_defect)

                            # Open
                            # Inject an open on every terminal (Drain, Gate, Source) with uniform weight (MESFET has a Schottky junction gate, not an insulated oxide gate)
                            weight = 1.0
                            z_w_j = None

                            # Drain
                            drain_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                # "circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": drain,
                                "n2": drain,
                                "terminal_index": 0
                            }
                            defect_metadata.append(drain_open_defect)

                            # Gate
                            gate_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                # "circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": gate,
                                "n2": gate,
                                "terminal_index": 1
                            }
                            defect_metadata.append(gate_open_defect)

                            # Source
                            source_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                # "circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": source,
                                "n2": source,
                                "terminal_index": 2
                            }
                            defect_metadata.append(source_open_defect)

                            # Parametric
                            suitable_params = []
                            for parameter in parameters:
                                if parameter[0].lower() in self.target_parameters["mesfet"]:
                                    suitable_params.append(parameter)

                            weight = 1.0
                            calculate_weight = True

                            for parameter in parameters:
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                if str(parameter[0]).lower() == "m" or parameter not in suitable_params:
                                    continue
                                # Check if parameter is marked as excluded
                                if len(self._excluded_target["parameters"]) > 0:
                                    for excluded_param in self._excluded_target["parameters"]:
                                        if excluded_param["name"] is not None and parameter[0].lower() == \
                                                excluded_param["name"].lower():
                                            calculate_weight = False
                                            weight = 0
                                            z_w_j = self._exclusion_text(f"Parameter {parameter[0]} is excluded from analysis by the manifest file", excluded_param.get("exclusion_reason"))
                                            break

                                # Check if parameter is a parasitic element
                                if calculate_weight and parameter not in suitable_params:
                                    weight = 0

                                    if parameter[0].lower() != "m":
                                        z_w_j = "Nominal value is below the specified threshold for design-intent elements and is assumed to be a parasitic element"
                                    else:
                                        z_w_j = "Multiplier parameter"

                                # MIN
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(category, "MIN", float(parameter[1]), None, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_min = 0

                                if pdk_corner_value_min is not None:
                                    parametric_defect_min = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        "open_gate": False,
                                        # "circuit": self._circuit,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MIN",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,
                                        "collapsed": None,
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner": deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_min
                                    }
                                    defect_metadata.append(parametric_defect_min)

                                # MAX
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_max = ComponentCategorizer.get_pdk_corner_value(category, "MAX", float(parameter[1]), None, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_max = 0

                                if pdk_corner_value_max is not None:
                                    parametric_defect_max = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        # "circuit": self._circuit,
                                        "open_gate": False,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MAX",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,
                                        "collapsed": None,
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner": deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_max
                                    }

                                    defect_metadata.append(parametric_defect_max)

                        else:
                            record = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "z_w_j": z_w_j
                            }
                            defect_metadata.append(record)

                    # BJTS
                    elif category == ComponentCategory.BJT:
                        # Get nodes
                        nodes = signatures[index][1]

                        # nodes order: C B E [S]
                        collector = nodes[0]
                        base = nodes[1]
                        emitter = nodes[2]
                        substrate = nodes[3] if len(nodes) > 3 else None
                        calculate_weight = True
                        short_weight = 0

                        # Find parameters
                        parameters = signatures[index][2]
                        m_param = None
                        area_param = None

                        for parameter in parameters:
                            if parameter[0].lower() == "m":
                                m_param = parameter
                            if parameter[0].lower() == "area":
                                area_param = parameter

                        if m_param is None:
                            m_param = ('M', 1)

                        # Get component master, if component is allowed to be analysed
                        if not no_2427_defect:
                            comp_master = signatures[index][0]

                            # Check if the component instance (through the component master) has to be excluded in reference of the manifest
                            excluded_contents = self._excluded_target["contents"]
                            for excl_cont in excluded_contents:
                                if comp_master == excl_cont["name"]:
                                    excluded_reason = self._exclusion_text(f"{comp_master} component is excluded by the analysis as indicated in the manifest file", excl_cont.get("exclusion_reason"))
                                    break

                        # Components merged during optimization
                        merged = m_param[1]

                        if not no_2427_defect:
                            # Short -- role-based pairs, same-node pairs are not short sites (Rule 3.1b),
                            # pairs on the same nodes are collapsed with summed weight (Rec. 3.2p, Rule 3.5a).
                            m = int(m_param[1])
                            bjt_terminals = {"C": collector, "B": base, "E": emitter}
                            bjt_pairs = [("C", "B"), ("C", "E"), ("B", "E")]
                            if substrate is not None:
                                bjt_terminals["SUB"] = substrate
                                bjt_pairs += [("C", "SUB"), ("B", "SUB"), ("E", "SUB")]

                            def bjt_short_weight(a, b):
                                if "SUB" in (a, b):
                                    return 1.0 * m, None            # Substrate short has uniform weight
                                if area_param is not None:
                                    return math.sqrt(float(area_param[1]) / (UM ** 2)) * m, None
                                return 1.0 * m, None                # Annex E.2: "Default short or open: 1"

                            for site in self._short_sites(bjt_terminals, bjt_pairs, bjt_short_weight):
                                short_defect = {
                                    "No_2427_defect": no_2427_defect,
                                    "component_category": category.value,
                                    "defect_type": DefectType.SHORT,
                                    "open_gate": False,
                                    # "circuit": self._circuit,
                                    "defect_id": self._id_generator.generate_id(DefectType.SHORT),
                                    "defect_instance": f"{content.name}.{components[index].name}",
                                    "name": "short_model",
                                    "multiplier": str(int(m_param[1])),
                                    "weight": site["weight"],
                                    "collapsed": site["collapsed"],
                                    "merged": merged,
                                    "z_w_j": site["z_w_j"],
                                    "terminals": site["terminals"],
                                    "n1": site["n1"],
                                    "n2": site["n2"]
                                }
                                defect_metadata.append(short_defect)

                            # Open
                            # Inject an open on every terminal. If area parameter is present, weight scales inversely with area, otherwise uniform weight (1.0)
                            if area_param is not None:
                                open_weight = (1e-6 ** 2) / float(area_param[1])
                            else:
                                open_weight = 1.0

                            z_w_j = None

                            # Collector
                            collector_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                # "circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": open_weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": collector,
                                "n2": collector,
                                "terminal_index": 0
                            }
                            defect_metadata.append(collector_open_defect)

                            # Base
                            base_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                # "circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": open_weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": base,
                                "n2": base,
                                "terminal_index": 1
                            }
                            defect_metadata.append(base_open_defect)

                            # Emitter
                            emitter_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                # "circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": open_weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": emitter,
                                "n2": emitter,
                                "terminal_index": 2
                            }
                            defect_metadata.append(emitter_open_defect)

                            # Substrate (if present in the 4-terminal BJT signature)
                            if substrate is not None:
                                sub_weight = 0.2
                                z_w_j = None

                                if not self._manifest_data["include_bulk_opens"]:
                                    sub_weight = 0
                                    z_w_j = "Since transistors share a common substrate, opens in the substrate connection are deemed reasonably unlikely and assigned a weight of 0, as indicated in the manifest file"

                                substrate_open_defect = {
                                    "No_2427_defect": no_2427_defect,
                                    "component_category": category.value,
                                    "defect_type": DefectType.OPEN,
                                    "open_gate": False,
                                    # "circuit": self._circuit,
                                    "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                    "defect_instance": f"{content.name}.{components[index].name}",
                                    "name": "open_model",
                                    "multiplier": str(int(m_param[1])),
                                    "weight": sub_weight,                       # Substrate is a shared element, so its weight has not to be multiplied by M
                                    "collapsed": None,
                                    "merged": merged,
                                    "z_w_j": z_w_j,
                                    "n1": substrate,
                                    "n2": substrate,
                                    "terminal_index": 3
                                }
                                defect_metadata.append(substrate_open_defect)

                            # Parametric
                            suitable_params = []
                            for parameter in parameters:
                                if parameter[0].lower() in self.target_parameters["bjt"]:
                                    suitable_params.append(parameter)

                            weight = 1.0
                            calculate_weight = True

                            for parameter in parameters:
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                if str(parameter[0]).lower() == "m" or parameter not in suitable_params:
                                    continue
                                # Check if parameter is marked as excluded
                                if len(self._excluded_target["parameters"]) > 0:
                                    for excluded_param in self._excluded_target["parameters"]:
                                        if excluded_param["name"] is not None and parameter[0].lower() == excluded_param["name"].lower():
                                            calculate_weight = False
                                            weight = 0
                                            z_w_j = self._exclusion_text(f"Parameter {parameter[0]} is excluded from analysis by the manifest file", excluded_param.get("exclusion_reason"))
                                            break

                                # Check if parameter is a parasitic element
                                if calculate_weight and parameter not in suitable_params:
                                    weight = 0
                                    if parameter[0].lower() != "m":
                                        z_w_j = "Nominal value is below the specified threshold for design-intent elements and is assumed to be a parasitic element"
                                    else:
                                        z_w_j = "Multiplier parameter"

                                # MIN
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(category, "MIN", float(parameter[1]), None, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_min = 0

                                if pdk_corner_value_min is not None:
                                    parametric_defect_min = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        "open_gate": False,
                                        # "circuit": self._circuit,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MIN",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,
                                        "collapsed": None,
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner": deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_min
                                    }
                                    defect_metadata.append(parametric_defect_min)

                                # MAX
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_max = ComponentCategorizer.get_pdk_corner_value(
                                        category, "MAX", float(parameter[1]), None, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_max = 0

                                if pdk_corner_value_max is not None:
                                    parametric_defect_max = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        # "circuit": self._circuit,
                                        "open_gate": False,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MAX",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,
                                        "collapsed": None,
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner": deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_max
                                    }
                                    defect_metadata.append(parametric_defect_max)

                        else:
                            record = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "z_w_j": z_w_j
                            }

                            defect_metadata.append(record)

                    # JFETS
                    elif category == ComponentCategory.JFET:
                        # Get nodes
                        nodes = signatures[index][1]

                        # nodes order: D G S
                        drain = nodes[0]
                        gate = nodes[1]
                        source = nodes[2]

                        calculate_weight = True
                        short_weight = 0

                        # Find parameters
                        parameters = signatures[index][2]
                        m_param = None
                        area_param = None
                        w_param = None
                        l_param = None

                        for parameter in parameters:
                            if parameter[0].lower() == "m":
                                m_param = parameter
                            if parameter[0].lower() == "area":
                                area_param = parameter
                            if parameter[0].lower() == "w":
                                w_param = parameter
                            if parameter[0].lower() == "l":
                                l_param = parameter

                        if m_param is None:
                            m_param = ('M', 1)

                        # Get component master, if component is allowed to be analysed
                        if not no_2427_defect:
                            comp_master = signatures[index][0]
                            # Check if the component instance (through the component master) has to be excluded in reference of the manifest
                            excluded_contents = self._excluded_target["contents"]
                            for excl_cont in excluded_contents:
                                if comp_master == excl_cont["name"]:
                                    excluded_reason = self._exclusion_text(f"{comp_master} component is excluded by the analysis as indicated in the manifest file", excl_cont.get("exclusion_reason"))
                                    break

                        # Components merged during optimization
                        merged = m_param[1]

                        if not no_2427_defect:
                            # Short -- same logic as the MOS transistors (Rule 3.1b, Rec. 3.2p, Rule 3.5a)
                            m = int(m_param[1])

                            def jfet_short_weight(a, b):
                                if w_param is not None and l_param is not None:
                                    if {a, b} == {"D", "S"}:
                                        if float(l_param[1]) > DS_SHORT_MAX_L:
                                            return 0.0, DS_LONG_GATE_ZWJ
                                        return (float(w_param[1]) / float(l_param[1])) * DS_SHORT_DS_FACTOR * m, None
                                    return (float(w_param[1]) / UM) * m, None
                                if area_param is not None:
                                    return math.sqrt(float(area_param[1]) / (UM ** 2)) * m, None
                                return 1.0 * m, None                                          # Annex E.2: "Default short or open: 1"

                            for site in self._short_sites({"D": drain, "G": gate, "S": source}, FET3_SHORT_PAIRS, jfet_short_weight):
                                short_defect = {
                                    "No_2427_defect": no_2427_defect,
                                    "component_category": category.value,
                                    "defect_type": DefectType.SHORT,
                                    "open_gate": False,
                                    # "circuit": self._circuit,
                                    "defect_id": self._id_generator.generate_id(DefectType.SHORT),
                                    "defect_instance": f"{content.name}.{components[index].name}",
                                    "name": "short_model",
                                    "multiplier": str(int(m_param[1])),
                                    "weight": site["weight"],
                                    "collapsed": site["collapsed"],
                                    "merged": merged,
                                    "z_w_j": site["z_w_j"],
                                    "terminals": site["terminals"],
                                    "n1": site["n1"],
                                    "n2": site["n2"]
                                }
                                defect_metadata.append(short_defect)

                            # Open
                            # Inject an open on every terminal (Drain, Gate, Source) with uniform weight (JFET has a PN-junction gate, not an insulated oxide gate)
                            weight = 1.0
                            z_w_j = None

                            # Drain
                            drain_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                # "circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": drain,
                                "n2": drain,
                                "terminal_index": 0
                            }
                            defect_metadata.append(drain_open_defect)

                            # Gate
                            gate_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                # "circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": gate,
                                "n2": gate,
                                "terminal_index": 1
                            }
                            defect_metadata.append(gate_open_defect)

                            # Source
                            source_open_defect = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_type": DefectType.OPEN,
                                "open_gate": False,
                                # "circuit": self._circuit,
                                "defect_id": self._id_generator.generate_id(DefectType.OPEN),
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "name": "open_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "n1": source,
                                "n2": source,
                                "terminal_index": 2
                            }
                            defect_metadata.append(source_open_defect)

                            # Parametric
                            suitable_params = []
                            for parameter in parameters:
                                if parameter[0].lower() in self.target_parameters["jfet"]:
                                    suitable_params.append(parameter)

                            weight = 1.0
                            calculate_weight = True

                            for parameter in parameters:
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                if str(parameter[0]).lower() == "m" or parameter not in suitable_params:
                                    continue
                                # Check if parameter is marked as excluded
                                if len(self._excluded_target["parameters"]) > 0:
                                    for excluded_param in self._excluded_target["parameters"]:
                                        if excluded_param["name"] is not None and parameter[0].lower() == excluded_param["name"].lower():
                                            calculate_weight = False
                                            weight = 0
                                            z_w_j = self._exclusion_text(f"Parameter {parameter[0]} is excluded from analysis by the manifest file", excluded_param.get("exclusion_reason"))
                                            break

                                # Check if parameter is a parasitic element
                                if calculate_weight and parameter not in suitable_params:
                                    weight = 0
                                    if parameter[0].lower() != "m":
                                        z_w_j = "Nominal value is below the specified threshold for design-intent elements and is assumed to be a parasitic element"
                                    else:
                                        z_w_j = "Multiplier parameter"

                                # MIN
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(
                                        category, "MIN", float(parameter[1]), None, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_min = 0

                                if pdk_corner_value_min is not None:
                                    parametric_defect_min = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        "open_gate": False,
                                        # "circuit": self._circuit,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MIN",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,
                                        "collapsed": None,
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner": deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_min
                                    }
                                    defect_metadata.append(parametric_defect_min)

                                # MAX
                                if parameter[0].lower() != "m":
                                    deviation_corner, pdk_corner_value_max = ComponentCategorizer.get_pdk_corner_value(category, "MAX", float(parameter[1]), None, parameter[0])
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_max = 0

                                if pdk_corner_value_max is not None:
                                    parametric_defect_max = {
                                        "No_2427_defect": no_2427_defect,
                                        "component_category": category.value,
                                        "defect_type": DefectType.PARAMETRIC,
                                        # "circuit": self._circuit,
                                        "open_gate": False,
                                        "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                                        "defect_instance": f"{content.name}.{components[index].name}",
                                        "name": "MAX",
                                        "multiplier": str(int(m_param[1])),
                                        "weight": weight,
                                        "collapsed": None,
                                        "merged": merged,
                                        "z_w_j": z_w_j,
                                        "parameter_name": parameter[0],
                                        "typical_value": float(parameter[1]),
                                        "deviation_corner": deviation_corner,
                                        "pdk_corner_value": pdk_corner_value_max
                                    }
                                    defect_metadata.append(parametric_defect_max)

                        else:
                            record = {
                                "No_2427_defect": no_2427_defect,
                                "component_category": category.value,
                                "defect_instance": f"{content.name}.{components[index].name}",
                                "z_w_j": z_w_j
                            }
                            defect_metadata.append(record)

                    else:
                        print(f"[DefectEngine::process_defect] Category {category.value} is still under development. Component {components[index].name} has been excluded from defect injection")

                    # Combined parametric defects: one "MIN" (low performance) and one "MAX" (high performance)
                    self._combine_parametrics(defect_metadata, first_defect_idx)

                    # Manifest exclusion: weight 0 + justification on all defects of the component (Rule 3.1m)
                    if excluded_reason is not None:
                        for d in defect_metadata[first_defect_idx:]:
                            if "weight" in d:
                                d["weight"] = 0
                                d["z_w_j"] = excluded_reason

                    index += 1
                defect_universe_raw[content.name] = defect_metadata

        # Rule 3.1g4: for an open, the name of the terminal and not only its index
        for defs in defect_universe_raw.values():
            for d in defs:
                if "terminal_index" in d:
                    names = TERMINAL_NAMES.get(d.get("component_category"), ())
                    if d["terminal_index"] is not None and d["terminal_index"] < len(names):
                        d["terminal"] = names[d["terminal_index"]]

        # Rule 3.1m: every defect excluded with weight 0 must have a justification.
        missing = [d["defect_id"] for defs in defect_universe_raw.values() for d in defs
                   if "weight" in d and d["weight"] == 0 and not d.get("z_w_j")]
        if missing:
            msg = f"[DefectEngine::process_defect] Rule 3.1m violated: {len(missing)} defects with weight 0 and no justification: {missing}"
            if STRICT_RULE_3_1M:
                raise ValueError(msg)
            print(msg)

        print("[DefectEngine::process_defect] Analysis completed")
        return defect_universe_raw


    # M is always written as an integer when integral
    @staticmethod
    def _as_number(value):
        try:
            value = float(value)
        except (TypeError, ValueError):
            return value
        return int(value) if value.is_integer() else value


    def _excluded_entries(self, key: str) -> dict:
        entries = self._excluded_target.get(key) or []
        return {e["name"]: e.get("exclusion_reason") for e in entries if isinstance(e, dict) and e.get("name")}


    @staticmethod
    def _exclusion_text(base: str, reason) -> str:
        return f"{base}: {reason}" if reason else base


    # Rec. 3.1n and Rec. 3.2r: a parametric defect "should be represented by two defect models causing, by combinations of its principal parameters, a circuit element performance to deviate from the typical value in opposite directions" with DF_PDK = 2
    def _combine_parametrics(self, defect_metadata: list, start: int):
        block = defect_metadata[start:]
        per_param = [d for d in block if d.get("defect_type") == DefectType.PARAMETRIC]
        if not per_param:
            return
        others = [d for d in block if d.get("defect_type") != DefectType.PARAMETRIC]
        signs = PERFORMANCE_SIGN.get(per_param[0]["component_category"], {})
        param_names = list(dict.fromkeys(str(d["parameter_name"]) for d in per_param))

        combined = []
        for perf_name, perf_label in (("MIN", "excessively low"), ("MAX", "excessively high")):
            included, excluded, base = [], [], None
            for pname in param_names:
                sign = signs.get(pname.lower(), 1)
                wanted = perf_name if sign > 0 else ("MAX" if perf_name == "MIN" else "MIN")
                entry = next((d for d in per_param if str(d["parameter_name"]) == pname and d["name"] == wanted), None)
                if entry is None:
                    continue
                base = base or entry
                if entry["weight"] > 0:
                    included.append({
                        "parameter_name": entry["parameter_name"],
                        "typical_value": entry["typical_value"],
                        "magnitude_direction": wanted,              # MIN = magnitude decrease, MAX = increase
                        "deviation_corner": entry["deviation_corner"],
                        "pdk_corner_value": entry["pdk_corner_value"],
                    })
                else:
                    excluded.append({"parameter_name": entry["parameter_name"], "justification": entry.get("z_w_j")})
            if base is None:
                continue
            combined.append({
                "No_2427_defect": base["No_2427_defect"],
                "component_category": base["component_category"],
                "defect_type": DefectType.PARAMETRIC,
                "open_gate": False,
                "defect_id": base["defect_id"],
                "defect_instance": base["defect_instance"],
                "name": perf_name,
                "performance": f"{perf_label} characteristic performance",
                "multiplier": base["multiplier"],
                "weight": 1.0 if included else 0,          # Rec. 3.5g: same weight for all parametric defects
                "collapsed": None,
                "merged": base["merged"],
                "z_w_j": None if included else ("; ".join(str(e["justification"]) for e in excluded if e["justification"])
                                                or "No principal parameter available for this element"),
                "parameters": included,
                "excluded_parameters": excluded,
            })
        defect_metadata[start:] = others + combined


    # Short sites of a multi-terminal element.
    #   terminals : {role: node}, e.g. {"D": "net1", "G": "net2", ...}
    #   pairs     : role pairs, e.g. (("D","G"), ("D","S"), ...)
    #   weight_fn : (role_a, role_b) -> (weight already multiplied by M where needed, justification or None)
    # - Rule 3.1b: only pairs of DISTINCT nodes are short sites.
    # - Rec. 3.2p / Perm. 3.2u: pairs on the same nodes = same CUT topology -> one defect.
    # - Rule 3.5a: the weight of the collapsed defect is the sum of the weights.
    @staticmethod
    def _short_sites(terminals: dict, pairs, weight_fn) -> list:
        sites = {}
        for a, b in pairs:
            n1, n2 = terminals.get(a), terminals.get(b)
            if n1 is None or n2 is None or n1 == n2:
                continue
            weight, zwj = weight_fn(a, b)
            key = frozenset((n1, n2))
            site = sites.get(key)
            if site is None:
                site = {"n1": n1, "n2": n2, "terminals": [], "weight": 0.0, "zwj": [], "count": 0}
                sites[key] = site
            site["terminals"].append(f"{a}-{b}")
            site["weight"] += weight
            site["count"] += 1
            if zwj:
                site["zwj"].append(zwj)
        return [{
            "n1": s["n1"],
            "n2": s["n2"],
            "terminals": "+".join(s["terminals"]),
            "weight": s["weight"],
            "collapsed": s["count"] if s["count"] > 1 else None,
            "z_w_j": " ".join(s["zwj"]) if s["weight"] == 0 and s["zwj"] else None,
        } for s in sites.values()]


    # Defect builder: generates a defect object from the defect metadata
    @classmethod
    def defect_builder(cls, defect_data : dict):
        if not defect_data["No_2427_defect"] and defect_data["weight"] > 0:
            if defect_data["defect_type"] == DefectType.SHORT:
                return ShortModel(
                    defect_data["defect_id"],
                    defect_data["component_category"],
                    defect_data["defect_instance"],
                    defect_data["name"],
                    defect_data["multiplier"],
                    defect_data["weight"],
                    defect_data["collapsed"],
                    defect_data["merged"],
                    defect_data["z_w_j"],
                    defect_data["n1"],
                    defect_data["n2"],
                    terminals=defect_data.get("terminals"),
                )

            elif defect_data["defect_type"] == DefectType.OPEN:
                if defect_data["open_gate"]:
                    return OpenGateModel(
                        defect_data["defect_id"],
                        defect_data["component_category"],
                        defect_data["defect_instance"],
                        defect_data["name"],
                        defect_data["multiplier"],
                        defect_data["weight"],
                        defect_data["collapsed"],
                        defect_data["merged"],
                        defect_data["z_w_j"],
                        defect_data["d_node"],
                        defect_data["g_node"],
                        defect_data["s_node"],
                        defect_data["g_new_node"],
                        terminal_index=defect_data.get("terminal_index", 1),
                        terminal=defect_data.get("terminal", "G"),
                    )

                else:
                    return OpenModel(
                        defect_data["defect_id"],
                        defect_data["component_category"],
                        defect_data["defect_instance"],
                        defect_data["name"],
                        defect_data["multiplier"],
                        defect_data["weight"],
                        defect_data["collapsed"],
                        defect_data["merged"],
                        defect_data["z_w_j"],
                        defect_data["n1"],
                        defect_data["n2"],
                        terminal_index=defect_data.get("terminal_index"),
                        terminal=defect_data.get("terminal"),
                    )

            elif defect_data["defect_type"] == DefectType.PARAMETRIC:
                return ParametricModel(
                    defect_data["defect_id"],
                    defect_data["component_category"],
                    defect_data["defect_instance"],
                    defect_data["name"],
                    defect_data["multiplier"],
                    defect_data["weight"],
                    defect_data["collapsed"],
                    defect_data["merged"],
                    defect_data["z_w_j"],
                    defect_data["parameters"],              # combination of principal parameters
                    performance=defect_data.get("performance")
                )


    # Generate defects object
    def generate_defect_universe(self):
        print("[DefectEngine::generate_defect_universe] Generating defect universe ...")

        defect_universe = []

        self._universe_details = self._optimizer.optimize_collapse(self._universe_details)

        for data in self._universe_details:
            for def_data in self._universe_details[data]:
                defect_obj = self.defect_builder(def_data)
                if defect_obj is not None:
                    defect_universe.append(defect_obj)

        print("[DefectEngine::generate_defect_universe] Universe generated")
        return defect_universe


    # Get universe details
    def get_universe_details(self):
        return self._universe_details


    # Rule 3.1f: for each circuit element of the application circuitry, the Defect Universe Details must state instance name, node of each terminal with its type, element type and "No_2427_defect"
    def get_element_details(self) -> dict:
        elements = {}
        for content, components, signatures in self._optimizer.get_structure():
            if content.name not in self._dut_names:
                continue
            excluded_components = self._excluded_entries("components")
            excluded_contents = self._excluded_entries("contents")
            rows = []
            for comp, sig in zip(components, signatures):
                category = ComponentCategorizer.get_category(comp, True)
                cat = category[0].value if category else "unknown"
                names = TERMINAL_NAMES.get(cat, ())
                nodes = list(sig[1])
                terminals = {(names[i] if i < len(names) else f"T{i}"): n for i, n in enumerate(nodes)}
                if cat in ("resistor", "capacitor", "inductor", "diode") and len(nodes) > 2:
                    terminals = {names[0]: nodes[0], names[1]: nodes[1], "bulk (ignored)": nodes[2]}
                no_2427 = comp.name in excluded_components or cat in (
                    "vccs", "vcvs", "cccs", "ccvs", "current_source", "voltage_source")
                row = {
                    "instance_name": f"{content.name}.{comp.name}",
                    "element_type": cat,
                    "model": sig[0],
                    "terminals": terminals,
                    "multiplier": self._as_number(next((p[1] for p in sig[2] if str(p[0]).lower() == "m"), 1)),
                    "No_2427_defect": no_2427,
                }
                if comp.name in excluded_components:
                    row["exclusion_reason"] = excluded_components[comp.name]
                elif sig[0] in excluded_contents:
                    row["excluded_master"] = sig[0]
                    row["exclusion_reason"] = excluded_contents[sig[0]]
                rows.append(row)
            elements[content.name] = rows
        return elements
