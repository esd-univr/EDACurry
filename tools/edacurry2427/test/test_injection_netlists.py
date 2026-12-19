"""Every defect of a small circuit is injected, and the ngspice netlist that the Injector writes is compared with the
netlist of the golden simulation: the defect changes the line of its element as its entry of the Defect Universe Details
says (one terminal moved for an open, a copy with one device for an open in one of M devices, the named parameters for
a parametric defect, nothing for a short), adds the instance of the defect model and its subcircuit, and leaves every
other line as it is.

Run with the EDACurry build on the path, e.g.
    PYTHONPATH=<repo>/build python -m pytest tools/edacurry2427/test/test_injection_netlists.py
or directly with python."""
import math
import sys
import tempfile
from collections import Counter
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))
from src import Optimizer, DefectEngine, Injector
import edacurry

NETLIST = """* every defect kind
.SUBCKT CELL in out vdd vss sub
R1 vdd out R=10k
R2 vdd out R=10k
C1 out vss C=1p
L1 in n1 L=1n
D1 vss out DMOD area=2
M1 out in vss vss NMOD W=2u L=0.5u
M2 n1 n1 vss vss NMOD W=2u L=0.5u M=3
Q1 out in vss sub QN
J1 out in vss JMOD
.ENDS
XDUT in out vdd 0 sub CELL
.end
"""

MODELS = {"short_model": [("R_short", "100")],
          "open_model": [("R_open", "1e9")],
          "open_gate_model": [("R_dn", "5e11"), ("R_sn", "5e11"), ("R_ng", "1e12")]}


def element_lines(text: str):
    """Element lines of the DUT subcircuit and lines of the other subcircuits, by subcircuit and element name."""
    cells, current = {}, None
    for line in text.splitlines():
        tokens = line.split()
        if not tokens:
            continue
        if tokens[0].lower() == ".subckt":
            current = cells.setdefault(tokens[1], {})
        elif tokens[0].lower().startswith(".ends"):
            current = None
        elif current is not None:
            assert tokens[0] not in current, tokens[0]
            current[tokens[0]] = tokens[1:]
    return cells


def same(a, b):
    """Token lists are equal; a number, alone or in name=value, is compared as a number."""
    def split(token):
        name, _, value = token.rpartition("=")
        try:
            return name, float(value)
        except ValueError:
            return token, None
    def equal(x, y):
        (nx, vx), (ny, vy) = split(x), split(y)
        return x == y or (nx == ny and vx is not None and vy is not None and math.isclose(vx, vy, rel_tol=1e-12))
    return len(a) == len(b) and all(equal(x, y) for x, y in zip(a, b))


def with_values(tokens, new: dict):
    return [f"{t.split('=')[0]}={new[t.split('=')[0]]}" if "=" in t and t.split("=")[0] in new else t for t in tokens]


def test_every_defect():
    with tempfile.TemporaryDirectory() as d:
        src = Path(d) / "tb_injection.hsp"
        src.write_text(NETLIST)
        manifest = {"dut": "CELL", "perform_optimization": {"merge": True, "collapse": True}, "include_bulk_opens": True,
                    "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                                        "parameters": [{"name": None, "exclusion_reason": None}]}}
        circuit = edacurry.parse_eldo(str(src))
        Optimizer(circuit, str(src), manifest).optimize_merge()
        Path(manifest["merged_netlist"]).unlink(missing_ok=True)       # saved next to the tool sources, not used
        engine = DefectEngine(circuit, str(src), manifest)
        universe = engine.generate_defect_universe()
        records = {r["defect_id"]: r for v in engine.get_universe_details().values() for r in v if "defect_id" in r}
        golden = element_lines(edacurry.write_ngspice(circuit)[0])
        assert set(golden) == {"CELL"} and "R2" not in golden["CELL"]
        injector = Injector(str(src), Path(d))
        seen = Counter()

        for model in universe:
            defect_id = model.get_info()["defect_record"]["id"]
            rec = records[defect_id]
            name = rec["defect_instance"].split(".", 1)[1]
            kind = (str(rec["defect_type"]), rec["name"], rec.get("open_scope"))
            seen[kind] += 1
            text, _ = injector.inject_defect(model)
            assert (Path(d) / f"{defect_id}_netlist.txt").read_text() == text
            cells = element_lines(text)

            # What the defect must do to the line of its element, and which lines it must add
            expected = {k: list(v) for k, v in golden["CELL"].items()}
            line = expected[name]
            model_name = None
            if kind[0] == "parametric":
                expected[name] = with_values(line, {p["name"]: p["defective_value"] for p in rec["parameters"]})
                if expected[name] == line:
                    # ngspice takes the value of a resistor, capacitor or inductor without its name
                    (p,) = rec["parameters"]
                    expected[name] = [str(p["defective_value"]) if t == f"{p['typical_value']:g}" else t for t in line]
                assert expected[name] != line, (defect_id, line)
            elif kind[0] == "short":
                model_name = "short_model"
                expected[f"X{defect_id}"] = [rec["n1"], rec["n2"], model_name]
            else:
                model_name = rec["name"]
                index = rec["terminal_index"]
                node = line[index]
                assert node == (rec["g_node"] if model_name == "open_gate_model" else rec["n1"])
                moved = line[:index] + [f"{node}_open"] + line[index + 1:]
                if kind[2] == "one_of_m":
                    m = int(rec["multiplier"])
                    expected[name] = with_values(line, {"M": m - 1})
                    expected[f"{name}_1ofM"] = with_values(moved, {"M": 1})
                else:
                    expected[name] = moved
                if model_name == "open_gate_model":
                    expected[f"X{defect_id}"] = [rec["d_node"], f"{node}_open", rec["s_node"], model_name]
                else:
                    expected[f"X{defect_id}"] = [f"{node}_open", node, model_name]

            got = cells["CELL"]
            assert set(got) == set(expected), (defect_id, kind, sorted(set(got) ^ set(expected)))
            for element, tokens in expected.items():
                assert same(got[element], tokens), (defect_id, kind, element, got[element], tokens)
            # The subcircuit of the defect model, and nothing else
            assert set(cells) == ({"CELL", model_name} if model_name else {"CELL"}), (defect_id, set(cells))
            if model_name:
                resistors = cells[model_name]
                assert [(r, float(t[-1])) for r, t in resistors.items()] == [(r, float(v)) for r, v in MODELS[model_name]], resistors

    # Every kind of defect of package B has been injected
    assert seen[("short", "short_model", None)] >= 15
    for kind in (("open", "open_model", "terminal"), ("open", "open_model", "one_of_m"), ("open", "open_model", "instance"),
                 ("open", "open_gate_model", "terminal"), ("open", "open_gate_model", "one_of_m"), ("open", "open_gate_model", "instance"),
                 ("parametric", "MIN", None), ("parametric", "MAX", None)):
        assert seen[kind] >= 1, (kind, dict(seen))
    assert sum(seen.values()) == len(universe)


if __name__ == "__main__":
    test_every_defect()
    print("test_injection_netlists: OK")
