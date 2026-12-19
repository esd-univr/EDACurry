# @author: Christian Checchetti (chris22checchetti@gmail.com
# The universe class analyses the circuit and provide the defect universe details and the defect universe

from .utility import Optimizer, ComponentCategorizer, ComponentCategory, DefectType, dut_subckt_names, positional_value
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

    # How the characteristic performance of each element type is deviated by its two parametric defects, MIN (too low)
    # and MAX (too high) (Recommendations 3.1n and 3.2r): (mode, principal quantity, parameters with the sign of their
    # effect on the performance).
    # "single": the element has one principal quantity with its process corners (its value, the saturation current,
    #   the ratio W/L of Table E.3), which is deviated through one instance parameter, the first of the list that the
    #   instance has, the others staying as they are. A parameter with a negative sign is inversely proportional to the
    #   quantity (e.g. the width of a resistor). The ratio W/L of a MOSFET is deviated through W: moving W and L in
    #   opposite directions by the corner of W/L would deviate the ratio twice as much.
    # "combined": every parameter of the list that the instance has is a principal parameter with its own corners; the
    #   defect moves all of them at once (Note 1 of Recommendation 3.2r), each in the direction that lowers (MIN) or
    #   raises (MAX) the current drive of the transistor: series resistances, junction capacitances and the Early
    #   voltage lower it.
    performance_parameters = {
        "resistor": ("single", "r", (("r", 1), ("value", 1), ("l", 1), ("rhs", 1), ("w", -1))),
        "capacitor": ("single", "c", (("c", 1), ("cap", 1), ("area", 1), ("tox", -1), ("thick", -1))),
        "inductor": ("single", "l", (("l", 1),)),
        "diode": ("single", "is", (("is", 1),)),
        "mosfet": ("single", "w_over_l", (("w", 1),)),
        "bjt": ("combined", None, (("is", 1), ("bf", 1), ("vaf", -1), ("rb", -1), ("rc", -1), ("re", -1), ("cje", -1), ("cjc", -1))),
        "jfet": ("combined", None, (("vto", 1), ("vt0", 1), ("beta", 1), ("lambda", 1), ("rd", -1), ("rs", -1), ("is", 1), ("cgs", -1), ("cgd", -1))),
        "mesfet": ("combined", None, (("vt0", 1), ("beta", 1), ("alpha", 1), ("lambda", 1), ("rd", -1), ("rs", -1), ("is", 1))),
    }

    # Process corners assumed when the manifest gives none ("pdk_corners"): relative deviation from typical, the same
    # on both sides. 27.5 % for the W/L of a MOSFET and 25 % for the other quantities, as before.
    assumed_corners = {"mosfet": 0.275}
    assumed_corner = 0.25

    # Terminal names of the element types that the tool enumerates, in the order of the nodes of the instance line.
    # They say what each defect is applied to (Rule 3.1g(4)) and which node is on which terminal (Rule 3.1f(2)).
    # The two terminals of a resistor, capacitor or inductor are not distinguishable: P and N are the first and the
    # second node. A third node of a two-terminal element (bulk) and the nodes after the fourth of a transistor get no
    # defect, as before.
    terminal_names = {
        "resistor": ("P", "N"),
        "capacitor": ("P", "N"),
        "inductor": ("P", "N"),
        "diode": ("A", "C"),
        "mosfet": ("D", "G", "S", "B"),
        "mesfet": ("D", "G", "S"),
        "jfet": ("D", "G", "S"),
        "bjt": ("C", "B", "E", "S")
    }

    # Justifications of the two kinds of defects that the tool excludes on purpose with a weight of 0 (Rule 3.1m), in
    # the tool's own words. The Defect Coverage Summary prints them with the number of defects that each one covers.
    # Drain-source short of a transistor whose channel is longer than 2 um (the threshold of process_defects): the
    # largest spot defect that the tool considers is 1.5 um wide and cannot reach across such a channel.
    LONG_CHANNEL_JUSTIFICATION = ("Excluded with weight 0: the channel of this transistor is longer than 2 µm, and a spot defect "
                                  "wide enough to bridge drain and source across it (more than 1.5 µm) is taken as too improbable "
                                  "to be a short site")
    # Open of the bulk (MOSFET) or substrate (BJT) terminal, left out when the manifest sets include_bulk_opens to
    # false (Permission 3.1z)
    SHARED_WELL_JUSTIFICATION = ("Excluded with weight 0 on request of the manifest (include_bulk_opens is false): the {terminal} "
                                 "of this transistor is common to the other transistors on it, and an open that isolates this "
                                 "terminal from it is taken as too improbable to be a defect site")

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
        # Name and ports of each of them, for the element list (terminals of the subcircuit instances)
        self._subckt_ports = {c.name.lower(): (c.name, [n.name for n in c.nodes]) for c in self._circuit.content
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
        # Elements that the tool merged (Permission 3.1x), as reported by Optimizer.optimize_merge in the manifest:
        # {"<subcircuit>.<element>": number of merged design-intent elements}
        self._merged_elements = manifest_data.get("merged_elements") or {}
        # Instances whose multiplier M is not a whole number of devices (see _multiplier)
        self._unresolved_multipliers = []
        # Every circuit element of the DUT subcircuits, with or without defects (Rule 3.1f): {subcircuit: [element]}
        self._elements = {}
        # Parametric defects: DF_PDK (Rule 3.2c; 2.0 by default, Recommendation 3.2q) and the process corners of the
        # principal quantities, optional manifest keys "df_pdk" and "pdk_corners", e.g.
        #   "pdk_corners": {"mosfet.w_over_l": {"low": -0.34, "high": 0.14}, "resistor.r": {"low": -0.25, "high": 0.25}}
        # (relative deviations of the two corners from typical). Quantities: resistor.r, capacitor.c, inductor.l,
        # diode.is, mosfet.w_over_l, and <type>.<parameter> for bjt, jfet and mesfet.
        self._df_pdk = self._read_df_pdk(manifest_data)
        self._pdk_corners = self._read_pdk_corners(manifest_data)
        self._corners_used = {}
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


    # Multiplier M of an instance: (factor of the weights, True if the instance has M >= 2 parallel devices, note).
    # An M that is not a whole number of devices (a fraction, or an expression that the tool does not evaluate) cannot
    # be split into devices: the instance keeps the previous behaviour (one open per terminal, which disconnects the
    # whole instance, weights multiplied by the integer part of M when it is a number) and its records carry a note.
    def _multiplier(self, parameters, instance: str):
        m_param = self._param(parameters, "m")
        if m_param is None:
            return 1, False, None
        value = m_param[1]
        if isinstance(value, (int, float)) and not isinstance(value, bool) and math.isfinite(value) and value >= 1 and value == int(value):
            return int(value), value >= 2, None
        try:
            factor = max(1, int(float(value)))
        except (TypeError, ValueError, OverflowError):
            factor = 1
        shown = "an expression that the tool does not evaluate" if value is None else str(value)
        self._unresolved_multipliers.append(instance)
        return factor, False, (f"The multiplier M of the instance ({shown}) is not a whole number of parallel devices: the opens "
                               f"disconnect the whole instance and the weights use M = {factor}")


    @staticmethod
    def _read_df_pdk(manifest_data: dict) -> float:
        df_pdk = manifest_data.get("df_pdk", 2.0)
        if isinstance(df_pdk, bool) or not isinstance(df_pdk, (int, float)) or not df_pdk > 0:
            raise ValueError(f"[DefectEngine] Manifest key df_pdk must be a positive number, not {df_pdk!r}")
        return float(df_pdk)


    @staticmethod
    def _read_pdk_corners(manifest_data: dict) -> dict:
        corners = {}
        for key, corner in (manifest_data.get("pdk_corners") or {}).items():
            number = lambda v: isinstance(v, (int, float)) and not isinstance(v, bool)
            if not isinstance(corner, dict) or not number(corner.get("low")) or not number(corner.get("high")) \
                    or not -1 < corner["low"] <= 0 or not corner["high"] >= 0:
                raise ValueError(f"[DefectEngine] Manifest key pdk_corners: {key} must give the relative deviations of the two "
                                 f"corners from typical as {{\"low\": -1 < x <= 0, \"high\": y >= 0}}, not {corner!r}")
            corners[str(key).lower()] = (float(corner["low"]), float(corner["high"]))
        return corners


    # Process corners of a principal quantity: (low, high, source), relative deviations from typical. The source is
    # "manifest" or "assumed".
    def _corner(self, category: str, quantity: str):
        key = f"{category}.{quantity}"
        if key in self._pdk_corners:
            low, high = self._pdk_corners[key]
            source = "manifest"
        else:
            high = self.assumed_corners.get(category, self.assumed_corner)
            low, source = -high, "assumed"
        self._corners_used[key] = {"low": low, "high": high, "source": source}
        return low, high, source


    # Value of a parameter that sets a weight, if it is a positive number; otherwise None (the default weight is used)
    @staticmethod
    def _positive(parameter, instance: str):
        if parameter is None:
            return None
        try:
            value = float(parameter[1])
        except (TypeError, ValueError):
            value = float("nan")
        if not value > 0:
            print(f"[DefectEngine::process_defects] {parameter[0]} of {instance} is not a positive number ({parameter[1]}): "
                  f"its short and open weights are the default ones\n")
            return None
        return value


    # Parameter of an element by its (lowercase) name, as the (name, value) pair of the element signature, or None
    @staticmethod
    def _param(parameters, *names):
        found = None
        for parameter in parameters:
            if isinstance(parameter[0], str) and parameter[0].lower() in names:
                found = parameter
        return found


    # Reason for which the manifest excludes an element from defect injection, by its name or by its master, or None
    def _manifest_exclusion(self, name: str, master, by_master: bool):
        excluded_components = {c.get("name"): c.get("exclusion_reason") for c in self._excluded_target.get("components", [])
                               if isinstance(c, dict) and c.get("name")}
        if name in excluded_components:
            return excluded_components[name] or f"Component {name} is marked as excluded from analysis by the manifest file"
        if by_master:
            for excl_cont in self._excluded_target["contents"]:
                if master == excl_cont["name"]:
                    return excl_cont.get("exclusion_reason") or f"{master} component is excluded by the analysis as indicated in the manifest file"
        return None


    # Record of an element without defects: excluded by the manifest, or not a defect site (Rule 3.1f(4))
    @staticmethod
    def _excluded_record(el: dict, reason: str) -> dict:
        return {
            "No_2427_defect": True,
            "component_category": el["category"].value if el["category"] else "unknown",
            "defect_instance": el["instance"],
            # Maintaining 'z_w_j' key name for parsing reasons. 'rationale' would be more appropriate
            "z_w_j": reason
        }


    # Record of an element that the tool cannot handle. It must not vanish from the Defect Universe Details: it is
    # listed with No_2427_defect and the reason (Rule 3.1f(4)), and counted (get_unsupported_elements), so that the
    # Defect Coverage Summary can declare that the defect universe does not cover it.
    def _unsupported_record(self, el: dict, reason: str) -> dict:
        el["row"]["supported"] = False
        print(f"[DefectEngine::process_defects] {el['instance']}: {reason}")
        return self._excluded_record(el, reason)


    # Record of a short between two terminals of an element (Rule 3.1b). 'weight' is the weight of one device: the
    # record weighs M times as much, since each of the M parallel devices of the instance has this short site and all
    # of them give the same topology. Two terminals on one node of the design are not a short site (Rule 3.1b): the
    # record stays, with weight 0 and its justification (Rule 3.1m), so that every pair of terminals is accounted for.
    def _short_record(self, el: dict, t1: str, t2: str, weight: float, z_w_j, same_node_text=None) -> dict:
        n1, n2 = el["terminals"][t1], el["terminals"][t2]
        shared = self._shared_node(el["cell"], n1, n2)
        if shared is not None:
            weight = 0
            if same_node_text is not None:
                z_w_j = same_node_text(shared, n1, n2)
            elif n1 == n2:
                z_w_j = "Short has a weight of 0 because terminals are nominally connected in the design"
            else:
                z_w_j = f"Short has a weight of 0 because terminals are {self._port_tie(shared, n1, n2, el['cell'])}"
        return {
            "No_2427_defect": False,
            "component_category": el["category"].value,
            "defect_type": DefectType.SHORT,
            "open_gate": False,
            "defect_id": self._id_generator.generate_id(DefectType.SHORT),
            "defect_instance": el["instance"],
            "name": "short_model",
            "multiplier": str(el["m"]),
            "weight": weight * el["m"],
            "collapsed": None,     # not considered at this stage
            "merged": el["merged"],
            "z_w_j": z_w_j,
            "n1": n1,
            "n2": n2,
            "terminals": [t1, t2],
            **({"note": el["note"]} if el["note"] else {}),
        }


    # Record of an open in one terminal of an element (Rule 3.1a), with the model 'open_model' or, for the second open
    # of a MOSFET gate, 'open_gate_model' (Rule 3.2h). 'open_scope' says what is disconnected:
    #   "terminal"  the terminal of an instance with one device (M = 1);
    #   "one_of_m"  the terminal of one of the M parallel devices of the instance: it stands for the M equivalent opens,
    #               one per device (Recommendation 3.1u), so 'weight' is M times the weight of one and 'collapsed' is M;
    #   "instance"  the connection of the whole instance (the merged node of Permission 3.2s), or a terminal that its
    #               devices share (bulk, substrate).
    def _open_record(self, el: dict, terminal: str, model: str, weight: float, scope: str, z_w_j=None) -> dict:
        node = el["terminals"][terminal]
        record = {
            "No_2427_defect": False,
            "component_category": el["category"].value,
            "defect_type": DefectType.OPEN,
            "open_gate": model == "open_gate_model",
            "defect_id": self._id_generator.generate_id(DefectType.OPEN),
            "defect_instance": el["instance"],
            "name": model,
            "multiplier": str(el["m"]),
            "weight": weight,
            "collapsed": el["m"] if scope == "one_of_m" else None,
            "merged": el["merged"],
            "z_w_j": z_w_j,
        }
        if model == "open_gate_model":
            record.update({"d_node": el["terminals"]["D"], "g_node": node, "s_node": el["terminals"]["S"], "g_new_node": f"{node}_open"})
        else:
            record.update({"n1": node, "n2": node})
        record.update({"terminals": [terminal], "terminal_index": el["terminal_index"][terminal], "open_scope": scope})
        if el["note"]:
            record["note"] = el["note"]
        return record


    # Opens in one terminal of an element (Rule 3.1a). 'weights' gives, for each open model of the terminal (two for a
    # MOSFET gate), the weight of the open in one device; 'instance_weights' the weight of the open in the connection
    # of a whole instance of M >= 2 parallel devices.
    # An instance with M >= 2 devices has both opens of Table E.1 for each terminal: the open in one of its M devices,
    # which is the open that Rule 3.1a asks for each device (Recommendation 3.1u collapses the M of them), and the
    # open of the whole instance (Permission 3.2s), weighted as one connection.
    def _open_records(self, el: dict, terminal: str, weights: dict, instance_weights: dict) -> list:
        if not el["split"]:
            # M = 1; or an M that is not an integer number of devices: the open disconnects the instance and weighs
            # M times the open of one device, as before (the records carry a note)
            return [self._open_record(el, terminal, model, weight * el["m"], "terminal") for model, weight in weights.items()]
        records = [self._open_record(el, terminal, model, weight * el["m"], "one_of_m") for model, weight in weights.items()]
        records += [self._open_record(el, terminal, model, weight, "instance") for model, weight in instance_weights.items()]
        return records


    # Open in a terminal on a well or substrate that the devices of the instance share (MOSFET bulk, BJT substrate):
    # one open for the whole instance, whose weight does not grow with M. The opens in the bulk of each of the M
    # devices are not enumerated: the devices of an instance share the well (Permission 3.1z).
    def _shared_open_record(self, el: dict, terminal: str, weight: float, z_w_j=None) -> dict:
        return self._open_record(el, terminal, "open_model", weight, "instance" if el["split"] else "terminal", z_w_j)


    # Parametric defects of an element (Recommendations 3.1n and 3.2r): one MIN and one MAX, which make its characteristic
    # performance too low and too high (see performance_parameters). Each record names every parameter that it changes,
    # with the typical value, the value at the process corner and the defective value of Rules 3.2d and 3.2e for
    # DF_PDK; 'parameter_name', 'typical_value' and 'pdk_corner_value' repeat the first one. An element without any of
    # its principal parameters on the instance line has no parametric defect. The value of a resistor, capacitor or
    # inductor written without a name is its principal parameter ('r', 'c', 'l'), marked "positional" in the list.
    def _parametric_records(self, el: dict, parameters) -> list:
        category = el["category"].value
        mode, quantity, candidates = self.performance_parameters[category]
        present = [(self._param(parameters, name), sign) for name, sign in candidates if self._param(parameters, name) is not None]
        if not present:
            return []
        if mode == "single":
            present = present[:1]
        excluded = {str(e["name"]).lower() for e in self._excluded_target["parameters"] if e["name"] is not None}

        records = []
        for direction in ("MIN", "MAX"):
            changed, reasons, sources, labels = [], [], set(), []
            for parameter, sign in present:
                name = parameter[0]
                if name.lower() in excluded:
                    reasons.append(f"Parameter {name} is excluded from analysis by the manifest file")
                    continue
                try:
                    typical = float(parameter[1])
                except (TypeError, ValueError):
                    reasons.append(f"The typical value of parameter {name} is not a number: its defective value cannot be computed")
                    continue
                low, high, source = self._corner(category, quantity if mode == "single" else name.lower())
                if mode == "single":
                    # Corner and defective value of the principal quantity, on the side of the defect; the parameter
                    # follows the quantity, in proportion or in inverse proportion
                    factor = round(1 + (high if direction == "MAX" else low), 12)
                    if sign > 0:
                        corner_value = typical * factor
                        defective = ComponentCategorizer.calculate_defective_param_value(typical, corner_value, direction, self._df_pdk)
                    else:
                        corner_value = typical / factor
                        defective = typical / ComponentCategorizer.calculate_defective_param_value(1.0, factor, direction, self._df_pdk)
                else:
                    # A parameter that lowers the performance moves the other way
                    side = direction if sign > 0 else ("MIN" if direction == "MAX" else "MAX")
                    corner_value = typical * round(1 + (high if side == "MAX" else low), 12)
                    defective = ComponentCategorizer.calculate_defective_param_value(typical, corner_value, side, self._df_pdk)
                changed.append({"name": name, "typical_value": typical, "corner_value": corner_value, "defective_value": defective})
                if name.lower() == el.get("positional_value"):
                    # The value is written without a name on the instance line ("R1 a b 10k"): the injection finds it
                    # by its position
                    changed[-1]["positional"] = True
                sources.add(source)
                labels.append(f"±{high * 100:g}%" if high == -low else f"{low * 100:+g}%/{high * 100:+g}%")
            first = changed[0] if changed else None
            # A defect without parameters (excluded by the manifest) still names its first parameter and its value
            try:
                unchanged_value = float(present[0][0][1])
            except (TypeError, ValueError):
                unchanged_value = None
            record = {
                "No_2427_defect": False,
                "component_category": category,
                "defect_type": DefectType.PARAMETRIC,
                "open_gate": False,
                "defect_id": self._id_generator.generate_id(DefectType.PARAMETRIC),
                "defect_instance": el["instance"],
                "name": direction,
                "multiplier": str(el["m"]),
                "weight": 1.0 if changed else 0,    # Parametric defects have uniform weight (Recommendation 3.5g)
                "collapsed": None,
                "merged": el["merged"],
                "z_w_j": None if changed else "; ".join(reasons),
                "parameter_name": first["name"] if first else present[0][0][0],
                "typical_value": first["typical_value"] if first else unchanged_value,
                "deviation_corner": labels[0] if labels else None,
                "pdk_corner_value": first["corner_value"] if first else None,
                "principal_quantity": quantity if mode == "single" else "+".join(c["name"].lower() for c in changed),
                "parameters": changed,
                "corner_source": None if not sources else sources.pop() if len(sources) == 1 else "mixed",
                "df_pdk": self._df_pdk,
            }
            if el["note"]:
                record["note"] = el["note"]
            records.append(record)
        return records


    # Records of one element of a DUT subcircuit: its defects, or the reason for which it has none. The element is
    # also added to the element list of the Defect Universe Details (Rule 3.1f): hierarchical instance name, element
    # type, model, node on each terminal with the terminal name, multiplier, No_2427_defect and its reason.
    def _element_records(self, cell: str, component, signature) -> list:
        master, nodes, parameters = signature
        row = {
            "instance_name": f"{cell}.{component.name}",
            "element_type": None,
            "model": master or None,
            "terminals": {},
            "multiplier": None,
            "merged": None,
            "No_2427_defect": False,
            "exclusion_reason": None,
            "supported": True,      # False: the tool cannot enumerate the defects of this element
            "defects": 0,           # number of its entries in the Defect Universe Details
        }
        if cell in self._instance_paths:
            row["instance_path"] = f"{self._instance_paths[cell]}.{component.name}"
        self._elements.setdefault(cell, []).append(row)

        records = self._records_of(cell, component, signature, row)
        excluded = [r for r in records if r.get("No_2427_defect")]
        if excluded:
            row["No_2427_defect"] = True
            row["exclusion_reason"] = excluded[0]["z_w_j"]
        row["defects"] = sum(1 for r in records if "defect_type" in r)
        return records


    def _records_of(self, cell: str, component, signature, row: dict) -> list:
        master, nodes, parameters = signature
        instance = f"{cell}.{component.name}"
        # Subcircuit instances are not defect sites: the elements of an instantiated subcircuit are enumerated in its
        # own definition (one copy per instance for a hierarchical DUT). Instances of subcircuits that are not defined
        # in the netlist (e.g. devices wrapped in a subcircuit by a PDK) are still classified from the instance name.
        if self._is_subckt_instance(component):
            row["element_type"] = "subcircuit_instance"
            definition, ports = self._subckt_ports[master.lower()]
            row["terminals"] = {(ports[i] if i < len(ports) else f"node{i + 1}"): node for i, node in enumerate(nodes)}
            if definition in self._dut:
                row["expanded_in"] = definition             # its elements are listed under that subcircuit
                return []
            # A subcircuit outside the DUT subcircuits of the manifest: the tool does not descend into it
            el = {"instance": instance, "category": None, "row": row}
            record = self._unsupported_record(el, f"Instance of subcircuit {master}, which is not one of the DUT subcircuits: "
                                                  f"the tool does not enumerate the defects of its elements")
            record["component_category"] = "subcircuit_instance"
            return [record]

        category = ComponentCategorizer.get_category(component, True)
        category = category[0] if category else None
        names = self.terminal_names.get(category.value, ()) if category else ()
        row["element_type"] = category.value if category else "unknown"
        row["terminals"] = {(names[i] if i < len(names) else f"node{i + 1}"): node for i, node in enumerate(nodes)}
        if category is None:
            return [self._unsupported_record({"instance": instance, "category": None, "row": row},
                                             f"The tool cannot tell the element type of {component.name} from its name: no defect is enumerated for it")]

        m, split, note = self._multiplier(parameters, instance)
        el = {
            "cell": cell,
            "instance": instance,
            "category": category,
            "m": m,                 # multiplier M of the instance (weights)
            "split": split,         # the instance has M >= 2 parallel devices: opens in one device and in the instance
            "note": note,
            # Number of design-intent elements that the tool merged into this one (Rule 3.1l), None if it merged none.
            # The multiplier M says how many devices are in parallel, whoever wrote it.
            "merged": self._merged_elements.get(instance),
            "terminals": dict(zip(names, nodes)),
            "terminal_index": {name: index for index, name in enumerate(names[:len(nodes)])},
            "row": row,
        }
        row["multiplier"] = m
        row["merged"] = el["merged"]
        if note:
            row["note"] = note

        if category in (ComponentCategory.VCCS, ComponentCategory.VCVS, ComponentCategory.CCVS, ComponentCategory.CCCS,
                        ComponentCategory.CURRENT_SOURCE, ComponentCategory.VOLTAGE_SOURCE):
            # Controlled sources (dependent) are considered to be a modeling artifacts and have to be marked as 'No_2427_defects'. Current source and voltage source follows the same rule since they are external components and, consequently, they are not part of the circuitry application
            if category in (ComponentCategory.CURRENT_SOURCE, ComponentCategory.VOLTAGE_SOURCE):
                rationale = "Excluded from defect injection because this independent source is a stimulus or measurement element of the netlist (e.g. a 0 V source used as an ammeter) with no physical layout realization on silicon"
            else:
                rationale = "Excluded from defect injection because this controlled source is an abstract mathematical modeling artifact with no physical layout realization on silicon"
            return [self._excluded_record(el, rationale)]

        handlers = {
            ComponentCategory.RESISTOR: (self._two_terminal_records, 2), ComponentCategory.CAPACITOR: (self._two_terminal_records, 2),
            ComponentCategory.INDUCTOR: (self._two_terminal_records, 2), ComponentCategory.DIODE: (self._diode_records, 2),
            ComponentCategory.MOSFET: (self._mosfet_records, 4), ComponentCategory.MESFET: (self._fet_records, 3),
            ComponentCategory.JFET: (self._fet_records, 3), ComponentCategory.BJT: (self._bjt_records, 3),
        }
        if category not in handlers:
            return [self._unsupported_record(el, f"The tool does not support elements of type {category.value}: no defect is enumerated for {component.name}")]
        handler, needed_nodes = handlers[category]
        if len(nodes) < needed_nodes:
            return [self._unsupported_record(el, f"{component.name} has {len(nodes)} nodes, fewer than the {needed_nodes} of a {category.value}: "
                                                 f"the tool does not enumerate its defects")]
        return handler(el, component, master, parameters)


    # Resistors, capacitors and inductors
    def _two_terminal_records(self, el: dict, component, master, parameters) -> list:
        category = el["category"]
        exclusion = self._manifest_exclusion(component.name, master, by_master=False)
        if exclusion is not None:
            return [self._excluded_record(el, exclusion)]

        # A value written without a name ("R1 a b 10k") is in 'parameters' under the name of the principal parameter
        # (see utility.positional_value)
        el["positional_value"] = positional_value(component)[0]

        # Find weight for short and open using the weighting list of the Annex E example (E.2)
        resistance = self._positive(self._param(parameters, "r"), el["instance"])
        capacitance = self._positive(self._param(parameters, "c"), el["instance"])
        open_weight = 1         # per terminal: capacitors, inductors and the default of the list
        short_weight = 1        # Default fallback value precised by the standard
        if category == ComponentCategory.RESISTOR and resistance is not None:
            # The open weight of the list, R / 800 ohm, is the weight of the open of the resistor, i.e. of its
            # collapsed open (rows D4, D6 and D8 of Table E.1): each of the two terminal opens takes half of it, as
            # for the diode, so that their sum (Rule 3.5a) is the value of the example with or without collapsing
            open_weight = resistance / 800 / 2
            short_weight = 800 / resistance
        elif category == ComponentCategory.CAPACITOR and capacitance is not None:
            # The list has two reference capacitances: 100 fF for design-intent capacitors and 50 fF for capacitors
            # below 20 fF (parasitics between interconnects), rows D11 and D12 of Table E.1
            short_weight = capacitance / 100e-15 if capacitance >= 20e-15 else capacitance / 50e-15

        records = [self._short_record(el, "P", "N", short_weight, None)]
        for terminal in ("P", "N"):
            records.extend(self._open_records(el, terminal, {"open_model": open_weight}, {"open_model": 1}))
        records.extend(self._parametric_records(el, parameters))
        return records


    def _diode_records(self, el: dict, component, master, parameters) -> list:
        exclusion = self._manifest_exclusion(component.name, master, by_master=False)
        if exclusion is not None:
            return [self._excluded_record(el, exclusion)]

        # A diode without an area stays in the defect universe, weighted as an area factor 1 (the SPICE default)
        area_short_weight, area_open_weight = self._area_weights(self._param(parameters, "area"), el["instance"])
        records = [self._short_record(el, "A", "C", area_short_weight, None)]
        # Open defect: the two terminal opens share the open weight of the diode, so that their collapsed open
        # (Rule 3.5a) weighs as in the Annex E example
        for terminal in ("A", "C"):
            records.extend(self._open_records(el, terminal, {"open_model": area_open_weight / 2}, {"open_model": 1}))
        # The multiplier M and the area set the weights, they are not principal parameters
        records.extend(self._parametric_records(el, parameters))
        return records


    def _mosfet_records(self, el: dict, component, master, parameters) -> list:
        w_param = self._param(parameters, "w")                  # Channel width
        l_param = self._param(parameters, "l")                  # Channel length
        exclusion = self._manifest_exclusion(component.name, master, by_master=True)
        if exclusion is not None:
            return [self._excluded_record(el, exclusion)]
        if w_param is None or l_param is None:
            # The weights of the shorts need the channel width and length
            missing = "width (W)" if w_param is None else "length (L)"
            return [self._unsupported_record(el, f"Channel {missing} parameter not found for {component.name}: the tool does not "
                                                 f"enumerate the defects of a MOSFET without it")]

        width, length = float(w_param[1]), float(l_param[1])
        records = []
        # Short
        # All combinations of coupled-nodes must be considered, so 6 shorts will be generated
        # DG - DS - DB - GS - GB - SB
        for t1, t2 in (("D", "G"), ("D", "S"), ("D", "B"), ("G", "S"), ("G", "B"), ("S", "B")):
            z_w_j = None
            if "B" in (t1, t2):
                # any-to-bulk short: uniform weight (IEEE 2427 Annex E example)
                short_weight = 1
            elif (t1, t2) == ("D", "S"):
                if length > 2e-6:
                    short_weight = 0
                    z_w_j = self.LONG_CHANNEL_JUSTIFICATION
                else:
                    # weight depends on the channel's aspect ratio (Annex E example)
                    short_weight = (width / length) * 0.35
            else:
                # drain-gate and gate-source shorts: gate width in um (Annex E example)
                short_weight = width * 1e6
            # Rule 3.1b needs two distinct nodes; Rule 3.1m: zero weight with justification
            same_node = lambda shared, n1, n2, t1=t1, t2=t2: (
                f"{t1}{t2} short has a weight of 0 because terminals {t1} and {t2} are nominally connected to the same node ({n1})"
                if n1 == n2 else
                f"{t1}{t2} short has a weight of 0 because terminals {t1} and {t2} are {self._port_tie(shared, n1, n2, el['cell'])}")
            records.append(self._short_record(el, t1, t2, short_weight, z_w_j, same_node))

        # Open
        # Inject an open on every terminal with uniform weight. Bulk needs a reduced weight of 0.2 because it is the least likely defect.
        # Gate open must be modeled as two separate defects (OpenModel and OpenGateModel), each with a weight of 0.5
        # With M >= 2 parallel devices, each of these opens exists in one device (weight x M) and in the whole instance
        # (the weight of one device), as in Table E.1
        gate_weights = {"open_model": 0.5, "open_gate_model": 0.5}
        records.extend(self._open_records(el, "D", {"open_model": 1.0}, {"open_model": 1.0}))
        records.extend(self._open_records(el, "G", gate_weights, gate_weights))
        records.extend(self._open_records(el, "S", {"open_model": 1.0}, {"open_model": 1.0}))
        # Bulk is a shared elements, so its weight has not to be multiplied by M
        if self._manifest_data["include_bulk_opens"]:
            records.append(self._shared_open_record(el, "B", 0.2))
        else:
            records.append(self._shared_open_record(el, "B", 0, self.SHARED_WELL_JUSTIFICATION.format(terminal="bulk")))

        # Parametric: the ratio W/L, through W
        records.extend(self._parametric_records(el, parameters))
        return records


    # JFETs and MESFETs: three terminals, a junction gate (one gate open, with open_model)
    def _fet_records(self, el: dict, component, master, parameters) -> list:
        exclusion = self._manifest_exclusion(component.name, master, by_master=True)
        if exclusion is not None:
            return [self._excluded_record(el, exclusion)]

        area_param = self._param(parameters, "area")
        w_param = self._param(parameters, "w")
        l_param = self._param(parameters, "l")
        records = []
        # Short
        # All combinations of coupled-nodes for a 3-terminal FET: DG - DS - GS
        for t1, t2 in (("D", "G"), ("D", "S"), ("G", "S")):
            z_w_j = None
            if w_param is not None and l_param is not None:
                if "G" in (t1, t2):
                    short_weight = float(w_param[1])
                elif float(l_param[1]) > 2e-6:
                    short_weight = 0
                    z_w_j = self.LONG_CHANNEL_JUSTIFICATION
                else:
                    short_weight = (float(w_param[1]) / float(l_param[1])) * 0.35
            elif area_param is not None:
                short_weight = math.sqrt(float(area_param[1]) / (1e-6 ** 2))
            else:
                # Default fallback value precised by the standard
                short_weight = 1.0
            records.append(self._short_record(el, t1, t2, short_weight, z_w_j))

        # Open
        # Inject an open on every terminal (Drain, Gate, Source) with uniform weight (the gate is a junction, not an insulated oxide gate)
        for terminal in ("D", "G", "S"):
            records.extend(self._open_records(el, terminal, {"open_model": 1.0}, {"open_model": 1.0}))

        # Parametric
        records.extend(self._parametric_records(el, parameters))
        return records


    def _bjt_records(self, el: dict, component, master, parameters) -> list:
        exclusion = self._manifest_exclusion(component.name, master, by_master=True)
        if exclusion is not None:
            return [self._excluded_record(el, exclusion)]

        # Without an area, weights 1
        area_short_weight, area_open_weight = self._area_weights(self._param(parameters, "area"), el["instance"])
        has_substrate = "S" in el["terminals"]
        records = []
        # Short
        # All combinations of coupled-nodes must be considered (3 shorts for 3-terminal BJT, 6 shorts if substrate is present)
        pairs = (("C", "B"), ("C", "E"), ("C", "S"), ("B", "E"), ("B", "S"), ("E", "S")) if has_substrate else (("C", "B"), ("C", "E"), ("B", "E"))
        for t1, t2 in pairs:
            # Substrate short has uniform weight; the others follow the area
            short_weight = 1.0 if "S" in (t1, t2) else area_short_weight
            records.append(self._short_record(el, t1, t2, short_weight, None))

        # Open
        # Inject an open on every terminal. If area parameter is present, weight scales inversely with area, otherwise uniform weight (1.0)
        for terminal in ("C", "B", "E"):
            records.extend(self._open_records(el, terminal, {"open_model": area_open_weight}, {"open_model": 1.0}))
        # Substrate (if present in the 4-terminal BJT signature)
        if has_substrate:
            # Substrate is a shared element, so its weight has not to be multiplied by M
            if self._manifest_data["include_bulk_opens"]:
                records.append(self._shared_open_record(el, "S", 0.2))
            else:
                records.append(self._shared_open_record(el, "S", 0, self.SHARED_WELL_JUSTIFICATION.format(terminal="substrate")))

        # Parametric: the multiplier M and the area set the weights, they are not principal parameters
        records.extend(self._parametric_records(el, parameters))
        return records


    # Analyses circuit and extract defects metadata
    def process_defects(self):
        print("[DefectEngine::process_defects] Analysing circuit to extract defect details...")
        # Get circuit structure
        structure = self._optimizer.get_structure()

        defect_universe_raw = {} # Contains raw metadata about all the injectable defects, categorized by content

        # Metadata : retrieve possible defects only for the elements precised in the manifest
        for content, components, signatures in structure:
            # Check if analysis must be performed
            if content.name not in self._dut:
                continue
            defect_metadata = []
            for component, signature in zip(components, signatures):
                defect_metadata.extend(self._element_records(content.name, component, signature))

            # Hierarchical DUT: instance path of every record (e.g. xi83.xi7.M1) besides the copy name
            if content.name in self._instance_paths:
                for record in defect_metadata:
                    element = record["defect_instance"].split(".", 1)[1]
                    record["instance_path"] = f"{self._instance_paths[content.name]}.{element}"
            defect_universe_raw[content.name] = defect_metadata

        self._check_zero_weights(defect_universe_raw)
        print("[DefectEngine::process_defect] Analysis completed")
        return defect_universe_raw


    # Rule 3.1m: a weight of 0 says that a defect is excluded on purpose and needs a justification. A defect without a
    # positive weight and without a justification stops the generation: it would silently leave the coverage figure.
    # (The checks in DefectModel and DefectRecord cannot do this: only defects with a positive weight become models,
    # and DefectModel prints the errors of its constructor instead of raising them.)
    @staticmethod
    def _check_zero_weights(universe_details: dict):
        wrong = [r for records in universe_details.values() for r in records
                 if "defect_type" in r and not r.get("No_2427_defect") and not (r["weight"] > 0) and not r.get("z_w_j")]
        if wrong:
            examples = ", ".join(f"{r['defect_id']} ({r['defect_instance']}, {r['defect_type']} {r['name']}, weight {r['weight']})" for r in wrong[:5])
            raise ValueError(f"{len(wrong)} defects have no positive weight and no justification for a weight of 0 (Rule 3.1m): {examples}")


    # Defect builder: generates a defect object from the defect metadata
    @classmethod
    def defect_builder(cls, defect_data : dict):
        if not defect_data["No_2427_defect"] and defect_data["weight"] > 0:
            # What the defect is applied to and what it stands for, besides the fields of the defect record
            details = {key: defect_data.get(key) for key in DefectModel.detail_keys}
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
                    **details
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
                        **details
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
                        **details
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
                    defect_data["pdk_corner_value"],
                    parameters=defect_data.get("parameters"),
                    df_pdk=defect_data.get("df_pdk"),
                    corner_source=defect_data.get("corner_source"),
                    principal_quantity=defect_data.get("principal_quantity"),
                    deviation_corner=defect_data.get("deviation_corner"),
                    **details
                )


    # Generate defects object
    def generate_defect_universe(self):
        print("[DefectEngine::generate_defect_universe] Generating defect universe ...")

        defect_universe = []

        # Node of the design behind a local node of a cell, as in the same-node check of the shorts (_shared_node)
        node_of = lambda cell, node: self._dut_nodes.get(cell, {}).get(node, node)
        self._universe_details = self._optimizer.optimize_collapse(self._universe_details, node_of)
        self._check_zero_weights(self._universe_details)

        # When the tool merged parallel elements, the universe describes the merged circuit: every defect repeats the
        # merges on the netlist before its injection. In the netlist as it is, a merged element is still several
        # instances (and has no multiplier to take one device from).
        merge_plan = self._manifest_data.get("merge_plan")

        for data in self._universe_details:
            for def_data in self._universe_details[data]:
                defect_obj = self.defect_builder(def_data)
                if defect_obj is not None:
                    defect_obj.set_merge_plan(merge_plan)
                    defect_universe.append(defect_obj)

        print("[DefectEngine::generate_defect_universe] Universe generated")
        return defect_universe


    # Get universe details
    def get_universe_details(self):
        return self._universe_details


    # Instances ("<subcircuit>.<element>") whose multiplier M is not a whole number of parallel devices: their opens
    # are not split into the open of one device and the open of the instance, and their records carry a note
    def get_unresolved_multipliers(self) -> list:
        return list(self._unresolved_multipliers)


    # Parametric defect models for the Defect Coverage Summary (Rules 3.2c and 3.2k): DF_PDK and, for each principal
    # quantity that has defects, the relative deviations of its process corners and whether they come from the
    # manifest or are assumed
    def get_parametric_setup(self) -> dict:
        return {"df_pdk": self._df_pdk, "corners": dict(sorted(self._corners_used.items()))}


    # Element list of the Defect Universe Details (Rule 3.1f): for every circuit element of the DUT subcircuits, with
    # or without defects, {subcircuit: [{"instance_name", "instance_path" (hierarchical DUT), "element_type", "model",
    # "terminals": {terminal name: node}, "multiplier", "merged", "No_2427_defect", "exclusion_reason", "supported",
    # "defects"}]}. Subcircuit instances are listed too: with "expanded_in" when their elements are listed under a
    # DUT subcircuit, as not supported otherwise.
    def get_element_details(self) -> dict:
        return self._elements


    # Elements that the tool cannot handle (instance names): they have no defects in the universe, which the Defect
    # Coverage Summary must declare
    def get_unsupported_elements(self) -> list:
        return [row["instance_name"] for rows in self._elements.values() for row in rows if not row["supported"]]

