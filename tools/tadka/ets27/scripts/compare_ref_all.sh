#!/usr/bin/env bash
# Comparison of the defect universe of the tool with the reference defect lists of adsbenchmark (BANDGAP, LDO, PLL):
# the last two rows of Tab. III and the statements of Sec. V-B. For each circuit, scripts/probe_universe.py builds the
# Defect Universe Details on the uniquified netlist and scripts/compare_ref_hier.py compares its short and open sites
# with <adsbenchmark>/<CIRCUIT>/ref. scripts/universe_circuits_tex.py reads the compare_ref_<circuit>.log files.
# Usage: bash scripts/compare_ref_all.sh <tool dir> <adsbenchmark dir> <out dir> <name>=<prepared dir> ...
#   <tool dir>:     tools/<tool> of the repository (build in ../../build, or set EDACURRY_BUILD)
#   <name>:         bandgap, ldo or pll; a suffix after "_" names another netlist revision (pll_v21: revision 2.1,
#                   while the reference lists of the PLL belong to revision 2.0)
#   <prepared dir>: folder with the uniquified netlist of the circuit (*_uniq.hsp) and its uniq_map.json
# Output in <out dir>: details_<name>.json, compare_ref_<name>.json, compare_ref_<name>.log.
# The bandgap netlist is compared after the merge of parallel elements, the two hierarchical circuits before it, as in
# the runs behind the paper.
set -u
T=$(readlink -f "$1"); A=$(readlink -f "$2"); mkdir -p "$3"; O=$(readlink -f "$3"); shift 3
PY=${PYTHON:-python3}
S=$(dirname "$(readlink -f "$0")")
BUILD=${EDACURRY_BUILD:-$T/../../build}
for spec in "$@"; do
  name=${spec%%=*}; dir=$(readlink -f "${spec#*=}"); fmt=${name%%_*}
  case $fmt in
    bandgap) ref=BANDGAP; merge=1 ;;
    ldo)     ref=LDO;     merge=0 ;;
    pll)     ref=PLL;     merge=0 ;;
    *) echo "unknown circuit: $name"; exit 1 ;;
  esac
  net=$(ls "$dir" | grep -E "_uniq\.hsp$" | head -1)
  [ -n "$net" ] && [ -f "$dir/uniq_map.json" ] || { echo "$dir: uniquified netlist or uniq_map.json missing"; exit 1; }
  echo "######## $name ($dir/$net, merge=$merge) $(date +%H:%M:%S)"
  duts=$($PY -I -c "import json,sys; print(','.join(json.load(open(sys.argv[1]))['copies']))" "$dir/uniq_map.json")
  UNIQ_MAP="$dir/uniq_map.json" MERGE=$merge EDACURRY_BUILD="$BUILD" nice -n 10 $PY -I "$S/probe_universe.py" "$T" \
      "$dir/$net" "$duts" "$O/details_$name.json" 2>&1 | grep -E "universo|parsing|ERRORE|Traceback"
  UNIQ_NETLIST="$dir/$net" nice -n 10 $PY -I "$S/compare_ref_hier.py" "$O/details_$name.json" "$dir/uniq_map.json" \
      "$A/$ref/ref" $fmt "$O/compare_ref_$name.json" > "$O/compare_ref_$name.log" 2>&1
  cat "$O/compare_ref_$name.log"
done
echo "end $(date +%H:%M:%S)"
