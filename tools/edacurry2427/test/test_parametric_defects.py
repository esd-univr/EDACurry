"""Parametric defects (Recommendations 3.1n and 3.2r, Rules 3.2c-e): each element has one MIN and one MAX defect, which
make its characteristic performance too low and too high. A MOSFET deviates its ratio W/L through W, with L unchanged;
a resistor, a capacitor, an inductor and a diode deviate their value or saturation current; a BJT, JFET or MESFET moves
all the principal parameters of its instance line together. Each record names every parameter it changes. The process
corners are the assumed ones or those of the manifest ("pdk_corners"), and DF_PDK is 2 or the manifest value ("df_pdk").

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_parametric_defects.py
or directly with python."""
import math
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine
import edacurry

NETLIST = """* parametric defects
.SUBCKT CELL a b c d
M1 a b c d NMOD W=2u L=0.5u M=2
R1 a b R=10k
R2 a c RMOD L=20u W=1u
R3 a d RMOD W=1u
C1 a b C=100
L1 a c L=100
D1 a b DMOD IS=1e-14
D2 a c DMOD
Q1 a b c QN IS=1e-16 BF=100 RB=10
J1 a b d JMOD VTO=-2 BETA=1e-3
.ENDS
XDUT a b c d CELL
.end
"""


def build(tmp: Path, excluded_parameter=None, **manifest_keys):
    src = tmp / "tb_parametric.hsp"
    src.write_text(NETLIST)
    manifest = {"dut": "CELL", "perform_optimization": {"merge": False, "collapse": True}, "include_bulk_opens": True,
                "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                                    "parameters": [{"name": excluded_parameter, "exclusion_reason": None}]},
                **manifest_keys}
    circuit = edacurry.parse_eldo(str(src))
    Optimizer(circuit, str(src), manifest).optimize_merge()
    engine = DefectEngine(circuit, str(src), manifest)
    universe = engine.generate_defect_universe()
    records = [r for v in engine.get_universe_details().values() for r in v if isinstance(r, dict)]
    return src, engine, records, {d.get_info()["defect_record"]["id"]: d for d in universe}


def parametric(records, element):
    found = [r for r in records if r["defect_instance"] == f"CELL.{element}" and str(r.get("defect_type")) == "parametric"]
    return {r["name"]: r for r in found} if len({r["name"] for r in found}) == len(found) else found


def defective(record):
    return {p["name"]: p["defective_value"] for p in record["parameters"]}


def close(a: dict, b: dict):
    return a.keys() == b.keys() and all(math.isclose(a[k], b[k], rel_tol=1e-12) for k in a)


def test_one_min_and_one_max_per_element():
    with tempfile.TemporaryDirectory() as d:
        _, _, records, models = build(Path(d))
    for element in ("M1", "R1", "R2", "R3", "C1", "L1", "D1", "Q1", "J1"):
        found = parametric(records, element)
        assert isinstance(found, dict) and set(found) == {"MIN", "MAX"}, (element, found)
        for r in found.values():
            assert r["weight"] == 1.0 and r["corner_source"] == "assumed" and r["df_pdk"] == 2.0      # Rec. 3.5g, 3.2q
            assert r["defect_id"] in models
            # the first changed parameter is repeated in the fields that were already there
            first = r["parameters"][0]
            assert (r["parameter_name"], r["typical_value"], r["pdk_corner_value"]) == (first["name"], first["typical_value"], first["corner_value"])
    # No principal parameter on the instance line: no parametric defect
    assert parametric(records, "D2") == {}


def test_mosfet_deviates_w_over_l_through_w():
    with tempfile.TemporaryDirectory() as d:
        _, _, records, _ = build(Path(d))
    found = parametric(records, "M1")
    for r in found.values():
        assert r["principal_quantity"] == "w_over_l" and r["deviation_corner"] == "±27.5%" and r["multiplier"] == "2"
        assert [p["name"] for p in r["parameters"]] == ["W"]                         # L is not changed
    # Corner 27.5 %, DF_PDK 2: +55 % (Rule 3.2d); -55 %, which is above half the corner value (Rule 3.2e)
    assert close(defective(found["MAX"]), {"W": 3.1e-6}) and math.isclose(found["MAX"]["pdk_corner_value"], 2.55e-6)
    assert close(defective(found["MIN"]), {"W": 0.9e-6}) and math.isclose(found["MIN"]["pdk_corner_value"], 1.45e-6)


def test_two_terminal_elements():
    with tempfile.TemporaryDirectory() as d:
        _, _, records, _ = build(Path(d))
    assert close(defective(parametric(records, "R1")["MAX"]), {"R": 15000}) and close(defective(parametric(records, "R1")["MIN"]), {"R": 5000})
    # A resistor given by its geometry: the resistance is deviated through the length, the width stays
    assert close(defective(parametric(records, "R2")["MAX"]), {"L": 30e-6}) and close(defective(parametric(records, "R2")["MIN"]), {"L": 10e-6})
    # Only the width: it is inversely proportional to the resistance (+50 % and -50 % of the resistance)
    assert close(defective(parametric(records, "R3")["MAX"]), {"W": 1e-6 / 1.5}) and close(defective(parametric(records, "R3")["MIN"]), {"W": 2e-6})
    assert parametric(records, "R3")["MAX"]["principal_quantity"] == "r"
    assert close(defective(parametric(records, "C1")["MAX"]), {"C": 150}) and close(defective(parametric(records, "C1")["MIN"]), {"C": 50})
    assert close(defective(parametric(records, "L1")["MAX"]), {"L": 150}) and close(defective(parametric(records, "L1")["MIN"]), {"L": 50})
    assert close(defective(parametric(records, "D1")["MAX"]), {"IS": 1.5e-14}) and close(defective(parametric(records, "D1")["MIN"]), {"IS": 0.5e-14})


def test_transistor_parameters_move_together():
    with tempfile.TemporaryDirectory() as d:
        _, _, records, _ = build(Path(d))
    # Lower current drive: less saturation current and gain, more base resistance; and the opposite
    assert close(defective(parametric(records, "Q1")["MIN"]), {"IS": 0.5e-16, "BF": 50, "RB": 15})
    assert close(defective(parametric(records, "Q1")["MAX"]), {"IS": 1.5e-16, "BF": 150, "RB": 5})
    assert parametric(records, "Q1")["MIN"]["principal_quantity"] == "is+bf+rb"
    # A negative parameter keeps its sign: the deviations are in magnitude (examples of Rule 3.2d)
    assert close(defective(parametric(records, "J1")["MAX"]), {"VTO": -3, "BETA": 1.5e-3})
    assert close(defective(parametric(records, "J1")["MIN"]), {"VTO": -1, "BETA": 0.5e-3})


def test_corners_and_df_pdk_from_the_manifest():
    corners = {"mosfet.w_over_l": {"low": -0.34, "high": 0.14},          # the W/L corners of Table E.3
               "resistor.r": {"low": -0.5, "high": 0.3},
               "capacitor.c": {"low": -0.1, "high": 0.2}, "inductor.l": {"low": -0.55, "high": 0.2}}
    with tempfile.TemporaryDirectory() as d:
        _, engine, records, _ = build(Path(d), pdk_corners=corners)
        _, engine15, records15, models15 = build(Path(d), pdk_corners=corners, df_pdk=1.5)
    m1 = parametric(records, "M1")
    assert m1["MAX"]["corner_source"] == "manifest" and m1["MAX"]["deviation_corner"] == "-34%/+14%"
    # +28 %; -68 % would go below half the corner value, which is the limit (Rule 3.2e)
    assert close(defective(m1["MAX"]), {"W": 2e-6 * 1.28}) and close(defective(m1["MIN"]), {"W": 2e-6 * 0.33})
    # The resistance examples of subclause 3.2: corners at 130 % and 50 % of typical give 160 % and 25 %
    assert close(defective(parametric(records, "R1")["MAX"]), {"R": 16000}) and close(defective(parametric(records, "R1")["MIN"]), {"R": 2500})
    assert parametric(records, "D1")["MAX"]["corner_source"] == "assumed"            # not in the manifest
    assert engine.get_parametric_setup()["df_pdk"] == 2.0
    assert engine.get_parametric_setup()["corners"]["resistor.r"] == {"low": -0.5, "high": 0.3, "source": "manifest"}
    assert engine.get_parametric_setup()["corners"]["diode.is"] == {"low": -0.25, "high": 0.25, "source": "assumed"}
    # The examples of Rules 3.2d and 3.2e with DF_PDK = 1.5: 100 -> 130 (corner 120), 85 (corner 90), 30 (corner 45)
    assert close(defective(parametric(records15, "C1")["MAX"]), {"C": 130}) and close(defective(parametric(records15, "C1")["MIN"]), {"C": 85})
    assert close(defective(parametric(records15, "L1")["MIN"]), {"L": 30})
    info = models15[parametric(records15, "C1")["MAX"]["defect_id"]].get_info()
    assert info["df_pdk"] == 1.5 and math.isclose(info["defective_value"], 130) and info["corner_source"] == "manifest"
    assert engine15.get_parametric_setup()["df_pdk"] == 1.5


def test_wrong_manifest_values_stop_the_generation():
    for keys in ({"pdk_corners": {"resistor.r": {"low": 0.25, "high": 0.25}}}, {"pdk_corners": {"resistor.r": {"high": 0.25}}},
                 {"pdk_corners": {"resistor.r": 0.25}}, {"df_pdk": 0}, {"df_pdk": "2"}):
        with tempfile.TemporaryDirectory() as d:
            try:
                build(Path(d), **keys)
            except ValueError as e:
                assert "pdk_corners" in str(e) or "df_pdk" in str(e)
            else:
                raise AssertionError(f"accepted {keys}")


def test_excluded_parameter_has_weight_zero_with_a_justification():
    with tempfile.TemporaryDirectory() as d:
        _, _, records, models = build(Path(d), excluded_parameter="w")
    for r in parametric(records, "M1").values():
        assert r["weight"] == 0 and "excluded" in r["z_w_j"] and r["parameters"] == [] and r["defect_id"] not in models
    # R3 has only its width
    assert all(r["weight"] == 0 for r in parametric(records, "R3").values())
    assert all(r["weight"] == 1.0 for r in parametric(records, "R1").values())


def test_injection_changes_the_named_parameters_only():
    with tempfile.TemporaryDirectory() as d:
        src, _, records, models = build(Path(d))
        lines = lambda rec: {l.split()[0]: l.split() for l in
                             edacurry.write_ngspice(models[rec["defect_id"]].inject(str(src)))[0].splitlines() if l.split()}
        values = lambda tokens: {t.split("=")[0]: float(t.split("=")[1]) for t in tokens if "=" in t}
        m1 = lines(parametric(records, "M1")["MAX"])["M1"]
        assert m1[1:6] == ["a", "b", "c", "d", "NMOD"] and close(values(m1), {"W": 3.1e-6, "L": 0.5e-6, "M": 2}), m1
        q1 = lines(parametric(records, "Q1")["MIN"])["Q1"]
        assert close(values(q1), {"IS": 0.5e-16, "BF": 50, "RB": 15}), q1
        r2 = lines(parametric(records, "R2")["MIN"])["R2"]
        assert close(values(r2), {"L": 10e-6, "W": 1e-6}), r2


if __name__ == "__main__":
    test_one_min_and_one_max_per_element()
    test_mosfet_deviates_w_over_l_through_w()
    test_two_terminal_elements()
    test_transistor_parameters_move_together()
    test_corners_and_df_pdk_from_the_manifest()
    test_wrong_manifest_values_stop_the_generation()
    test_excluded_parameter_has_weight_zero_with_a_justification()
    test_injection_changes_the_named_parameters_only()
    print("test_parametric_defects: OK")
