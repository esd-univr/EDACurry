"""Prova il generatore dell'universo di edacurry2427 su una netlist e un elenco di sottocircuiti DUT.
Uso: EDACURRY_BUILD=... python -I probe_universe.py <tool_dir> <netlist> <dut1,dut2,...> [out_json]"""
import sys, os, json, io, contextlib, collections, time, traceback, faulthandler
if os.environ.get("TRACE"):
    faulthandler.dump_traceback_later(int(os.environ["TRACE"]), repeat=True, file=sys.stderr)
tool_dir, netlist, duts = sys.argv[1:4]
out_json = sys.argv[4] if len(sys.argv) > 4 else None
sys.path.insert(0, os.environ["EDACURRY_BUILD"]); sys.path.insert(0, tool_dir)
import edacurry
from src import Optimizer, DefectEngine
dut_list = json.load(open(duts[1:])) if duts.startswith("@") else [d.strip() for d in duts.split(",") if d.strip()]
manifest = {
    "dut": dut_list, "dialect": "hspice", "tolerance_limit": 5, "cmp_vars": [], "llm_triage": False,
    "include_bulk_opens": True, "perform_optimization": {"merge": os.environ.get("MERGE", "1") == "1", "collapse": True},
    "excluded_target": {"contents": [], "components": [{"name": None, "exclusion_reason": None}],
                        "parameters": [{"name": None, "exclusion_reason": None}]},
    "process_model": {"pdk_name": "adsbenchmark", "corner": "typical"},
}
# Netlist uniquificata (copie di cella): con UNIQ_MAP=<hierarchy map> il motore riceve i percorsi d'istanza come nella CLI,
# quindi risolve le porte delle copie fino ai nodi della DUT (pesi nulli degli short tra porte sullo stesso nodo)
if os.environ.get("UNIQ_MAP"):
    _map = json.load(open(os.environ["UNIQ_MAP"]))
    manifest["dut_subckts"] = dut_list
    manifest["dut_instance_paths"] = {name: c["path"] for name, c in _map["copies"].items()}
t0 = time.perf_counter()
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    circuit = edacurry.parse_eldo(netlist)
print(f"parsing: {time.perf_counter()-t0:.1f} s")
names = [c.name for c in circuit.content if hasattr(c, "name") and type(c).__name__ == "Subckt"]
print(f"sottocircuiti nel parse: {len(names)}")
kinds = collections.Counter()
missing = [d for d in dut_list if d not in names]
if missing:
    print("DUT non trovati nel parse:", missing[:10])
for c in circuit.content:
    if getattr(c, "name", None) in dut_list:
        for comp in c.content:
            kinds[str(comp.name)[0].lower()] += 1
print("elementi nei sottocircuiti DUT, per iniziale:", dict(kinds))
t1 = time.perf_counter()
try:
    with contextlib.redirect_stdout(io.StringIO()):
        Optimizer(circuit, netlist, manifest).optimize_merge()
        engine = DefectEngine(circuit, netlist, manifest)
        universe = engine.generate_defect_universe()
        details = json.loads(json.dumps(engine.get_universe_details(), default=str))
except Exception as e:
    print("ERRORE nel generatore:", repr(e)[:600])
    traceback.print_exc(limit=3)
    sys.exit(1)
print(f"universo: {len(universe)} difetti da simulare, generato in {time.perf_counter()-t1:.1f} s")
if out_json:
    json.dump(details, open(out_json, "w"))
recs = [r for v in details.values() for r in v]
print("record per tipo:", dict(collections.Counter(r.get("defect_type") for r in recs)))
print("esempi di defect_instance:", sorted({str(r.get("defect_instance")) for r in recs})[:6])
