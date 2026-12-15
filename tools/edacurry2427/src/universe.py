# @author: Christian Checchetti (chris22checchetti@gmail.com
# The universe class analyses the circuit and provide the defect universe details and the defect universe

from .utility import Optimizer, ComponentCategorizer, ComponentCategory, DefectType, dut_subckt_names
from .models import DefectModel, OpenModel, OpenGateModel, ShortModel, ParametricModel
from .hierarchy import dut_node_map

import sys
from pathlib import Path
edacurry_exec_path = Path(__file__).resolve().parent.parent.parent.parent/"build"
sys.path.append(str(edacurry_exec_path))
import edacurry

from typing import List
import math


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
            self._dut = dut_subckt_names(manifest_data)
        except KeyError:
            raise ValueError("[DefectEngine] Missing dut target on which to perform the analysis")
        # Subcircuits defined in the netlist: an instance of one of them is not a defect site
        self._subckt_names = {c.name.lower() for c in self._circuit.content
                              if type(c).__name__ == "Subckt" and getattr(c, "name", None)}
        # Hierarchical DUT: instance path of every per-instance subcircuit copy (see hierarchy.py)
        self._instance_paths = manifest_data.get("dut_instance_paths") or {}
        # Hierarchical DUT: node of the DUT to which each port of each copy is connected (see hierarchy.dut_node_map).
        # Two terminals on ports that the parent cells connect to the same node are on one node of the design.
        self._dut_nodes = dut_node_map(filename, self._instance_paths) if self._instance_paths else {}
        try:
            self._excluded_target = manifest_data["excluded_target"]
        except KeyError:
            raise ValueError("[DefectEngine] Missing excluded target on which to perform the analysis")
        self._id_generator = IdGenerator()
        try:
            self._universe_details = self.process_defects()
        except Exception as e:
            raise Exception(f"[DefectEngine] Unable to analyze circuit to extract defect details: {e}")


    # Node shared by two terminal nodes of an element of 'cell', or None if they are different nodes of the design.
    # With equal local names the shared node is the local name. In a hierarchical DUT, two ports of a cell copy with
    # different local names are still one node when the parent cells connect them to the same node of the DUT (e.g. the
    # bulk and supply ports of a logic cell tied to one rail): a short between them is not a short site (Rule 3.1b) and
    # gets a zero weight with a justification (Rule 3.1m), as in the flattened netlist.
    def _shared_node(self, cell: str, n1: str, n2: str):
        if n1 == n2:
            return n1
        ports = self._dut_nodes.get(cell, {})
        node = ports.get(n1, n1)
        return node if node == ports.get(n2, n2) else None

    @staticmethod
    def _port_tie(shared: str, n1: str, n2: str, cell: str) -> str:
        return f"connected to the same node ({shared}) through the ports {n1} and {n2} of {cell}"

    # True if the component instantiates a subcircuit defined in the netlist
    def _is_subckt_instance(self, component) -> bool:
        name = str(component.name)
        master = getattr(component, "master", None)
        return name[:1] in ("X", "x") and isinstance(master, str) and master.lower() in self._subckt_names

    # Weights of the short and of the open of a diode or a BJT from its area, before the multiplier M.
    # The SPICE 'area' is an absolute area in m² in geometric models (e.g. a level-3 diode) and a dimensionless factor
    # of the model's unit device otherwise (default 1). The two ranges do not overlap: the junction of one device stays
    # below 1 mm² (1e-6 m²), and an area factor stays above 1e-6. The weights compare the area with a reference, 1 µm²
    # for an absolute area and the unit device for an area factor: the short weight is the square root of the ratio
    # and the open weight its inverse. These are the diode weights of the Annex E example, where the open weight
    # belongs to the whole diode, i.e. to its collapsed open. Annex E gives no BJT weights: a BJT applies the same
    # weights to each short and each open. Without a usable area, both weights are 1.
    @staticmethod
    def _area_weights(area_param, instance: str):
        if area_param is None:
            return 1.0, 1.0
        try:
            area = float(area_param[1])
        except (TypeError, ValueError):
            area = float("nan")
        if not area > 0:
            print(f"[DefectEngine::process_defects] Area of {instance} is not a positive number ({area_param[1]}): "
                  f"its short and open weights are 1\n")
            return 1.0, 1.0
        ratio = area / 1e-12 if area < 1e-6 else area
        return math.sqrt(ratio), 1.0 / ratio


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
            if content.name in self._dut:
                components = element[1]
                signatures = element[2]

                comp_num = len(components)
                defect_metadata = []
                # A for loop: every 'continue' below moves to the next component (with a while loop, the
                # 'continue' statements that skip a component without W/L or area never advanced the index)
                for index in range(comp_num):
                    # Subcircuit instances are not defect sites: the elements of an instantiated subcircuit are
                    # enumerated in its own definition (one copy per instance for a hierarchical DUT). Instances of
                    # subcircuits that are not defined in the netlist (e.g. devices wrapped in a subcircuit by a PDK)
                    # are still classified from the instance name.
                    if self._is_subckt_instance(components[index]):
                        continue
                    # Get component category
                    category = ComponentCategorizer.get_category(components[index], True)[0]
                    if category is None:
                        raise ValueError(f"[DefectEngine] Unable to determine category for component {components[index]} in {content.name}")

                    # Check if component is marked as excluded in the manifest file
                    #calculate_weight = True
                    no_2427_defect = False
                    z_w_j = None
                    excluded_components = {c.get("name"): c.get("exclusion_reason") for c in self._excluded_target.get("components", []) if isinstance(c, dict) and c.get("name")}
                    if components[index].name in excluded_components:
                        no_2427_defect = True
                        z_w_j = excluded_components[components[index].name] or f"Component {components[index].name} is marked as excluded from analysis by the manifest file"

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
                                open_weight = 1
                                if c_param is not None:
                                    short_weight = float(c_param[1]) / 1e-13
                                else:
                                    short_weight = 1
                            elif category == ComponentCategory.INDUCTOR:
                                open_weight = 1
                                short_weight = 1

                        # Components merged during optimization or specified as merged in the DUT
                        merged = None
                        merged = m_param[1]

                        if not no_2427_defect:
                            # Both terminals on one node: not a short site (Rule 3.1b), zero weight (Rule 3.1m)
                            short_z_w_j = z_w_j
                            shared = self._shared_node(content.name, nodes[0], nodes[1])
                            if shared is not None:
                                short_weight = 0
                                short_z_w_j = ("Short has a weight of 0 because terminals are nominally connected in the design"
                                               if nodes[0] == nodes[1] else
                                               f"Short has a weight of 0 because terminals are {self._port_tie(shared, nodes[0], nodes[1], content.name)}")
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
                                "z_w_j" : short_z_w_j,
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
                                if parameter[0].lower() == "m":
                                    continue  # multiplier M is not a principal parameter
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                # Check if parameter is marked as excluded
                                for excluded_param in self._excluded_target["parameters"]:
                                    if excluded_param["name"] is not None and parameter[0].lower() == excluded_param[
                                        "name"].lower():
                                        calculate_weight = False
                                        weight = 0
                                        z_w_j = f"Parameter {parameter[0]} is excluded from analysis by the manifest file"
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
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(category, "MIN", float(parameter[1]), None)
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
                                    deviation_corner, pdk_corner_value_max = ComponentCategorizer.get_pdk_corner_value(category, "MAX", float(parameter[1]), None)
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
                            continue

                        if l_param is None:
                            print(f"[DefectEngine::process_defects] Channel length parameter not found for component {components[index].name}. Ignored from the defect universe\n")
                            continue

                        # Get component master, if component is allowed to be analysed
                        if not no_2427_defect:
                            comp_master = signatures[index][0]
                            # Check if the component instance (throw the component master) have to be excluded in reference of the manifest
                            excluded_contents = self._excluded_target["contents"]
                            for excl_cont in excluded_contents:
                                if comp_master == excl_cont["name"]:
                                    no_2427_defect = True
                                    z_w_j = excl_cont.get("exclusion_reason") or f"{comp_master} component is excluded by the analysis as indicated in the manifest file"
                                    break

                        if not no_2427_defect:
                            # Short
                            # All combinations of coupled-nodes must be considered, so 6 shorts will be generated
                            # DG - DS - DB - GS - GB - SB
                            coupled_nodes = ((drain, gate), (drain, source), (drain, bulk), (gate, source), (gate, bulk), (source, bulk))

                            terminal_node = {"D": drain, "G": gate, "S": source, "B": bulk}
                            for t1, t2 in (("D", "G"), ("D", "S"), ("D", "B"), ("G", "S"), ("G", "B"), ("S", "B")):
                                couple = (terminal_node[t1], terminal_node[t2])
                                short_weight = 0
                                z_w_j = None

                                shared = self._shared_node(content.name, couple[0], couple[1])
                                if shared is not None:
                                    # Rule 3.1b needs two distinct nodes; Rule 3.1m: zero weight with justification
                                    if couple[0] == couple[1]:
                                        z_w_j = f"{t1}{t2} short has a weight of 0 because terminals {t1} and {t2} are nominally connected to the same node ({couple[0]})"
                                    else:
                                        z_w_j = f"{t1}{t2} short has a weight of 0 because terminals {t1} and {t2} are {self._port_tie(shared, couple[0], couple[1], content.name)}"
                                elif "B" in (t1, t2):
                                    # any-to-bulk short: uniform weight (IEEE 2427 Annex E example)
                                    short_weight = 1
                                elif (t1, t2) == ("D", "S"):
                                    if float(l_param[1]) > 2e-6:
                                        short_weight = 0
                                        z_w_j = "Source-drain shorts are assigned a weight of 0 in this design for transistors with gates longer than 2 µm, since defects larger than 1.5 µm are not considered reasonably likely"
                                    else:
                                        # weight depends on the channel's aspect ratio (Annex E example)
                                        short_weight = (float(w_param[1]) / float(l_param[1])) * 0.35
                                else:
                                    # drain-gate and gate-source shorts: gate width in um (Annex E example)
                                    short_weight = float(w_param[1]) * 1e6

                                # Components merged during optimization
                                merged = None
                                merged = m_param[1]

                                # Generate a short for couple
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
                                    "n1": couple[0],
                                    "n2": couple[1],
                                }
                                defect_metadata.append(short_defect)

                            # Open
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
                                "name": "open_gate_model",
                                "multiplier": str(int(m_param[1])),
                                "weight": weight * int(m_param[1]),
                                "collapsed": None,
                                "merged": merged,
                                "z_w_j": z_w_j,
                                "d_node": drain,
                                "g_node": gate,
                                "s_node" : source,
                                "g_new_node" : f"{gate}_open"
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
                                if parameter[0].lower() == "m":
                                    continue  # multiplier M is not a principal parameter
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                # Check if parameter is marked as excluded
                                if len(self._excluded_target["parameters"]) > 0:
                                    for excluded_param in self._excluded_target["parameters"]:
                                        if excluded_param["name"] is not None and parameter[0].lower() == excluded_param["name"].lower():
                                            calculate_weight = False
                                            weight = 0
                                            z_w_j = f"Parameter {parameter[0]} is excluded from analysis by the manifest file"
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
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(category, "MIN", float(parameter[1]), parametric_defects_params)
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
                                    deviation_corner, pdk_corner_value_max = ComponentCategorizer.get_pdk_corner_value(category, "MAX", float(parameter[1]), parametric_defects_params)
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
                        # A diode without an area stays in the defect universe, weighted as an area factor 1 (the SPICE default)
                        area_short_weight, area_open_weight = self._area_weights(area_param, f"{content.name}.{components[index].name}")
                        if m_param is None:
                            m_param = ("M", 1)

                        merged = None
                        merged = m_param[1]

                        # Short defect
                        if not no_2427_defect:
                            short_weight = area_short_weight
                            # Both terminals on one node: not a short site (Rule 3.1b), zero weight (Rule 3.1m)
                            short_z_w_j = z_w_j
                            shared = self._shared_node(content.name, nodes[0], nodes[1])
                            if shared is not None:
                                short_weight = 0
                                short_z_w_j = ("Short has a weight of 0 because terminals are nominally connected in the design"
                                               if nodes[0] == nodes[1] else
                                               f"Short has a weight of 0 because terminals are {self._port_tie(shared, nodes[0], nodes[1], content.name)}")
                            short_defect = {
                                "No_2427_defect": False,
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
                                "z_w_j": short_z_w_j,
                                "n1": nodes[0],
                                "n2": nodes[1],
                            }
                            defect_metadata.append(short_defect)

                            # Open defect: the two terminal opens share the open weight of the diode, so that their
                            # collapsed open (Rule 3.5a) weighs as in the Annex E example
                            open_weight = area_open_weight / 2
                            open_defect = {
                                "No_2427_defect": False,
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
                            }
                            defect_metadata.append(open_defect)

                            open_defect = {
                                "No_2427_defect": False,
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
                                if parameter[0].lower() in ("m", "area"):
                                    continue  # the multiplier M and the area set the weights, they are not principal parameters
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                # Check if parameter is marked as excluded
                                for excluded_param in self._excluded_target["parameters"]:
                                    if excluded_param["name"] is not None and parameter[0].lower() == excluded_param[
                                        "name"].lower():
                                        calculate_weight = False
                                        weight = 0
                                        z_w_j = f"Parameter {parameter[0]} is excluded from analysis by the manifest file"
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
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(category, "MIN", float(parameter[1]), None)
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_min = 0

                                if pdk_corner_value_min is not None:
                                    parametric_defect_min = {
                                        "No_2427_defect": False,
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
                                    deviation_corner, pdk_corner_value_max = ComponentCategorizer.get_pdk_corner_value(category, "MAX", float(parameter[1]), None)
                                else:
                                    deviation_corner = None
                                    pdk_corner_value_max = 0

                                if pdk_corner_value_max is not None:
                                    parametric_defect_max = {
                                        "No_2427_defect": False,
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
                            # Diode excluded by the manifest: its exclusion reason
                            record = {
                                "No_2427_defect": True,
                                "component_category": category.value,
                                "defect_instance": f"{content.name}.{components[index].name}",
                                # Maintaining 'z_w_j' key name for parsing reasons. 'rationale' would be more appropriate
                                "z_w_j": z_w_j
                            }
                            defect_metadata.append(record)

                    elif category == ComponentCategory.VCCS or category == ComponentCategory.VCVS or category == ComponentCategory.CCVS or category == ComponentCategory.CCCS or category == ComponentCategory.CURRENT_SOURCE or category == ComponentCategory.VOLTAGE_SOURCE:
                        # Controlled sources (dependent) are considered to be a modeling artifacts and have to be marked as 'No_2427_defects'. Current source and voltage source follows the same rule since they are external components and, consequently, they are not part of the circuitry application
                        no_2427_defect = True
                        if category in (ComponentCategory.CURRENT_SOURCE, ComponentCategory.VOLTAGE_SOURCE):
                            rationale = "Excluded from defect injection because this independent source is a stimulus or measurement element of the netlist (e.g. a 0 V source used as an ammeter) with no physical layout realization on silicon"
                        else:
                            rationale = "Excluded from defect injection because this controlled source is an abstract mathematical modeling artifact with no physical layout realization on silicon"
                        record = {
                            "No_2427_defect": no_2427_defect,
                            "component_category": category.value,
                            "defect_instance": f"{content.name}.{components[index].name}",
                            # Maintaining 'z_w_j' key name for parsing reasons. 'rationale' would be more appropriate
                            "z_w_j": rationale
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
                                    no_2427_defect = True
                                    z_w_j = excl_cont.get("exclusion_reason") or f"{comp_master} component is excluded by the analysis as indicated in the manifest file"
                                    break

                        # Components merged during optimization
                        merged = None
                        merged = m_param[1]

                        if not no_2427_defect:

                            # Short
                            # All combinations of coupled-nodes for a 3-terminal MESFET: DG - DS - GS
                            coupled_nodes = ((drain, gate), (drain, source), (gate, source))
                            for couple in coupled_nodes:
                                calculate_weight = True
                                short_weight = 0
                                z_w_j = None

                                shared = self._shared_node(content.name, couple[0], couple[1])
                                if calculate_weight and shared is not None:
                                    short_weight = 0
                                    if couple[0] == couple[1]:
                                        z_w_j = "Short has a weight of 0 because terminals are nominally connected in the design"
                                    else:
                                        z_w_j = f"Short has a weight of 0 because terminals are {self._port_tie(shared, couple[0], couple[1], content.name)}"
                                    calculate_weight = False

                                if calculate_weight:
                                    if w_param is not None and l_param is not None:
                                        if couple[1] == gate or couple[0] == gate:
                                            short_weight = float(w_param[1])
                                        elif couple[0] == drain and couple[1] == source:
                                            if float(l_param[1]) > 2e-6:
                                                short_weight = 0
                                                z_w_j = "Source-drain shorts are assigned a weight of 0 in this design for transistors with gates longer than 2 µm, since defects larger than 1.5 µm are not considered reasonably likely"
                                            else:
                                                short_weight = (float(w_param[1]) / float(l_param[1])) * 0.35
                                    elif area_param is not None:
                                        short_weight = math.sqrt(float(area_param[1]) / (1e-6 ** 2))
                                    else:
                                        # Default fallback value precised by the standard
                                        short_weight = 1.0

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
                                    "weight": short_weight * int(m_param[1]),
                                    "collapsed": None,
                                    "merged": merged,
                                    "z_w_j": z_w_j,
                                    "n1": couple[0],
                                    "n2": couple[1]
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
                                "n2": drain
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
                                "n2": gate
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
                                "n2": source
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
                                if parameter[0].lower() == "m":
                                    continue  # multiplier M is not a principal parameter
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                # Check if parameter is marked as excluded
                                if len(self._excluded_target["parameters"]) > 0:
                                    for excluded_param in self._excluded_target["parameters"]:
                                        if excluded_param["name"] is not None and parameter[0].lower() == \
                                                excluded_param["name"].lower():
                                            calculate_weight = False
                                            weight = 0
                                            z_w_j = f"Parameter {parameter[0]} is excluded from analysis by the manifest file"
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
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(category, "MIN", float(parameter[1]), None)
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
                                    deviation_corner, pdk_corner_value_max = ComponentCategorizer.get_pdk_corner_value(category, "MAX", float(parameter[1]), None)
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
                        # Without an area, weights 1
                        area_short_weight, area_open_weight = self._area_weights(area_param, f"{content.name}.{components[index].name}")

                        # Get component master, if component is allowed to be analysed
                        if not no_2427_defect:
                            comp_master = signatures[index][0]

                            # Check if the component instance (through the component master) has to be excluded in reference of the manifest
                            excluded_contents = self._excluded_target["contents"]
                            for excl_cont in excluded_contents:
                                if comp_master == excl_cont["name"]:
                                    no_2427_defect = True
                                    z_w_j = excl_cont.get("exclusion_reason") or f"{comp_master} component is excluded by the analysis as indicated in the manifest file"
                                    break

                        # Components merged during optimization
                        merged = None
                        merged = m_param[1]

                        if not no_2427_defect:
                            # Short
                            # All combinations of coupled-nodes must be considered (3 shorts for 3-terminal BJT, 6 shorts if substrate is present)
                            if substrate is not None:
                                coupled_nodes = (
                                    (collector, base), (collector, emitter), (collector, substrate),
                                    (base, emitter), (base, substrate), (emitter, substrate)
                                )
                            else:
                                coupled_nodes = ((collector, base), (collector, emitter), (base, emitter))

                            for couple in coupled_nodes:
                                calculate_weight = True
                                short_weight = 0
                                z_w_j = None

                                shared = self._shared_node(content.name, couple[0], couple[1])
                                if calculate_weight and shared is not None:
                                    short_weight = 0
                                    if couple[0] == couple[1]:
                                        z_w_j = "Short has a weight of 0 because terminals are nominally connected in the design"
                                    else:
                                        z_w_j = f"Short has a weight of 0 because terminals are {self._port_tie(shared, couple[0], couple[1], content.name)}"
                                    calculate_weight = False

                                if calculate_weight:
                                    if substrate is not None and couple[1] == substrate:
                                        # Substrate short has uniform weight
                                        short_weight = 1.0
                                    else:
                                        # From the area; without an area, the default fallback value precised by the standard
                                        short_weight = area_short_weight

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
                                    "weight": short_weight * int(m_param[1]),
                                    "collapsed": None,
                                    "merged": merged,
                                    "z_w_j": z_w_j,
                                    "n1": couple[0],
                                    "n2": couple[1]
                                }
                                defect_metadata.append(short_defect)

                            # Open
                            # Inject an open on every terminal. If area parameter is present, weight scales inversely with area, otherwise uniform weight (1.0)
                            open_weight = area_open_weight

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
                                "n2": collector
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
                                "n2": base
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
                                "n2": emitter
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
                                    "n2": substrate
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
                                if parameter[0].lower() in ("m", "area"):
                                    continue  # the multiplier M and the area set the weights, they are not principal parameters
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                # Check if parameter is marked as excluded
                                if len(self._excluded_target["parameters"]) > 0:
                                    for excluded_param in self._excluded_target["parameters"]:
                                        if excluded_param["name"] is not None and parameter[0].lower() == excluded_param["name"].lower():
                                            calculate_weight = False
                                            weight = 0
                                            z_w_j = f"Parameter {parameter[0]} is excluded from analysis by the manifest file"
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
                                    deviation_corner, pdk_corner_value_min = ComponentCategorizer.get_pdk_corner_value(category, "MIN", float(parameter[1]), None)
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
                                        category, "MAX", float(parameter[1]), None)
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
                                    no_2427_defect = True
                                    z_w_j = excl_cont.get("exclusion_reason") or f"{comp_master} component is excluded by the analysis as indicated in the manifest file"
                                    break

                        # Components merged during optimization
                        merged = None
                        merged = m_param[1]

                        if not no_2427_defect:
                            # Short
                            # All combinations of coupled-nodes for a 3-terminal JFET: DG - DS - GS
                            coupled_nodes = ((drain, gate), (drain, source), (gate, source))

                            for couple in coupled_nodes:
                                calculate_weight = True
                                short_weight = 0
                                z_w_j = None

                                shared = self._shared_node(content.name, couple[0], couple[1])
                                if calculate_weight and shared is not None:
                                    short_weight = 0
                                    if couple[0] == couple[1]:
                                        z_w_j = "Short has a weight of 0 because terminals are nominally connected in the design"
                                    else:
                                        z_w_j = f"Short has a weight of 0 because terminals are {self._port_tie(shared, couple[0], couple[1], content.name)}"
                                    calculate_weight = False

                                if calculate_weight:
                                    if w_param is not None and l_param is not None:
                                        if couple[1] == gate or couple[0] == gate:
                                            short_weight = float(w_param[1])
                                        elif couple[0] == drain and couple[1] == source:
                                            if float(l_param[1]) > 2e-6:
                                                short_weight = 0
                                                z_w_j = "Source-drain shorts are assigned a weight of 0 in this design for transistors with gates longer than 2 µm, since defects larger than 1.5 µm are not considered reasonably likely"
                                            else:
                                                short_weight = (float(w_param[1]) / float(l_param[1])) * 0.35
                                    elif area_param is not None:
                                        short_weight = math.sqrt(float(area_param[1]) / (1e-6 ** 2))
                                    else:
                                        # Default fallback value precised by the standard
                                        short_weight = 1.0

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
                                    "weight": short_weight * int(m_param[1]),
                                    "collapsed": None,
                                    "merged": merged,
                                    "z_w_j": z_w_j,
                                    "n1": couple[0],
                                    "n2": couple[1]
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
                                "n2": drain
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
                                "n2": gate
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
                                "n2": source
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
                                if parameter[0].lower() == "m":
                                    continue  # multiplier M is not a principal parameter
                                weight = 1.0
                                calculate_weight = True
                                z_w_j = None
                                # Check if parameter is marked as excluded
                                if len(self._excluded_target["parameters"]) > 0:
                                    for excluded_param in self._excluded_target["parameters"]:
                                        if excluded_param["name"] is not None and parameter[0].lower() == excluded_param["name"].lower():
                                            calculate_weight = False
                                            weight = 0
                                            z_w_j = f"Parameter {parameter[0]} is excluded from analysis by the manifest file"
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
                                        category, "MIN", float(parameter[1]), None)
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
                                        category, "MAX", float(parameter[1]), None)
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

                # Hierarchical DUT: instance path of every record (e.g. xi83.xi7.M1) besides the copy name
                if content.name in self._instance_paths:
                    for record in defect_metadata:
                        element = record["defect_instance"].split(".", 1)[1]
                        record["instance_path"] = f"{self._instance_paths[content.name]}.{element}"
                defect_universe_raw[content.name] = defect_metadata

        print("[DefectEngine::process_defect] Analysis completed")
        return defect_universe_raw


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
                    defect_data["n2"]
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
                        defect_data["n2"]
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
                    defect_data["parameter_name"],
                    defect_data["typical_value"],
                    defect_data["pdk_corner_value"]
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
