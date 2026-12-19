"""Uniquify della gerarchia sotto un'istanza DUT di un testbench HSPICE.
edacurry2427 enumera e inietta i difetti per definizione di sottocircuito: con celle riusate, un difetto finirebbe
in tutte le istanze. Qui ogni istanza sotto il DUT riceve una copia propria della sua cella (nome <cella>__<percorso>),
così enumerazione e iniezione diventano per istanza, come richiede IEEE 2427 e come sono scritte le liste di riferimento.

Uso: python3 uniquify.py <tb.hsp> <istanza_DUT> <out_tb.hsp> <out_map.json>
Il resto del testo non cambia: le righe di continuazione '+' vengono unite e i commenti eliminati.
La mappa JSON contiene, per ogni copia: percorso d'istanza, cella originale, mappa porte locali -> reti appiattite."""
import sys, re, json

tb, dut_inst, out_tb, out_map = sys.argv[1:5]

def logical_lines(path):
    out = []
    for raw in open(path, encoding="latin-1").read().replace("\r", "").split("\n"):
        s = raw.strip()
        if not s or s.startswith("*") or s.startswith("$"):
            continue
        s = re.sub(r"\s\$.*$", "", s).rstrip()          # commento in linea HSPICE
        if s.startswith("+"):
            if out:
                out[-1] += " " + s[1:].strip()
            continue
        out.append(s)
    return out

def x_master_index(toks):
    """Indice del nome della cella in una riga X: l'ultimo token prima dei parametri (a=b)."""
    pstart = len(toks)
    for i in range(1, len(toks)):
        t = toks[i]
        if t == "=" or t.startswith("="):
            pstart = i - 1
            break
        if "=" in t:
            pstart = i
            break
    return pstart - 1

lines = logical_lines(tb)
items, subckts, cur = [], {}, None
globals_ = {"0", "gnd", "gnd!"}
for l in lines:
    low, toks = l.lower(), l.split()
    if low.startswith(".global"):
        globals_.update(t.lower() for t in toks[1:])
    if low.startswith(".subckt"):
        cur = {"name": toks[1], "header": toks, "body": []}
        subckts[toks[1].lower()] = cur
        items.append(("subckt", toks[1].lower()))
        continue
    if low.startswith(".ends"):
        cur = None
        continue
    if cur is not None:
        cur["body"].append(l)
    else:
        items.append(("line", l))

def is_global(n):
    n = n.lower()
    return n in globals_ or n.endswith("!")

# istanza DUT al livello alto
dut_line = [l for k, l in items if k == "line" and l.split()[0].lower() == dut_inst.lower()]
if not dut_line:
    sys.exit(f"istanza {dut_inst} non trovata al livello alto di {tb}")
toks = dut_line[0].split()
mi = x_master_index(toks)
root = toks[mi].lower()
root_ports = [p for p in subckts[root]["header"][2:] if "=" not in p]
root_nets = toks[1:mi]
if len(root_ports) != len(root_nets):
    sys.exit("numero di porte del DUT diverso dai nodi dell'istanza")

# celle usate fuori dal DUT (stimoli, checker, alimentazioni): il loro originale resta
def reach(name, acc):
    if name in acc or name not in subckts:
        return
    acc.add(name)
    for l in subckts[name]["body"]:
        if l[0].lower() == "x":
            t = l.split()
            reach(t[x_master_index(t)].lower(), acc)
outside = set()
for k, l in items:
    if k == "line" and l[0].lower() == "x" and l.split()[0].lower() != dut_inst.lower():
        t = l.split()
        reach(t[x_master_index(t)].lower(), outside)

used_names = {s["name"].lower() for s in subckts.values()}
def unique_name(master, path):
    base = re.sub(r"[^A-Za-z0-9_]", "_", f"{subckts[master]['name']}__{path.replace('.', '_')}")
    name, k = base, 1
    while name.lower() in used_names:
        k += 1
        name = f"{base}_{k}"
    used_names.add(name.lower())
    return name

copies = []          # (nome copia, header, body)
mapping = {}
def visit(master, path, uname, portmap):
    sub = subckts[master]
    ports = [p for p in sub["header"][2:] if "=" not in p]
    body = []
    for l in sub["body"]:
        if l[0].lower() == "x":
            t = l.split()
            m = t[x_master_index(t)].lower()
            if m in subckts:
                child_path = f"{path}.{t[0]}"
                child_ports = [p for p in subckts[m]["header"][2:] if "=" not in p]
                nets = t[1:x_master_index(t)]
                if len(nets) != len(child_ports):
                    print(f"ATTENZIONE: {child_path}: {len(nets)} nodi per {len(child_ports)} porte", file=sys.stderr)
                canon = lambda n: n if is_global(n) else portmap.get(n, f"{path}.{n}")
                child_map = {p: canon(n) for p, n in zip(child_ports, nets)}
                cu = unique_name(m, child_path)
                visit(m, child_path, cu, child_map)
                t[x_master_index(t)] = cu
                l = " ".join(t)
        body.append(l)
    header = list(sub["header"])
    header[1] = uname
    copies.append((uname, header, body))
    mapping[uname] = {"path": path, "master": sub["name"], "portmap": portmap}

visit(root, dut_inst, subckts[root]["name"], {p: n for p, n in zip(root_ports, root_nets)})

with open(out_tb, "w") as f:
    f.write(f"* Uniquified from {tb} below instance {dut_inst}: one subcircuit copy per instance\n")
    for k, v in items:
        if k == "line":
            f.write(v + "\n")
        elif v == root:
            for uname, header, body in copies:
                f.write(" ".join(header) + "\n")
                for b in body:
                    f.write(b + "\n")
                f.write(".ends\n")
        elif v in outside or v not in {mapping[u]["master"].lower() for u in mapping}:
            s = subckts[v]
            f.write(" ".join(s["header"]) + "\n")
            for b in s["body"]:
                f.write(b + "\n")
            f.write(".ends\n")
json.dump({"dut_instance": dut_inst, "root": subckts[root]["name"], "globals": sorted(globals_),
           "copies": mapping}, open(out_map, "w"), indent=1)
print(f"{len(copies)} copie di sottocircuito sotto {dut_inst} (cella radice {subckts[root]['name']}); "
      f"celle tenute anche in originale perché usate fuori dal DUT: {sorted(outside & {mapping[u]['master'].lower() for u in mapping})}")
