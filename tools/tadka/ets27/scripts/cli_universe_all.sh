#!/usr/bin/env bash
# Defect universe of the five adsbenchmark circuits with the command line of the tool (--universe-only), with time and
# peak memory of each run (/usr/bin/time). For Tab. III run it on the idle PC; otherwise give the result to
# scripts/universe_circuits_tex.py with --provisional.
# Usage: bash scripts/cli_universe_all.sh <tool dir> <out dir> [circuits, default: bandgap ldo pll saradc phy]
#   <tool dir>: tools/<tool> of the repository (with ../../build); the tool script is the only .py file in it
set -u
T=$(readlink -f "$1"); mkdir -p "$2"; W=$(readlink -f "$2"); shift 2
CIRCUITS=${*:-bandgap ldo pll saradc phy}
PY=${PYTHON:-python3}
MAIN=$(ls "$T"/*.py | head -1)
mkdir -p "$W"
cd "$T"
for c in $CIRCUITS; do
  echo "######## $c ($(date +%H:%M:%S))"
  /usr/bin/time -f "time %e s, peak memory %M KB" nice -n 10 $PY "$MAIN" -dut $c \
      -m workspace/$c/manifest_$c.json --universe-only > "$W/univ_$c.log" 2>&1
  grep -E "subcircuit instances|Defect universe:|Traceback|Error|time " "$W/univ_$c.log" | tail -4
  cp workspace/$c/output/defect_universe_details.json "$W/dud_$c.json"
  cp workspace/$c/output/defect_universe_elements.json "$W/elements_$c.json"
done
echo "end $(date +%H:%M:%S)"
