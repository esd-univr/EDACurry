"""Cross-dialect tests for EDACurry.

EDACurry is meant as a universal tool for transistor-level netlists: any frontend
(Eldo, Spectre, JSON, XML) followed by any backend (Eldo, Spectre, ngspice, JSON,
XML) must give an equivalent netlist. These tests check it on small netlists that
exercise each construct, on the circuits shipped with the repository and, when they
are available, on the adsbenchmark BANDGAP and LDO netlists; netlists are compared
both structurally and by simulating them with ngspice.

Run with pytest, or directly with Python:
    EDACURRY_BUILD=<build dir> python -m pytest test_dialects.py
    EDACURRY_BUILD=<build dir> python test_dialects.py

Optional environment variables; the tests that need them are skipped without them:
    ADSBENCHMARK=<clone of https://github.com/Infineon/adsbenchmark> adds its BANDGAP and LDO netlists;
    EDACURRY_REFERENCE_BUILD=<build of main> checks that the ngspice output of the 2427 tool inputs is unchanged;
    NGSPICE_LIBRARY=<path of libngspice> selects the ngspice library (default: the one ctypes finds).
"""

import ctypes
import ctypes.util
import os
import re
import subprocess
import sys
import textwrap
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BUILD = Path(os.environ.get("EDACURRY_BUILD", str(ROOT / "build")))
sys.path.insert(0, str(BUILD))
import edacurry  # noqa: E402

TEST_DIR = Path(__file__).resolve().parent
ADSBENCHMARK = Path(os.environ["ADSBENCHMARK"]) if os.environ.get("ADSBENCHMARK") else None
REFERENCE_BUILD = Path(os.environ["EDACURRY_REFERENCE_BUILD"]) if os.environ.get("EDACURRY_REFERENCE_BUILD") else None


class Skip(Exception):
    """Raised when a test cannot run here (e.g. no ngspice library)."""


def skip(reason):
    try:
        import pytest  # noqa: F401
    except ImportError:
        raise Skip(reason)
    import pytest
    pytest.skip(reason)


# ----------------------------------------------------------------------------
# Helpers
# ----------------------------------------------------------------------------
def spectre(text):
    return edacurry.parse_spectre_string(textwrap.dedent(text))


def eldo(text):
    # The first line of a SPICE netlist is its title.
    return edacurry.parse_eldo_string("* test\n" + textwrap.dedent(text))


def walk(obj, path=""):
    """Yields (path, object) for every object of the tree."""
    yield path, obj
    for child in getattr(obj, "content", []) or []:
        name = getattr(obj, "name", "") if isinstance(obj, edacurry.Subckt) else ""
        yield from walk(child, f"{path}{name}/" if name else path)


def components(root):
    return {(path + c.name).lower(): c for path, c in walk(root) if isinstance(c, edacurry.Component)}


def subckts(root):
    return {s.name.lower(): s for _, s in walk(root) if isinstance(s, edacurry.Subckt)}


def name_of(value):
    """The name of an identifier, None for any other value."""
    return value.name if isinstance(value, edacurry.Identifier) else None


def params(component):
    return {(name_of(p.left) or "").lower() or None: p for p in component.parameters}


def spice_number(text):
    """The value of a SPICE number written as text (`400n`, `1meg`), None if it is not one."""
    m = re.match(r"^([+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)([A-Za-z]*)$", text)
    if not m:
        return None
    value, suffix = float(m.group(1)), m.group(2).lower()
    if suffix.startswith("meg"):
        return value * 1e6
    scale = {"t": 1e12, "g": 1e9, "k": 1e3, "m": 1e-3, "u": 1e-6, "n": 1e-9, "p": 1e-12, "f": 1e-15}
    return value * scale.get(suffix[:1], 1.0)


def number(value):
    """The numeric value of a Number, of a quoted single number, of -Number; None otherwise."""
    if isinstance(value, edacurry.Double):
        return value.value
    if isinstance(value, edacurry.ValueList) and len(value.values) == 1:
        return number(value.values[0])
    if isinstance(value, edacurry.Identifier):
        # `W='400n'` is kept as the name `400n` by the Eldo frontend.
        return spice_number(value.name)
    return None


# Spectre names of the arguments of the SPICE source functions, as the Spectre backend writes them.
SOURCE_FUNCTIONS = {
    "pulse": ["val0", "val1", "delay", "rise", "fall", "width", "period"],
    "sin": ["sinedc", "ampl", "freq", "delay", "damp", "sinephase"],
    "exp": ["val0", "val1", "td1", "tau1", "td2", "tau2"],
}


def source_values(component):
    """DC, AC and waveform of a source written in SPICE (DC 1.8, DC=1.8, AC 1 90, PULSE(...))
    or in Spectre (dc= mag= phase= type= val0= ... wave=[...]), under the Spectre names."""
    values, expected = {}, "dc"
    for p in component.parameters:
        name = (name_of(p.left) or "").lower() if (p.left is not None and not p.hide_name) else ""
        if p.type == edacurry.ParameterType.param_list:
            items = list(p.right.values) if isinstance(p.right, edacurry.ValueList) else []
            if name == "pwl":
                values["wave"] = [number(v) for v in items]
            else:
                for key, item in zip(SOURCE_FUNCTIONS.get(name, []), items):
                    values[key] = number(item)
            continue
        if not name:
            if expected == "dc" and "dc" not in values:
                values["dc"], expected = number(p.right), None
            elif expected == "mag":
                values["mag"], expected = number(p.right), "phase"
            elif expected == "phase":
                values["phase"], expected = number(p.right), None
            continue
        if name == "dc":
            if p.right is not None:
                values["dc"], expected = number(p.right), None
            else:
                expected = "dc"
        elif name in ("ac", "mag"):
            if p.right is not None:
                values["mag"], expected = number(p.right), "phase"
            else:
                expected = "mag"
        elif name == "wave":
            values["wave"] = [number(v) for v in p.right.values] if isinstance(p.right, edacurry.ValueList) else None
        elif name != "type":
            values[name] = number(p.right)
    return values


def canonical(component):
    """Device type, nodes, master and numeric parameters, independent of the dialect."""
    D = edacurry.DeviceType
    nodes = [n.name.lower() for n in component.nodes]
    master = component.master.lower()
    parameters = list(component.parameters)
    if component.device_type == D.dev_bjt and not master:
        # The Eldo frontend reads the substrate node and the model of `Q1 c b e s mod`
        # as parameters without value; the Spectre backend writes them as node and master.
        flags = [p for p in parameters if p.type == edacurry.ParameterType.param_assign and name_of(p.left)
                 and p.right is None and not p.hide_name and name_of(p.left).lower() != "off"]
        if len(flags) == 2 and len(nodes) == 3:
            nodes.append(name_of(flags[0].left).lower())
            parameters.remove(flags[0])
            flags = flags[1:]
        if len(flags) == 1:
            master = name_of(flags[0].left).lower()
            parameters.remove(flags[0])
    if component.device_type in (D.dev_vsource, D.dev_isource):
        return (component.device_type, nodes, master, source_values(component))
    if component.device_type == D.dev_mutual_inductor:
        # Eldo: the two inductors as hidden-name parameters, then the coupling;
        # Spectre: ind1= ind2= coupling=.
        def text(v):
            return (getattr(v, "string", None) or name_of(v) or "").lower()
        hidden = [text(p.right) for p in parameters if p.left is not None and p.hide_name]
        named = {(name_of(p.left) or "").lower(): p.right for p in parameters if p.left is not None and not p.hide_name}
        positional = [p.right for p in parameters if p.left is None]
        if hidden:
            values = {"ind1": hidden[0], "ind2": hidden[1] if len(hidden) > 1 else "",
                      "coupling": number(positional[0]) if positional else None}
        else:
            values = {"ind1": text(named.get("ind1")), "ind2": text(named.get("ind2")),
                      "coupling": number(named.get("coupling"))}
        return (component.device_type, nodes, master, values)
    values = {}
    positional = []
    for p in parameters:
        if p.type == edacurry.ParameterType.param_list or p.type == edacurry.ParameterType.param_no_equal:
            continue
        if p.left is None or p.hide_name:
            if p.left is None:
                positional.append(p.right)
            continue
        if name_of(p.left):
            values[name_of(p.left).lower()] = number(p.right)
    key = {D.dev_resistor: "r", D.dev_capacitor: "c", D.dev_inductor: "l",
           D.dev_diode: "area", D.dev_bjt: "area", D.dev_jfet: "area"}.get(component.device_type)
    if key and positional:
        values[key] = number(positional[0])
    return (component.device_type, nodes, master, values)


def same_number(x, y):
    if (x is None) != (y is None):
        return False
    return x is None or abs(x - y) <= 1e-12 * max(abs(x), abs(y), 1e-30)


def same_values(a, b):
    if a.keys() != b.keys():
        return False
    for k in a:
        x, y = a[k], b[k]
        if isinstance(x, list) or isinstance(y, list):
            if not (isinstance(x, list) and isinstance(y, list) and len(x) == len(y)
                    and all(same_number(u, v) for u, v in zip(x, y))):
                return False
        elif isinstance(x, str) or isinstance(y, str):
            if x != y:
                return False
        elif not same_number(x, y):
            return False
    return True


# ----------------------------------------------------------------------------
# ngspice through its shared library, as the 2427 tool runs it
# ----------------------------------------------------------------------------
_NGSPICE = None
_OUTPUT = []


def ngspice():
    global _NGSPICE
    if _NGSPICE is None:
        path = os.environ.get("NGSPICE_LIBRARY") or ctypes.util.find_library("ngspice")
        if not path:
            skip("libngspice not found")
        lib = ctypes.CDLL(path)
        send_char = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_char_p, ctypes.c_int, ctypes.c_void_p)
        controlled_exit = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_int, ctypes.c_bool, ctypes.c_bool, ctypes.c_int, ctypes.c_void_p)

        def on_char(text, _id, _user):
            _OUTPUT.append(text.decode(errors="replace"))
            return 0

        def on_exit(_status, _immediate, _quit, _id, _user):
            return 0

        lib._callbacks = (send_char(on_char), controlled_exit(on_exit))
        lib.ngSpice_Init.argtypes = [send_char, ctypes.c_void_p, controlled_exit, ctypes.c_void_p,
                                     ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p]
        lib.ngSpice_Command.argtypes = [ctypes.c_char_p]
        lib.ngSpice_Circ.argtypes = [ctypes.POINTER(ctypes.c_char_p)]
        lib.ngSpice_Init(lib._callbacks[0], None, lib._callbacks[1], None, None, None, None)
        _NGSPICE = lib
    return _NGSPICE


def operating_point(netlist):
    """Runs `.op` on the netlist text and returns {vector: value}."""
    lib = ngspice()
    lines = [line.encode() for line in netlist.splitlines() if line.strip()]
    if not lines[-1].lower().startswith(b".end"):
        lines.append(b".end")
    array = (ctypes.c_char_p * (len(lines) + 1))(*lines, None)
    del _OUTPUT[:]
    lib.ngSpice_Circ(array)
    lib.ngSpice_Command(b"op")
    lib.ngSpice_Command(b"print all")
    result = {}
    for text in _OUTPUT:
        m = re.match(r"stdout\s+(\S+)\s*=\s*([-+0-9.eE]+)", text)
        if m:
            result[m.group(1).lower()] = float(m.group(2))
    lib.ngSpice_Command(b"destroy all")
    lib.ngSpice_Command(b"remcirc")
    if not result:
        raise AssertionError("ngspice gave no operating point:\n" + "".join(_OUTPUT[-40:]))
    return result


# ----------------------------------------------------------------------------
# Spectre frontend
# ----------------------------------------------------------------------------
def test_spectre_expressions_keep_every_parameter():
    root = spectre("""
        subckt cases a b c d
            M1 (a b c d) pmos1 w=2*wn l=ln m=1
            M2 (a b c d) pmos1 w=(2*wn) l=ln m=1
            M3 (a b c d) pmos1 l=ln m=1 w=wn*2
            M4 (a b c d) pmos1 w=wn+1u l=ln m=1
            M5 (a b c d) pmos1 w=wn/2 l=ln-10n m=1
        ends cases
        """)
    sub = subckts(root)["cases"]
    assert [c.name for c in sub.content] == ["M1", "M2", "M3", "M4", "M5"]
    for c in sub.content:
        assert sorted(params(c)) == ["l", "m", "w"], c
        assert len(c.nodes) == 4 and c.master == "pmos1"


def test_spectre_star_is_a_comment_only_at_line_start():
    root = spectre("""
        * a comment line
           * an indented comment line
        R1 (a b) resistor r=2*rr
        """)
    r1 = components(root)["r1"]
    assert isinstance(params(r1)["r"].right, edacurry.Expression)


def test_spectre_syntax_errors_raise():
    for text in ("R1 (a b resistor r=1k\n", "M1 (a b c d) nch w=\n"):
        try:
            spectre(text)
        except RuntimeError as error:
            assert "line" in str(error)
        else:
            raise AssertionError(f"no error for {text!r}")


def test_spectre_numbers_and_scale_factors():
    root = spectre("""
        R1 (a b) resistor r=1M
        R2 (a b) resistor r=1m
        R3 (a b) resistor r=1.23456789k
        C1 (a b) capacitor c=.5p
        R4 (a b) resistor r=10%
        """)
    c = components(root)
    assert number(params(c["r1"])["r"].right) == 1e6
    assert number(params(c["r2"])["r"].right) == 1e-3
    assert number(params(c["r3"])["r"].right) == 1234.56789
    assert abs(number(params(c["c1"])["c"].right) - 0.5e-12) < 1e-24
    assert abs(number(params(c["r4"])["r"].right) - 0.1) < 1e-15


def test_spectre_arrays_split_on_blanks():
    root = spectre("V1 (a 0) vsource type=pwl wave=[0 0 1n -1 2n (1+1)]\n")
    wave = params(components(root)["v1"])["wave"].right
    assert isinstance(wave, edacurry.ValueList)
    assert len(wave.values) == 6
    assert number(wave.values[3]) == -1


BUFFER = """
    simulator lang=spectre
    global 0
    parameters wn=2u
    subckt inv in out vdd vss
        M0 (out in vss vss) nmos1 w=wn l=180n
        M1 (out in vdd vdd) pmos1 w=2*wn l=180n
    ends inv
    subckt buf in out vdd vss
        I0 (in mid vdd vss) inv
        I1 (mid out vdd vss) inv
        load (out vss) resistor r=1M
        C0 (out vss) capacitor c=10f
    ends buf
    I2 (a y vdd 0) buf
    V0 (vdd 0) vsource dc=1.8 type=dc
    """


def test_spectre_subcircuits_and_device_types():
    root = spectre(BUFFER)
    assert root.netlist_type == edacurry.NetlistType.net_spectre
    assert sorted(subckts(root)) == ["buf", "inv"]
    c = components(root)
    D = edacurry.DeviceType
    assert c["buf/i0"].device_type == D.dev_subckt_instance
    assert c["buf/load"].device_type == D.dev_resistor and c["buf/load"].master == ""
    assert c["buf/c0"].device_type == D.dev_capacitor
    assert c["inv/m0"].device_type == D.dev_mosfet  # master not defined: guessed, with a warning
    assert c["v0"].device_type == D.dev_vsource
    assert number(params(c["buf/load"])["r"].right) == 1e6


# ----------------------------------------------------------------------------
# Spectre -> SPICE dialects
# ----------------------------------------------------------------------------
def test_spectre_to_eldo():
    root = spectre(BUFFER)
    text, warnings, renames = edacurry.write_report(root, "eldo")
    lines = [line.strip() for line in text.splitlines()]
    assert ".subckt inv in out vdd vss" in lines and ".ends inv" in lines
    assert "XI0 in mid vdd vss inv" in lines
    assert "Rload out vss r=1e+06" in lines
    assert "M1 out in vdd vdd pmos1 w='2 * wn' l=1.8e-07" in lines
    assert "V0 vdd 0 DC 1.8" in lines
    assert "subckt" not in lines
    assert ("I0", "XI0") in renames and ("load", "Rload") in renames
    # Eldo reads it back with the same structure.
    back = edacurry.parse_eldo_string(text)
    assert sorted(components(back)) == sorted(k[:k.rfind("/") + 1] + dict(renames).get(v.name, v.name).lower()
                                              for k, v in components(root).items())


def test_spectre_to_ngspice_braces_and_renames():
    root = spectre(BUFFER)
    text, warnings, renames = edacurry.write_report(root, "ngspice")
    lines = [line.strip() for line in text.splitlines()]
    assert "M1 out in vdd vdd pmos1 w={2 * wn} l=1.8e-07" in lines
    assert "M0 out in vss vss nmos1 w={wn} l=1.8e-07" in lines
    assert ".global 0" not in lines
    assert ".param wn=2e-06" in lines


def test_spectre_sources_and_controlled_sources_to_spice():
    root = spectre("""
        V1 (a 0) vsource type=pulse val0=0 val1=1.8 delay=1n rise=1n fall=1n width=5n period=10n
        V2 (b 0) vsource dc=0 mag=1 type=sine sinedc=0.9 ampl=0.1 freq=1M
        I1 (c 0) isource dc=1u
        E1 (d 0 a b) vcvs gain=10
        G1 (e 0 a b) vccs gm=1m
        F1 (f 0) cccs probe=V1 gain=2
        H1 (g 0) ccvs probe=V1 rm=1k
        """)
    lines = [line.strip() for line in edacurry.write_eldo(root).splitlines()]
    assert "V1 a 0 PULSE(0 1.8 1e-09 1e-09 1e-09 5e-09 1e-08)" in lines
    assert "V2 b 0 DC 0 AC 1 SIN(0.9 0.1 1e+06)" in lines
    assert "I1 c 0 DC 1e-06" in lines
    assert "E1 d 0 a b 10" in lines
    assert "G1 e 0 a b 0.001" in lines
    assert "F1 f 0 V1 2" in lines
    assert "H1 g 0 V1 1000" in lines


def test_expression_precedence_is_kept():
    root = spectre("R1 (a b) resistor r=(a+b)*c-(d-e)\n")
    assert "'(a + b) * c - (d - e)'" in edacurry.write_eldo(root)
    assert "{(a + b) * c - (d - e)}" in edacurry.write_ngspice(root)[0]
    assert "r=(a + b) * c - (d - e)" in edacurry.write_spectre(root)


def test_spectre_spice_blocks_are_read_with_the_eldo_frontend():
    root = spectre("""
        simulator lang=spectre
        R1 (a b) resistor r=1k
        simulator lang=spice
        .model nch nmos level=1 vto=0.7
        M1 d g s b nch W=1u L=1u
        simulator lang=spectre
        R2 (b 0) resistor r=2k
        """)
    c = components(root)
    assert c["m1"].device_type == edacurry.DeviceType.dev_mosfet and c["m1"].master == "nch"
    assert sorted(c) == ["m1", "r1", "r2"]


# ----------------------------------------------------------------------------
# SPICE dialects -> Spectre and back
# ----------------------------------------------------------------------------
def test_eldo_numbers_units_includes_and_parameters():
    root = eldo("""
        .include "models.lib"
        .param a=1 b='2*a'
        C1 n1 0 1pF
        R1 n1 0 1.23456789k
        V1 n1 0 DC 1.8 AC 1
        """)
    ng = edacurry.write_ngspice(root)[0]
    assert ".include models.lib" in ng
    assert ".param a=1" in ng
    assert "1e-12F" not in ng and "C1 n1 0 1e-12" in ng
    assert "R1 n1 0 1234.56789" in ng
    assert "V1 n1 0 DC 1.8 AC 1" in edacurry.write_eldo(root)
    sp = edacurry.write_spectre(root)
    assert "insensitive=yes" in sp
    assert "C1 (n1 0) capacitor c=1e-12" in sp
    assert "V1 (n1 0) vsource dc=1.8 mag=1" in sp
    assert "simulator lang=spice" in sp  # the include, read as SPICE by Spectre


def test_eldo_expressions_keep_their_meaning():
    # The Eldo grammar reads x*y+z as x*(y+z) and (t-25) as the list (t, -25): the
    # frontend rebuilds the expressions, so that every backend writes what was meant.
    root = eldo("""
        r1 a b r={x*y+z}
        r2 a b r={x-y-z}
        r3 a b r={-x+y}
        r4 a b r={(t-25)*k}
        r5 a b r={(t - 25)*k}
        v1 a 0 PULSE(0 1 1n -1)
        """)
    ng = edacurry.write_ngspice(root)[0]
    for expected in ("r1 a b {x * y + z}", "r2 a b {x - y - z}", "r3 a b {-x + y}",
                     "r4 a b {(t - 25) * k}", "r5 a b {(t - 25) * k}", "v1 a 0 PULSE(0 1 1e-09 -1)"):
        assert expected in ng, (expected, ng)
    sp = edacurry.write_spectre(root)
    assert "r1 (a b) resistor r=(x * y + z)" in sp, sp
    assert "r2 (a b) resistor r=(x - y - z)" in sp, sp
    assert "r4 (a b) resistor r=((t - 25) * k)" in sp, sp


def test_eldo_expressions_in_apexes():
    root = eldo("""
        .param a=1 b='2*a'
        r1 n1 0 '2*a'
        r2 n1 0 r='a+1'
        m1 d g s b nch W='400n' L='wl'
        """)
    el = edacurry.write_eldo(root)
    assert ".param a=1 b='2*a'" in el and "r1 n1 0 '2*a'" in el and "r2 n1 0 r='a+1'" in el, el
    assert "W=400n" in el and "L=wl" in el, el  # single values are written as before
    ng = edacurry.write_ngspice(root)[0]
    assert ".param a=1 b={2*a}" in ng and "r1 n1 0 {2*a}" in ng and "r2 n1 0 {a+1}" in ng, ng
    sp = edacurry.write_spectre(root)
    assert "parameters a=1 b=2*a" in sp and "r1 (n1 0) resistor r=2*a" in sp, sp


def test_eldo_subcircuit_local_parameters():
    root = eldo("""
        .subckt nw n1 n2 l=length w=width
        .param rsh=1100
        r1 n1 n2 'rsh*l/w'
        .ends nw
        """)
    el = [line.strip() for line in edacurry.write_eldo(root).splitlines()]
    assert ".subckt nw n1 n2 PARAM: l=length w=width" in el and ".param rsh=1100" in el, el
    ng = [line.strip() for line in edacurry.write_ngspice(root)[0].splitlines()]
    assert ".subckt nw n1 n2 l=length w=width" in ng and ".param rsh=1100" in ng, ng
    sp = [line.strip() for line in edacurry.write_spectre(root).splitlines()]
    assert "parameters l=length w=width" in sp and "parameters rsh=1100" in sp, sp
    # Eldo reads its own output back with the same two kinds of parameters.
    back = edacurry.parse_eldo_string(edacurry.write_eldo(root))
    sub = subckts(back)["nw"]
    assert sorted(name_of(p.left) for p in sub.parameters) == ["l", "w"]
    assert [c.control_type for c in sub.content if isinstance(c, edacurry.Control)] == [edacurry.ControlType.ctrl_param]


def test_parameter_names_in_source_functions_stay_readable_by_ngspice():
    # ngspice leaves `PULSE(vdd 0 ...)` unparsed: a parameter name as first value goes in braces.
    ng = edacurry.write_ngspice(eldo("V1 a 0 PULSE(vdd 0 1n 1n 1n 1u 2u)\nV2 b 0 PULSE(0 vdd 1n 1n 1n 1u 2u)\n"))[0]
    assert "V1 a 0 PULSE({vdd} 0 1e-09 1e-09 1e-09 1e-06 2e-06)" in ng, ng
    assert "V2 b 0 PULSE(0 vdd 1e-09 1e-09 1e-09 1e-06 2e-06)" in ng, ng
    # From Spectre, the names among the values of a source function are written '{name}', as Virtuoso does for HSPICE.
    root = spectre("""
        parameters vdd=1.5 vref=0.7
        V1 (a 0) vsource type=pulse val0=vdd val1=0 delay=1n rise=1n fall=1n width=1u period=2u
        V2 (b 0) vsource type=pwl wave=[0 vref 1u vref]
        R1 (a 0) resistor r=1k
        R2 (b 0) resistor r=1k
        """)
    el = edacurry.write_eldo(root)
    assert "V1 a 0 PULSE('{vdd}' 0 1e-09 1e-09 1e-09 1e-06 2e-06)" in el, el
    assert "V2 b 0 PWL(0 '{vref}' 1e-06 '{vref}')" in el, el
    # ngspice reads what the 2427 tool writes from that text.
    netlist = edacurry.write_ngspice(edacurry.parse_eldo_string(el))[0]
    point = operating_point(netlist)
    assert abs(point["a"] - 1.5) < 1e-9 and abs(point["b"] - 0.7) < 1e-9, (point, netlist)


def test_json_and_xml_keep_dialect_device_types_and_expressions():
    import tempfile
    roots = [spectre(BUFFER),
             eldo(".subckt nw n1 n2 l=length\n.param rsh=1100\nr1 n1 n2 'rsh*l'\nr2 n1 n2 r={(t-25)*k}\n.ends nw\n")]
    for root in roots:
        expected = edacurry.write_eldo(root)
        for writer, reader, suffix in ((edacurry.write_json, edacurry.parse_json, ".json"),
                                       (edacurry.write_xml, edacurry.parse_xml, ".xml")):
            with tempfile.TemporaryDirectory() as folder:
                path = Path(folder) / ("netlist" + suffix)
                path.write_text(writer(root))
                back = reader(str(path))
            assert back.netlist_type == root.netlist_type, suffix
            assert sorted((k, v.device_type) for k, v in components(back).items()) == \
                sorted((k, v.device_type) for k, v in components(root).items()), suffix
            assert edacurry.write_eldo(back) == expected, (suffix, edacurry.write_eldo(back), expected)


def test_spectre_keywords_as_parameter_names_and_spice_options():
    root = spectre("""
        L1 (a b) inductor l=1u ic=1m
        simulator lang=spice
        .option post=2
        simulator lang=spectre
        """)
    assert number(params(components(root)["l1"])["ic"].right) == 1e-3
    assert ".option post=2" in edacurry.write_eldo(root)


def round_trip_eldo_eldo(path):
    first = edacurry.parse_eldo(str(path))
    second = edacurry.parse_eldo_string(edacurry.write_eldo(first))
    a, b = components(first), components(second)
    assert sorted(a) == sorted(b), f"{path}: instances differ"
    for name in a:
        ta, tb = canonical(a[name]), canonical(b[name])
        assert ta[:3] == tb[:3], f"{path}: {name}: {ta[:3]} != {tb[:3]}"
        assert same_values(ta[3], tb[3]), f"{path}: {name}: {ta[3]} != {tb[3]}"


def test_round_trip_eldo_eldo():
    failures = []
    for path in eldo_test_circuits() + adsbenchmark_duts():
        try:
            round_trip_eldo_eldo(path)
        except Exception as error:  # noqa: BLE001
            failures.append(f"{path.name}: {error}")
    assert not failures, "\n".join(failures)


def round_trip_eldo_spectre_eldo(path):
    first = edacurry.parse_eldo(str(path))
    text = edacurry.write_spectre(first)
    second = edacurry.parse_spectre_string(text, str(path) + " (via Spectre)")
    a, b = components(first), components(second)
    assert sorted(a) == sorted(b), f"{path}: instances differ"
    for name in a:
        ta, tb = canonical(a[name]), canonical(b[name])
        assert ta[:3] == tb[:3], f"{path}: {name}: {ta[:3]} != {tb[:3]}"
        assert same_values(ta[3], tb[3]), f"{path}: {name}: {ta[3]} != {tb[3]}"
    assert sorted(subckts(first)) == sorted(subckts(second))


def eldo_test_circuits():
    folder = TEST_DIR / "eldo" / "circ_base"
    return sorted(folder.glob("*.cir")) if folder.exists() else []


def adsbenchmark_duts():
    """The DUT netlists of adsbenchmark and the copies the 2427 tool reads from its workspace."""
    workspace = ROOT / "tools" / "edacurry2427" / "workspace"
    files = [workspace / "bandgap" / "tb_bandgap.hsp", workspace / "ldo" / "tb_ldo.hsp"]
    if ADSBENCHMARK is not None:
        files = [ADSBENCHMARK / "BANDGAP" / "src" / "tb_bandgap.hsp", ADSBENCHMARK / "LDO" / "src" / "tb_ldo.hsp"] + files
    return [f for f in files if f.exists()]


def test_round_trip_eldo_spectre_eldo_on_repository_circuits():
    failures = []
    for path in eldo_test_circuits():
        try:
            round_trip_eldo_spectre_eldo(path)
        except Exception as error:  # noqa: BLE001
            failures.append(f"{path.name}: {error}")
    assert not failures, "\n".join(failures)


def test_round_trip_eldo_spectre_eldo_on_adsbenchmark():
    duts = adsbenchmark_duts()
    if not duts:
        skip("adsbenchmark not found")
    for path in duts:
        round_trip_eldo_spectre_eldo(path)


def tool_duts():
    """The DUT netlists that the 2427 tool reads from its workspace: the inputs of its campaigns."""
    workspace = ROOT / "tools" / "edacurry2427" / "workspace"
    files = [workspace / "bandgap" / "tb_bandgap.hsp", workspace / "ldo" / "tb_ldo.hsp"]
    return [f for f in files if f.exists()]


def test_ngspice_output_of_eldo_netlists_unchanged():
    """The 2427 flow (HSPICE in, ngspice out) must write exactly what it wrote before for its inputs.
    The adsbenchmark source of the bandgap differs in one line: `PULSE('vsup' ...)`, written
    `PULSE(vsup 0 ...)`, which ngspice does not read, now gets braces (the workspace copy of the
    tool had been edited to `'{vsup}'` by hand)."""
    duts = tool_duts()
    if not duts or REFERENCE_BUILD is None or not REFERENCE_BUILD.exists():
        skip("tool workspace or reference build (EDACURRY_REFERENCE_BUILD) not found")
    code = ("import sys; sys.path.insert(0, sys.argv[1]); import edacurry; "
            "sys.stdout.write(edacurry.write_ngspice(edacurry.parse_eldo(sys.argv[2]))[0])")
    for path in duts:
        reference = subprocess.run([sys.executable, "-I", "-c", code, str(REFERENCE_BUILD), str(path)],
                                   capture_output=True, text=True, check=True).stdout
        current = edacurry.write_ngspice(edacurry.parse_eldo(str(path)))[0]
        assert current == reference, f"{path.name}: ngspice output changed"


# ----------------------------------------------------------------------------
# Simulation: the same circuit written in Spectre and in SPICE must simulate alike
# ----------------------------------------------------------------------------
SPECTRE_CIRCUIT = """
    simulator lang=spectre
    global 0
    parameters wn=10u
    model nch mos1 type=n vto=0.7 kp=100u
    model pch mos1 type=p vto=-0.7 kp=40u
    subckt inv in out vdd vss
        M0 (out in vss vss) nch w=wn l=1u
        M1 (out in vdd vdd) pch w=2*wn l=1u
    ends inv
    I0 (in mid vdd 0) inv
    load (mid 0) resistor r=1M
    R1 (vdd in) resistor r=10k
    R2 (in 0) resistor r=20k
    V0 (vdd 0) vsource dc=1.8
    """

SPICE_CIRCUIT = """* reference
.param wn=10u
.model nch nmos level=1 vto=0.7 kp=100u
.model pch pmos level=1 vto=-0.7 kp=40u
.subckt inv in out vdd vss
M0 out in vss vss nch w={wn} l=1u
M1 out in vdd vdd pch w={2*wn} l=1u
.ends inv
XI0 in mid vdd 0 inv
Rload mid 0 1meg
R1 vdd in 10k
R2 in 0 20k
V0 vdd 0 DC 1.8
.end
"""


def test_spectre_and_spice_simulate_alike():
    reference = operating_point(SPICE_CIRCUIT)
    translated = operating_point(edacurry.write_ngspice(spectre(SPECTRE_CIRCUIT))[0])
    for node in ("in", "mid", "vdd"):
        assert abs(reference[node] - translated[node]) < 1e-9, (node, reference[node], translated[node])


def test_spice_spectre_spice_simulates_alike():
    original = edacurry.parse_eldo_string(SPICE_CIRCUIT)
    reference = operating_point(edacurry.write_ngspice(original)[0])
    via_spectre = spectre(edacurry.write_spectre(original))
    translated = operating_point(edacurry.write_ngspice(via_spectre)[0])
    for node in ("in", "mid", "vdd"):
        assert abs(reference[node] - translated[node]) < 1e-9, (node, reference[node], translated[node])


# ----------------------------------------------------------------------------
if __name__ == "__main__":
    failed = 0
    for name, function in sorted(globals().items()):
        if name.startswith("test_") and callable(function):
            try:
                function()
                print(f"PASS  {name}")
            except Skip as reason:
                print(f"SKIP  {name}: {reason}")
            except Exception as error:  # noqa: BLE001
                failed += 1
                print(f"FAIL  {name}: {type(error).__name__}: {error}")
    sys.exit(1 if failed else 0)
