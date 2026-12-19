"""Resistors, capacitors and inductors whose value is written without a name ("R1 a b 10k", the most common SPICE form):
the first value without a name on the instance line is the value of the element. It sets the weights of its shorts and
opens (weighting list of the Annex E example), it gets the two parametric defects of the element (Recommendations 3.1n
and 3.2r), and the parametric defect is injected into that value, exactly as for an element written with "r=10k".

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_unnamed_values.py
or directly with python."""
import math
import re
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine
from src.utility import positional_value
import edacurry

# RU and RN, CU and CN, LU and LN: the same element with the value without and with its name
NETLIST = """* values without a name
.SUBCKT CELL a b c d e f g
RU a b 10k
RN a c r=10k
RT a d rmod 20k 0.001 0.002
RE a e 'rv*2'
RM a f 4k m=2
CU b c 1p
CN b d c=1p
CS b e 10f ic=0
LU c d 1n
LN c e l=1n
VS g 0 DC 0
.ENDS
XDUT a b c d e f g CELL
.end
"""


def build(tmp: Path, collapse: bool = False):
    src = tmp / "tb_unnamed_values.hsp"
    src.write_text(NETLIST)
    manifest = {"dut": "CELL", "perform_optimization": {"merge": False, "collapse": collapse}, "include_bulk_opens": True,
                "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                                    "parameters": [{"name": None, "exclusion_reason": None}]}}
    circuit = edacurry.parse_eldo(str(src))
    engine = DefectEngine(circuit, str(src), manifest)
    universe = engine.generate_defect_universe()
    records = [r for v in engine.get_universe_details().values() for r in v if isinstance(r, dict)]
    return src, universe, records, engine


def of(records, element, kind):
    return [r for r in records if r["defect_instance"] == f"CELL.{element}" and str(r.get("defect_type")) == kind]


def weights(records, element, kind):
    return sorted(float(r["weight"]) for r in of(records, element, kind))


def close(a, b):
    return len(a) == len(b) and all(math.isclose(x, y, rel_tol=1e-12) for x, y in zip(a, b))


def comparable(record: dict) -> dict:
    """A record without what differs between two elements that are the same apart from the way the value is written."""
    skipped = ("defect_id", "defect_instance", "n1", "n2", "parameter_name")
    data = {key: value for key, value in record.items() if key not in skipped}
    if data.get("parameters"):
        data["parameters"] = [{k: v for k, v in p.items() if k not in ("name", "positional")} for p in data["parameters"]]
    return data


def test_positional_value():
    circuit = edacurry.parse_eldo_string(NETLIST)
    cell = next(c for c in circuit.content if type(c).__name__ == "Subckt")
    found = {str(c.name): positional_value(c) for c in cell.content}
    # The first value without a name; the temperature coefficients after it are not the value
    assert found["RU"] == ("r", 0) and found["RT"] == ("r", 0) and found["RM"] == ("r", 0)
    assert found["CU"] == ("c", 0) and found["CS"] == ("c", 0) and found["LU"] == ("l", 0)
    # A value given by name, an expression (not evaluated by the tool) and other element types: nothing to name
    for name in ("RN", "CN", "LN", "RE", "VS"):
        assert found[name] == (None, None), (name, found[name])


def test_weights_follow_the_unnamed_value():
    with tempfile.TemporaryDirectory() as d:
        _, _, records, _ = build(Path(d))
    # Resistor of 10 kOhm: short 800 Ohm / R, each terminal open half of R / 800 Ohm
    assert close(weights(records, "RU", "short"), [800 / 10e3]) and close(weights(records, "RU", "open"), [10e3 / 1600] * 2)
    assert close(weights(records, "RT", "short"), [800 / 20e3]) and close(weights(records, "RT", "open"), [20e3 / 1600] * 2)
    # Capacitor: C / 100 fF from 20 fF up, C / 50 fF below; opens 1 per terminal
    assert close(weights(records, "CU", "short"), [10.0]) and close(weights(records, "CU", "open"), [1.0, 1.0])
    assert close(weights(records, "CS", "short"), [0.2])
    # Inductor: default weights, with or without the name
    assert close(weights(records, "LU", "short"), [1.0]) and close(weights(records, "LU", "open"), [1.0, 1.0])
    # M = 2: the short weighs twice; each terminal has the open of one device (x M) and the open of the instance (1)
    assert close(weights(records, "RM", "short"), [2 * 800 / 4e3])
    assert close(weights(records, "RM", "open"), [1.0, 1.0, 2 * 4e3 / 1600, 2 * 4e3 / 1600])
    # A value that the tool cannot read as a number keeps the default weights and has no parametric defect, as before
    assert close(weights(records, "RE", "short"), [1.0]) and close(weights(records, "RE", "open"), [1.0, 1.0])
    assert of(records, "RE", "parametric") == []

    # Written with or without the name, the element has the same defects with the same weights and values
    for unnamed, named in (("RU", "RN"), ("CU", "CN"), ("LU", "LN")):
        for kind in ("short", "open", "parametric"):
            a, b = of(records, unnamed, kind), of(records, named, kind)
            assert len(a) == len(b) > 0, (unnamed, kind)
            assert [comparable(r) for r in a] == [comparable(r) for r in b], (unnamed, kind)


def test_parametric_defects_of_the_unnamed_value():
    with tempfile.TemporaryDirectory() as d:
        src, universe, records, engine = build(Path(d))
        models = {m.get_info()["defect_record"]["id"]: m for m in universe}

        # One MIN and one MAX per element, on the value: corners at -/+ 25 %, DF_PDK = 2 (Rules 3.2d, 3.2e)
        for element, name, typical in (("RU", "r", 10e3), ("RT", "r", 20e3), ("RM", "r", 4e3), ("CU", "c", 1e-12),
                                       ("CS", "c", 10e-15), ("LU", "l", 1e-9)):
            parametric = {r["name"]: r for r in of(records, element, "parametric")}
            assert set(parametric) == {"MIN", "MAX"}, (element, sorted(parametric))
            for direction, corner, defective in (("MIN", 0.75, 0.5), ("MAX", 1.25, 1.5)):
                record = parametric[direction]
                assert record["weight"] == 1.0 and record["parameter_name"] == name and record["principal_quantity"] == name
                assert math.isclose(record["typical_value"], typical) and math.isclose(record["pdk_corner_value"], corner * typical)
                assert len(record["parameters"]) == 1 and record["parameters"][0]["positional"] is True
                assert math.isclose(record["parameters"][0]["defective_value"], defective * typical), record["parameters"]
        # The named form does not carry the mark
        assert all("positional" not in p for r in of(records, "RN", "parametric") for p in r["parameters"])
        assert engine.get_parametric_setup()["corners"]["resistor.r"] == {"low": -0.25, "high": 0.25, "source": "assumed"}

        def instance_line(text: str, element: str) -> list:
            return next(line.split() for line in text.splitlines() if line.split()[:1] == [element])

        def injected(element: str, direction: str) -> str:
            record = next(r for r in of(records, element, "parametric") if r["name"] == direction)
            text, _ = edacurry.write_ngspice(models[record["defect_id"]].inject(str(src)))
            return text

        golden, _ = edacurry.write_ngspice(edacurry.parse_eldo(str(src)))
        # The defective value replaces the value, and only it: the nodes, the model, the temperature coefficients and
        # the multiplier of the element, and every other element, are as in the defect-free netlist
        for element, direction, value in (("RU", "MAX", 15e3), ("RU", "MIN", 5e3), ("RT", "MAX", 30e3), ("RM", "MIN", 2e3),
                                          ("CU", "MAX", 1.5e-12), ("CS", "MIN", 5e-15), ("LU", "MAX", 1.5e-9)):
            text = injected(element, direction)
            before, after = instance_line(golden, element), instance_line(text, element)
            position = {"RT": 4}.get(element, 3)
            assert math.isclose(float(after[position]), value), (element, direction, after)
            assert before[:position] + before[position + 1:] == after[:position] + after[position + 1:], (before, after)
            others = lambda t: [line for line in t.splitlines() if line.split()[:1] != [element]]
            assert others(text) == others(golden), (element, direction)
        assert instance_line(injected("RT", "MAX"), "RT")[3:] == ["rmod", "30000", "0.001", "0.002"]
        assert instance_line(injected("RM", "MIN"), "RM")[4:] == ["m=2"]


def test_collapsed_open_of_an_unnamed_resistor():
    # With the two terminal opens collapsed, the open of the resistor weighs R / 800 Ohm, as in the Annex E example
    with tempfile.TemporaryDirectory() as d:
        _, _, records, _ = build(Path(d), collapse=True)
    assert close(weights(records, "RU", "open"), [0.0, 10e3 / 800])
    assert close(weights(records, "RN", "open"), [0.0, 10e3 / 800])


if __name__ == "__main__":
    test_positional_value()
    test_weights_follow_the_unnamed_value()
    test_parametric_defects_of_the_unnamed_value()
    test_collapsed_open_of_an_unnamed_resistor()
    print("test_unnamed_values: OK")
