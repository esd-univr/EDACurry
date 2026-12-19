#!/usr/bin/env bash
# Prepare the netlists that scripts/compare_ref_all.sh compares with the reference defect lists of adsbenchmark:
# the original test benches of the benchmark, with one copy of each subcircuit per instance below the DUT
# (scripts/uniquify.py), so that every defect site has the instance path that the reference lists use.
# Usage: bash scripts/prepare_reference.sh <adsbenchmark dir> <out dir>
#   <adsbenchmark dir>: a clone of https://github.com/Infineon/adsbenchmark at commit d1f5c9b
# Output: <out dir>/{bandgap,ldo,pll,pll_v21}/ with *_uniq.hsp and uniq_map.json.
#   pll:     netlist release 2.0 (commit d11bf56), the one that the reference lists of the PLL describe
#   pll_v21: netlist release 2.1 (commit d1f5c9b), the one of Table III
# The instance names are written as in the runs behind the paper (they end up in uniq_map.json).
set -eu
A=$(readlink -f "$1"); mkdir -p "$2"; O=$(readlink -f "$2")
S=$(dirname "$(readlink -f "$0")")
PY=${PYTHON:-python3}
[ "$(git -C "$A" rev-parse --short=7 HEAD)" = "d1f5c9b" ] || echo "warning: $A is not at commit d1f5c9b"
mkdir -p "$O/bandgap" "$O/ldo" "$O/pll" "$O/pll_v21"
git -C "$A" show d11bf56:PLL/src/tb_pll.hsp > "$O/pll/tb_pll.hsp"
$PY -I "$S/uniquify.py" "$A/BANDGAP/src/tb_bandgap.hsp" XI79 "$O/bandgap/tb_bandgap_uniq.hsp" "$O/bandgap/uniq_map.json"
$PY -I "$S/uniquify.py" "$A/LDO/src/tb_ldo.hsp"         xi83 "$O/ldo/tb_ldo_uniq.hsp"         "$O/ldo/uniq_map.json"
$PY -I "$S/uniquify.py" "$O/pll/tb_pll.hsp"             XDUT "$O/pll/tb_pll_uniq.hsp"         "$O/pll/uniq_map.json"
$PY -I "$S/uniquify.py" "$A/PLL/src/tb_pll.hsp"         xdut "$O/pll_v21/tb_pll_uniq.hsp"     "$O/pll_v21/uniq_map.json"
