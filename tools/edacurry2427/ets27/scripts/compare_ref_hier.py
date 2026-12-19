"""Confronta il Defect Universe Details di edacurry2427 (netlist uniquificata) con le liste di riferimento Infineon.
Uso: python3 compare_ref_hier.py <details.json> <uniq_map.json> <ref_dir> <ldo|pll|bandgap> [out_json]
Short: chiave (percorso del dispositivo, coppia di reti appiattite). Open: chiave (percorso del dispositivo, terminale).
Il terminale delle open viene dalla chiave `terminals` del record (P e N dei componenti a due terminali sono i terminali
1 e 2 delle liste di riferimento). Le open "una di M" e "istanza intera" di un terminale sono lo stesso sito."""
import sys, json, re, collections
det_path, map_path, refdir, fmt = sys.argv[1:5]
out_json = sys.argv[5] if len(sys.argv) > 5 else None
umap = json.load(open(map_path))
copies = umap["copies"]
globs = {g.lower() for g in umap["globals"]}
cmap = {u.lower(): (c["path"].lower(), {k.lower(): v.lower() for k, v in c["portmap"].items()}) for u, c in copies.items()}

def canon(u, n):
    path, pm = cmap[u.lower()]
    n = n.lower()
    if n in globs or n.endswith("!"):
        return n
    return pm.get(n, f"{path}.{n}")

# Reti unite da resistori "filo" (<= 1 mOhm, es. R0 C QB R='1u' nelle DFF del PLL): la lista di riferimento le tratta
# come una rete sola. Serve la netlist uniquificata (variabile d'ambiente UNIQ_NETLIST).
parent_of = {}
def find(x):
    while parent_of.get(x, x) != x:
        x = parent_of[x]
    return x
def spice_value(s):
    s = s.strip("'\"").lower()
    m = re.match(r"^([-+]?[0-9.]+(?:e[-+]?\d+)?)(meg|[fpnumkgt])?", s)
    if not m:
        return None
    mult = {"f": 1e-15, "p": 1e-12, "n": 1e-9, "u": 1e-6, "m": 1e-3, "k": 1e3, "meg": 1e6, "g": 1e9, "t": 1e12}
    return float(m.group(1)) * mult.get(m.group(2) or "", 1.0)
wires = 0
import os
if os.environ.get("UNIQ_NETLIST"):
    cur_u = None
    for l in open(os.environ["UNIQ_NETLIST"], encoding="latin-1"):
        t = l.split()
        if not t:
            continue
        if t[0].lower() == ".subckt":
            cur_u = t[1] if t[1].lower() in cmap else None
            continue
        if t[0].lower().startswith(".ends"):
            cur_u = None
            continue
        if cur_u and t[0][0].lower() == "r" and len(t) >= 4:
            vtok = [x.split("=", 1)[1] for x in t[3:] if x.lower().startswith("r=")] or [t[3]]
            v = spice_value(vtok[0])
            if v is not None and abs(v) <= 1e-3:
                a, b = find(canon(cur_u, t[1])), find(canon(cur_u, t[2]))
                if a != b:
                    parent_of[a] = b
                wires += 1
    print(f"resistori filo (<= 1 mOhm) usati per unire reti: {wires}")

def rows(name):
    out = []
    for l in open(f"{refdir}/{name}", encoding="latin-1").read().replace("\r", "").split("\n"):
        l = l.strip()
        if not l or l.startswith("*"):
            continue
        c = [x.strip() for x in re.split(r"[,\t]", l) if x.strip()]
        if c and c[0].lower().startswith("defect"):
            out.append(c)
    return out

clean = lambda s: re.sub(r"[{}]", "", s).lower()
ref_short, ref_open, malformed = {}, {}, []
for r in rows("defect_short.txt"):
    if fmt == "ldo":
        tag, a, b, dev = r[:4]
    else:
        tag, a, b, dev = r[0], r[1], r[2], re.sub(r"_turbo_m\d+$", "", r[3])
    ref_short[(clean(dev), frozenset((find(a.lower()), find(b.lower()))))] = tag
for r in rows("defect_open.txt"):
    if fmt == "ldo":
        tag, net, dev, term = r[:4]
    else:
        tag, net, pp, model, term = r[:5]
        dev = re.sub(r"_turbo_m\d+", "", pp.rsplit("-", 1)[0])
    if not clean(dev):
        malformed.append(r)
        continue
    ref_open[(clean(dev), term.lower())] = tag
if malformed:
    print(f"righe di riferimento malformate (dispositivo vuoto), escluse dal confronto: {len(malformed)}")

details = json.load(open(det_path))
TWO_TERMINAL = {"p": "1", "n": "2"}
ours_short, ours_open = {}, {}
for recs in details.values():
    for r in recs:
        if r.get("No_2427_defect") or "defect_type" not in r:
            continue
        u, dev = r["defect_instance"].split(".", 1)
        path = f"{cmap[u.lower()][0]}.{dev.lower()}"
        cat = r["component_category"]
        if r["defect_type"] == "short":
            ours_short.setdefault((path, frozenset((find(canon(u, r["n1"])), find(canon(u, r["n2"]))))), []).append(r)
        elif r["defect_type"] == "open":
            (terminal,) = r["terminals"]
            role = terminal.lower()
            if cat in ("resistor", "capacitor", "inductor", "diode"):
                role = TWO_TERMINAL[role]
            if r["name"] == "open_gate_model":
                role = "g_open_gate_model"
            ours_open.setdefault((path, role), (r, cat))

s_ref, s_our = set(ref_short), set(ours_short)
o_ref, o_our = set(ref_open), set(ours_open)
miss_s, miss_o = sorted(s_ref - s_our, key=str), sorted(o_ref - o_our, key=str)
print(f"short di riferimento: {len(s_ref)}; siti short nostri: {len(s_our)}; di riferimento mancanti nei nostri: {len(miss_s)}")
for k in miss_s[:8]:
    print("   mancante:", k[0], sorted(k[1]))
print(f"open di riferimento: {len(o_ref)}; siti open nostri: {len(o_our)}; di riferimento mancanti nei nostri: {len(miss_o)}")
for k in miss_o[:8]:
    print("   mancante:", k)
cls = collections.Counter()
for k in s_our - s_ref:
    r = ours_short[k][0]
    if len(k[1]) == 1:
        cls["stessa rete (peso 0)"] += 1
    elif r["component_category"] == "bjt":
        cls["BJT (diodi di substrato sub_diode)"] += 1
    elif r["component_category"] == "mosfet" and any(t in ("b",) for t in ()):
        cls["MOS"] += 1
    else:
        cls[f"altro {r['component_category']}"] += 1
print("short in più per classe:", dict(cls))
ex = collections.Counter((v[1], k[1]) for k, v in ours_open.items() if k not in o_ref)
print("open in più (categoria, terminale):", dict(ex))
zero_ref = [k for k in s_ref & s_our if not any(float(x.get("weight", 0)) > 0 for x in ours_short[k])]
print("short di riferimento che teniamo con peso 0:", len(zero_ref), [(k[0], sorted(k[1])) for k in zero_ref[:5]])
if out_json:
    json.dump({"missing_short": [[k[0], sorted(k[1])] for k in miss_s], "missing_open": [list(k) for k in miss_o]},
              open(out_json, "w"), indent=1)
