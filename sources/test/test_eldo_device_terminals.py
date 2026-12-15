#!/usr/bin/env python3
"""Regression test for issue #12 of https://github.com/esd-univr/EDACurry: nodes in BJT
components are parsed as parameters.

The Eldo grammar reads two nodes for a diode and three for a bipolar transistor. The
names written after them (substrate node, thermal node, model) used to end up among the
parameters, without a value, and the master stayed empty: `Q1 c b e s LATPNP` gave the
nodes c b e and the parameters `s` and `LATPNP`. The frontend now reads the leading names
without a value as the optional nodes followed by the model.

Like test_eldo_units.py, this script generates each netlist it parses and exits non-zero
when a case fails.

Usage:
    PYTHONPATH=../build python3 test_eldo_device_terminals.py
"""

import os
import sys
import tempfile

import edacurry

# (element line, expected nodes, expected master, expected parameters, what it pins down).
# A parameter reads name=value; a value without a name reads =value; a name without a value reads name.
CASES = [
    ("Q1 c b e QN", ["c", "b", "e"], "QN", [], "three-terminal BJT: the model is the master"),
    ("Q2 c b e s QP", ["c", "b", "e", "s"], "QP", [], "four-terminal BJT: the substrate is a node (issue #12)"),
    ("Q3 c b e s QP M=8", ["c", "b", "e", "s"], "QP", ["M=8"], "substrate node and multiplier"),
    ("Q4 c b e s QP 8", ["c", "b", "e", "s"], "QP", ["=8"], "a positional area stays a parameter"),
    ("Q5 c b e QN area=2 m=4", ["c", "b", "e"], "QN", ["area=2", "m=4"], "named parameters stay"),
    ("Q6 c b e s th QP", ["c", "b", "e", "s", "th"], "QP", [], "substrate and thermal node (Eldo syntax)"),
    ("Q7 c b e QN OFF", ["c", "b", "e"], "QN", ["OFF"], "OFF is a keyword, not the model"),
    ("D1 a k DM", ["a", "k"], "DM", [], "diode: the model is the master"),
    ("D2 a k DM 2e-12", ["a", "k"], "DM", ["=2e-12"], "diode with a positional area"),
    ("D3 a k DM area=2e-12 M=3", ["a", "k"], "DM", ["area=2e-12", "M=3"], "diode with named parameters"),
    ("M1 d g s b NM W=1u L=1u", ["d", "g", "s", "b"], "NM", ["W=1e-06", "L=1e-06"], "MOSFET unchanged"),
]


def text_of(value):
    if value is None:
        return None
    name = getattr(value, "name", None)
    if name is not None:
        return name
    return "%g" % value.value


def parameters_of(component):
    result = []
    for parameter in component.parameters:
        left, right = text_of(parameter.left), text_of(parameter.right)
        result.append(("=" + right) if left is None else (left if right is None else left + "=" + right))
    return result


def parse(line):
    handle, path = tempfile.mkstemp(suffix=".cir")
    with os.fdopen(handle, "w") as stream:
        stream.write("* issue 12\n%s\n.end\n" % line)
    try:
        circuit = edacurry.parse_eldo(path)
    finally:
        os.remove(path)
    name = line.split()[0]
    for component in circuit.content:
        if getattr(component, "name", None) == name:
            return circuit, component
    return circuit, None


def check(line, nodes, master, parameters):
    """Returns a list of problems, empty when the case passes."""
    circuit, component = parse(line)
    if component is None:
        return ["element not found"]
    problems = []
    got_nodes = [node.name for node in component.nodes]
    if got_nodes != nodes:
        problems.append("nodes %s, expected %s" % (got_nodes, nodes))
    if component.master != master:
        problems.append("master %r, expected %r" % (component.master, master))
    got_parameters = parameters_of(component)
    if got_parameters != parameters:
        problems.append("parameters %s, expected %s" % (got_parameters, parameters))
    # The backends write the nodes, then the model: the element line keeps its order.
    name = line.split()[0]
    for dialect in ("eldo", "ngspice"):
        text = edacurry.write_report(circuit, dialect)[0]
        written = [l.split() for l in text.splitlines() if l.split() and l.split()[0] == name]
        if not written or [t.lower() for t in written[0][1:len(nodes) + 2]] != [t.lower() for t in nodes + [master]]:
            problems.append("%s line %s, expected the nodes and then the model" % (dialect, written[0] if written else None))
    # Spectre: `Q2 (c b e s) QP`, or the SPICE line in a `simulator lang=spice` block when an
    # element carries a keyword that Spectre lacks, such as OFF.
    text = edacurry.write_report(circuit, "spectre")[0]
    lines = [l for l in text.splitlines() if l.split() and l.split()[0] == name]
    native = any("(%s) %s" % (" ".join(nodes), master) in l for l in lines)
    spice = any([t.lower() for t in l.split()[1:len(nodes) + 2]] == [t.lower() for t in nodes + [master]] for l in lines)
    if not (native or spice):
        problems.append("spectre lines %s, expected the nodes and then the model" % lines)
    return problems


def main():
    failures = []
    for line, nodes, master, parameters, description in CASES:
        problems = check(line, nodes, master, parameters)
        print("%s  %-28s %s" % ("ok  " if not problems else "FAIL", line, description), flush=True)
        if problems:
            failures.append((line, problems))
    print("\n%d/%d cases passed." % (len(CASES) - len(failures), len(CASES)))
    for line, problems in failures:
        print("\n  input : %s" % line)
        for problem in problems:
            print("  - %s" % problem)
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
