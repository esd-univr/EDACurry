"""The weights of the hard defects follow the weighting list of the Annex E example (E.2): this test builds the
amplifier of that example and compares the weights with the rows of its Table E.1.

Rows that the tool reproduces: D1-D14 (resistors, capacitors, diodes), D15, D16, D18-D20 (M1), D21, D23, D24,
D26-D30, D32, D34 (M2), D35, D37-D40, D42, D43, D45 (M3).
Declared differences, each asserted below with the value of the table in a comment:
- shorts to bulk weigh 1 times M (the table has 0.2 for M2 and 1 for M3; the list has 1);
- the shorts of M1 between vb and Vss are summed over all four pairs of terminals (Rule 3.5a); row D17 sums two;
- the open in one of M gates has one record per gate model (Rule 3.2h), each with the weight of rows D22 and D36;
- the small capacitor Cpar also has its opens: the tool does not tell parasitic capacitors from design-intent ones;
- the two parallel diodes are merged by the tool, which adds the open of the merged diode (Permission 3.2s).

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_annex_e_weights.py
or directly with python."""
import math
import sys
import tempfile
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine
import edacurry

NETLIST = """* amplifier of the Annex E example
.SUBCKT LNA in out vdd vss
Rref1 vdd vb R=40k
Rref1b vdd vb R=40k
Rb1 vb1 in1 R=10k
Rb2 vb vb1 R=10k
Rout vdd out R=2k
C1 in in1 C=10p
Cpar vb out C=10f
D1 vss in dninsub area=1e-12
Din vss in dninsub area=1e-12
M1 vb vb vss vss nmos1 L=0.35u W=70u
M2 out vdd n1 vss nmos1 L=0.35u W=35u M=2
M3 n1 in1 vss vss nmos1 L=0.35u W=35u M=10
.ENDS
X1 in out vdd 0 LNA
.end
"""


def build(tmp: Path, collapse: bool = True):
    src = tmp / "tb_annex_e.hsp"
    src.write_text(NETLIST)
    manifest = {"dut": "LNA", "perform_optimization": {"merge": True, "collapse": collapse}, "include_bulk_opens": True,
                "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                                    "parameters": [{"name": None, "exclusion_reason": None}]}}
    circuit = edacurry.parse_eldo(str(src))
    Optimizer(circuit, str(src), manifest).optimize_merge()
    # optimize_merge saves the merged netlist next to the tool sources: remove this test's copy
    Path(manifest["merged_netlist"]).unlink(missing_ok=True)
    engine = DefectEngine(circuit, str(src), manifest)
    engine.generate_defect_universe()
    return [r for v in engine.get_universe_details().values() for r in v if isinstance(r, dict)]


def hard(records, element):
    """{label: weight} of the hard defects of an element with a weight, e.g. DS_SHORT, 1ofM_D_OPEN, G_ROPEN."""
    out = {}
    for r in records:
        if r["defect_instance"] != f"LNA.{element}" or str(r.get("defect_type")) == "parametric" or not r["weight"]:
            continue
        two_terminal = r["component_category"] in ("resistor", "capacitor", "diode")
        if str(r["defect_type"]) == "short":
            label = "SHORT" if two_terminal else "".join(r["terminals"]) + "_SHORT"
        else:
            kind = "OPEN" if r["name"] == "open_gate_model" or r["terminals"] != ["G"] else "ROPEN"
            label = kind if two_terminal else f"{r['terminals'][0]}_{kind}"
            label = {"one_of_m": "1ofM_", "instance": "", "terminal": ""}[r["open_scope"]] + label
        assert label not in out, (element, label)
        out[label] = round(float(r["weight"]), 9)
    return out


def test_resistors():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d))
    # D1, D2, D3: 40 kohm, two in parallel (merged by the tool)
    assert hard(records, "Rref1") == {"1ofM_OPEN": 100, "OPEN": 2, "SHORT": 0.04}
    assert hard(records, "Rb1") == {"OPEN": 12.5, "SHORT": 0.08}                 # D4, D5
    assert hard(records, "Rb2") == {"OPEN": 12.5, "SHORT": 0.08}                 # D6, D7
    assert hard(records, "Rout") == {"OPEN": 2.5, "SHORT": 0.4}                  # D8, D9
    collapsed = {r["defect_instance"]: r["collapsed"] for r in records
                 if str(r.get("defect_type")) == "open" and r["weight"] and r.get("open_scope") != "instance"}
    # 'Collapsed' of the table: 2 terminals; for the open in one of two resistors the tool counts 2 x 2 defects, as
    # row D13 and the merged-resistor example of subclause 3.1 do (row D1 has 2)
    assert collapsed["LNA.Rb1"] == 2 and collapsed["LNA.Rout"] == 2 and collapsed["LNA.Rref1"] == 4


def test_resistor_terminal_opens_without_collapsing():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d), collapse=False)
    # Each terminal open takes half of R / 800 ohm, so that the two of them weigh as the collapsed open of the table
    opens = [float(r["weight"]) for r in records if r["defect_instance"] == "LNA.Rb1" and str(r.get("defect_type")) == "open"]
    assert opens == [6.25, 6.25]


def test_capacitors():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d))
    assert hard(records, "C1") == {"OPEN": 2, "SHORT": 100}                      # D10, D11: 10 pF / 100 fF
    # D12: below 20 fF the reference is 50 fF: 10 fF / 50 fF. The table lists no open for this parasitic capacitor.
    assert hard(records, "Cpar") == {"OPEN": 2, "SHORT": 0.2}


def test_diodes():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d))
    # D13, D14: two parallel 1 µm² diodes. The tool merges them: the open of the merged diode is added.
    assert hard(records, "D1") == {"1ofM_OPEN": 2, "OPEN": 2, "SHORT": 2}
    assert not [r for r in records if r["defect_instance"] == "LNA.Din"]


def test_mosfets():
    with tempfile.TemporaryDirectory() as d:
        records = build(Path(d))
    # M1 (D15-D20), drain on gate and source on bulk: D17 is 71 in the table (D-S + D-B); all four pairs give 142
    assert hard(records, "M1") == {"B_OPEN": 0.2, "D_OPEN": 1, "DS_SHORT": 142, "G_ROPEN": 0.5, "G_OPEN": 0.5, "S_OPEN": 1}
    # M2 (D21-D34), M=2: D25, D31, D33 are 0.2 in the table, 1 x M here; D22 is one record of weight 1 in the table
    assert hard(records, "M2") == {
        "1ofM_D_OPEN": 2, "1ofM_G_ROPEN": 1, "1ofM_G_OPEN": 1, "1ofM_S_OPEN": 2, "B_OPEN": 0.2,
        "DB_SHORT": 2, "DG_SHORT": 70, "D_OPEN": 1, "DS_SHORT": 70, "G_ROPEN": 0.5, "G_OPEN": 0.5,
        "GB_SHORT": 2, "GS_SHORT": 70, "SB_SHORT": 2, "S_OPEN": 1}
    # M3 (D35-D45), M=10, source on bulk: D41 and D44 are 351 in the table (350 + one short to bulk), 350 + 10 here;
    # D36 is one record of weight 5 in the table
    assert hard(records, "M3") == {
        "1ofM_D_OPEN": 10, "1ofM_G_ROPEN": 5, "1ofM_G_OPEN": 5, "1ofM_S_OPEN": 10, "B_OPEN": 0.2,
        "DG_SHORT": 350, "D_OPEN": 1, "DS_SHORT": 360, "G_ROPEN": 0.5, "G_OPEN": 0.5, "GS_SHORT": 360, "S_OPEN": 1}


def test_weights_do_not_depend_on_collapsing():
    with tempfile.TemporaryDirectory() as d:
        collapsed = build(Path(d), collapse=True)
        separate = build(Path(d), collapse=False)
    total = lambda records: sum(float(r["weight"]) for r in records if str(r.get("defect_type")) in ("short", "open"))
    assert math.isclose(total(collapsed), total(separate))                       # Rule 3.5a


if __name__ == "__main__":
    test_resistors()
    test_resistor_terminal_opens_without_collapsing()
    test_capacitors()
    test_diodes()
    test_mosfets()
    test_weights_do_not_depend_on_collapsing()
    print("test_annex_e_weights: OK")
