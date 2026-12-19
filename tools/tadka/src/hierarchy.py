# Hierarchical DUT support: per-instance subcircuit copies ("uniquification")
#
# TADKA enumerates defects on the elements of the subcircuits listed in the manifest and injects each defect by
# editing the definition of the subcircuit that contains the element. When a cell is instantiated more than once below
# the DUT (e.g. an inverter used 27 times), a defect injected in its definition would appear in every instance at
# once: a multiple defect, not the single defect per simulation that IEEE Std 2427-2025 assumes. This module gives
# every subcircuit instance below the DUT instance its own copy of the subcircuit definition, named
# <cell>__<instance path>, so that defect enumeration and injection are per instance, as in the flattened netlist
# of the design.
#
# The netlist text is otherwise unchanged: continuation lines ('+') are joined and comments are dropped. Subcircuits
# used outside the DUT (stimuli, checkers, supplies) keep their original definition.

import json
import re
from pathlib import Path


class HierarchyUniquifier:

    def __init__(self, netlist_path: Path | str, dut_instance: str):
        if not netlist_path:
            raise ValueError("[HierarchyUniquifier] No netlist file has been provided")
        if not dut_instance:
            raise ValueError("[HierarchyUniquifier] No DUT instance has been provided")
        self._netlist_path = Path(netlist_path)
        self._dut_instance = dut_instance
        self._items = []            # top-level lines and subcircuit placeholders, in file order
        self._subckts = {}          # lowercase name -> {"name", "header" (tokens), "body" (lines)}
        self._globals = {"0", "gnd", "gnd!"}
        self._copies = []           # (copy name, header tokens, body lines)
        self._mapping = {}          # copy name -> {"path", "master", "portmap"}
        self._used_names = set()
        self._parse()

    # ------------------------------------------------------------------------------------------------------------
    @staticmethod
    def _logical_lines(path: Path):
        lines = []
        for raw in path.read_text(encoding="latin-1").replace("\r", "").split("\n"):
            s = raw.strip()
            if not s or s.startswith("*") or s.startswith("$"):
                continue
            s = re.sub(r"\s\$.*$", "", s).rstrip()      # HSPICE inline comment
            if s.startswith("+"):
                if lines:
                    lines[-1] += " " + s[1:].strip()
                continue
            lines.append(s)
        return lines

    @staticmethod
    def _master_index(tokens):
        """Index of the subcircuit name in an instance line: the last token before the parameters (a=b)."""
        pstart = len(tokens)
        for i in range(1, len(tokens)):
            t = tokens[i]
            if t == "=" or t.startswith("="):
                pstart = i - 1
                break
            if "=" in t:
                pstart = i
                break
        return pstart - 1

    def _parse(self):
        current = None
        for line in self._logical_lines(self._netlist_path):
            low, tokens = line.lower(), line.split()
            if low.startswith(".global"):
                self._globals.update(t.lower() for t in tokens[1:])
            if low.startswith(".subckt"):
                current = {"name": tokens[1], "header": tokens, "body": []}
                self._subckts[tokens[1].lower()] = current
                self._items.append(("subckt", tokens[1].lower()))
                continue
            if low.startswith(".ends"):
                current = None
                continue
            if current is not None:
                current["body"].append(line)
            else:
                self._items.append(("line", line))
        self._used_names = {s["name"].lower() for s in self._subckts.values()}

    def _ports(self, name):
        return [p for p in self._subckts[name]["header"][2:] if "=" not in p]

    def _is_global(self, node):
        node = node.lower()
        return node in self._globals or node.endswith("!")

    def _unique_name(self, master, path):
        base = re.sub(r"[^A-Za-z0-9_]", "_", f"{self._subckts[master]['name']}__{path.replace('.', '_')}")
        name, k = base, 1
        while name.lower() in self._used_names:
            k += 1
            name = f"{base}_{k}"
        self._used_names.add(name.lower())
        return name

    def _reach(self, name, acc):
        if name in acc or name not in self._subckts:
            return
        acc.add(name)
        for line in self._subckts[name]["body"]:
            if line[0].lower() == "x":
                t = line.split()
                self._reach(t[self._master_index(t)].lower(), acc)

    def _visit(self, master, path, copy_name, portmap):
        body = []
        for line in self._subckts[master]["body"]:
            if line[0].lower() == "x":
                tokens = line.split()
                mi = self._master_index(tokens)
                child = tokens[mi].lower()
                if child in self._subckts:
                    child_path = f"{path}.{tokens[0]}"
                    child_ports = self._ports(child)
                    nets = tokens[1:mi]
                    if len(nets) != len(child_ports):
                        print(f"[HierarchyUniquifier] WARNING: {child_path} connects {len(nets)} nodes to {len(child_ports)} ports")
                    canon = lambda n: n if self._is_global(n) else portmap.get(n, f"{path}.{n}")
                    child_map = {p: canon(n) for p, n in zip(child_ports, nets)}
                    child_copy = self._unique_name(child, child_path)
                    self._visit(child, child_path, child_copy, child_map)
                    tokens[mi] = child_copy
                    line = " ".join(tokens)
            body.append(line)
        header = list(self._subckts[master]["header"])
        header[1] = copy_name
        self._copies.append((copy_name, header, body))
        self._mapping[copy_name] = {"path": path, "master": self._subckts[master]["name"], "portmap": portmap}

    # ------------------------------------------------------------------------------------------------------------
    def uniquify(self, output_path: Path | str):
        """Writes the uniquified netlist. Returns (list of DUT subcircuit copies, {copy name: instance path})."""
        top = [l for k, l in self._items if k == "line" and l.split()[0].lower() == self._dut_instance.lower()]
        if not top:
            raise ValueError(f"[HierarchyUniquifier] DUT instance {self._dut_instance} not found at the top level of {self._netlist_path}")
        tokens = top[0].split()
        mi = self._master_index(tokens)
        root = tokens[mi].lower()
        if root not in self._subckts:
            raise ValueError(f"[HierarchyUniquifier] Subcircuit {tokens[mi]} of the DUT instance is not defined in {self._netlist_path}")
        ports, nets = self._ports(root), tokens[1:mi]
        if len(ports) != len(nets):
            raise ValueError(f"[HierarchyUniquifier] DUT instance {self._dut_instance}: {len(nets)} nodes for {len(ports)} ports")

        outside = set()
        for k, line in self._items:
            if k == "line" and line[0].lower() == "x" and line.split()[0].lower() != self._dut_instance.lower():
                t = line.split()
                self._reach(t[self._master_index(t)].lower(), outside)

        root_name = self._subckts[root]["name"]
        self._visit(root, self._dut_instance, root_name, dict(zip(ports, nets)))
        copied_masters = {v["master"].lower() for v in self._mapping.values()}

        with open(output_path, "w") as f:
            # This line keeps the name the tool had before it was called TADKA: it is the first line of the uniquified netlist,
            # which is one of the files of the campaign signature (src/campaign_store.py). With another text here the tool would
            # not recognise the campaigns that were simulated before the rename.
            f.write(f"* Generated by edacurry2427 from {self._netlist_path.name}: one subcircuit copy per instance below {self._dut_instance}\n")
            for k, v in self._items:
                if k == "line":
                    f.write(v + "\n")
                elif v == root:
                    for name, header, body in self._copies:
                        f.write(" ".join(header) + "\n")
                        for line in body:
                            f.write(line + "\n")
                        f.write(".ends\n")
                elif v in outside or v not in copied_masters:
                    s = self._subckts[v]
                    f.write(" ".join(s["header"]) + "\n")
                    for line in s["body"]:
                        f.write(line + "\n")
                    f.write(".ends\n")
        print(f"[HierarchyUniquifier] {len(self._copies)} subcircuit copies below {self._dut_instance} (root cell {root_name})")
        return [name for name, _, _ in self._copies], {name: m["path"] for name, m in self._mapping.items()}

    def write_map(self, map_path: Path | str):
        """Writes, for every copy, the instance path, the original cell and the map from its ports to flattened nets."""
        with open(map_path, "w") as f:
            json.dump({"dut_instance": self._dut_instance, "globals": sorted(self._globals), "copies": self._mapping}, f, indent=1)


def dut_node_map(netlist_path: Path | str, instance_paths: dict) -> dict:
    """Ports of every subcircuit copy of a uniquified netlist (see HierarchyUniquifier.uniquify), resolved to nodes of the DUT.

    Returns {copy name: {port: DUT node}}. A DUT node is named after the instance path of the cell that owns it, e.g.
    'XI83.inh_lSup' for the port inh_lSup of the DUT root cell instantiated as XI83, or 'XI83.XI7.net014' for an internal
    node of the copy XI83.XI7; global nodes keep their name. The resolution stops at the ports of the DUT root cell, so
    two DUT ports that only the testbench connects stay distinct nodes. Two ports of a copy that resolve to the same DUT
    node are one node of the flattened design: a short between element terminals on them is not a short site (Rule
    3.1b), even though their local names differ.
    instance_paths: {copy name: instance path}, as returned by HierarchyUniquifier.uniquify."""
    lines = HierarchyUniquifier._logical_lines(Path(netlist_path))
    globals_ = {"0", "gnd", "gnd!"}
    ports, body, current = {}, {}, None
    for line in lines:
        low, tokens = line.lower(), line.split()
        if low.startswith(".global"):
            globals_.update(t.lower() for t in tokens[1:])
        if low.startswith(".subckt"):
            current = tokens[1]
            ports[current] = [p for p in tokens[2:] if "=" not in p]
            body[current] = []
            continue
        if low.startswith(".ends"):
            current = None
            continue
        if current is not None:
            body[current].append(line)
    is_global = lambda n: n.lower() in globals_ or n.endswith("!")
    copies = set(instance_paths)
    parent_of = {}              # copy -> (parent subcircuit, nodes connected to the ports of the copy)
    for parent, parent_body in body.items():
        for line in parent_body:
            if line[0] in "Xx":
                tokens = line.split()
                mi = HierarchyUniquifier._master_index(tokens)
                if tokens[mi] in copies:
                    parent_of[tokens[mi]] = (parent, tokens[1:mi])
    resolved = {}
    for copy in sorted(copies, key=lambda c: instance_paths[c].count(".")):     # parents before their children
        path = instance_paths[copy]
        if copy not in parent_of:                                                # DUT root cell
            resolved[copy] = {p: f"{path}.{p}" for p in ports.get(copy, [])}
            continue
        parent, nets = parent_of[copy]
        parent_ports = resolved.get(parent, {})
        parent_path = instance_paths.get(parent, parent)
        resolved[copy] = {p: n if is_global(n) else parent_ports.get(n, f"{parent_path}.{n}")
                          for p, n in zip(ports.get(copy, []), nets)}
    return resolved
