# ETS 2027 paper: how to reproduce the results

This folder holds what is needed to repeat the case study of the paper "TADKA: An Open-Source Implementation of
IEEE Std 2427-2025 for Analog Defect Coverage" (IEEE European Test Symposium 2027) with the tool in the parent
folder: the scripts that turn the output of the tool into the numbers of the paper, the engineer labels, one extra
manifest, and the numbers themselves as generated for the paper (`expected/`).

All commands below are run from the tool folder (the parent of this one). `<tool>.py` is the tool script in it.

| Result in the paper | Section below | Simulation time on our machine |
|---|---|---|
| Table III, defect universes of the five circuits | 2 | 10 min, no simulator |
| Table III, last two rows, and the comparison with the reference defect lists (Sec. V-B) | 3 | 3 min, no simulator |
| Table IV and Sec. V-C, bandgap | 4 | 1.2 h on 6 cores |
| Table IV and Sec. V-C, LDO | 5 | 53 h on 7 cores |
| Dependence on the integration method (Sec. VI) | 6 | minutes |

## 1. Environment

The runs of the paper used:

- Intel Core i7-9700 (8 cores), 64 GB, Ubuntu 26.04 under WSL2;
- the EDACurry Python module built from this repository as `CONTRIBUTING.md` describes (the tool and the scripts
  look for it in `../../build`; the scripts also accept the folder in the variable `EDACURRY_BUILD`);
- Python 3.14 with `psutil` 7.2, `requests` 2.32, `huggingface_hub` 2.7 and `textual` 8.2 (the tool imports the first
  three when it starts, also with the LLM triage off; `textual` draws the dashboard, which `--headless` replaces
  with plain progress lines);
- ngspice 42 built from source as a shared library (`./configure --with-ngshared --enable-xspice --enable-cider
  --enable-openmp --enable-klu --enable-osdi`), with the folder of `libngspice.so` in `LD_LIBRARY_PATH`. The defect
  universes (sections 2 and 3) need no simulator.

The LLM triage is off in every manifest used here (`"llm_triage": false`): no GPU and no model are needed, and every
label behind the detectable defect coverage is an engineer label written by the two scripts of sections 4 and 5.

## 2. Defect universes (Table III)

```sh
bash ets27/scripts/cli_universe_all.sh . <out>/universe
```

runs `--universe-only` on the five workspaces and writes, for each circuit, the log with time and peak memory, the
Defect Universe Details and the element list. Expected counts (cell copies, elements, enumerated defects, collapsed,
zero weight, to simulate):

| | Bandgap | LDO | PLL | SAR ADC | PHY |
|---|---|---|---|---|---|
| Cell copies | 0 | 180 | 589 | 1,202 | 8,772 |
| Elements | 92 | 414 | 3,168 | 3,432 | 35,023 |
| Enumerated | 868 | 5,144 | 40,582 | 43,294 | 437,475 |
| Collapsed | 66 | 410 | 790 | 3,255 | 13,158 |
| Zero weight | 11 | 235 | 382 | 1,615 | 5,956 |
| To simulate | 791 | 4,499 | 39,410 | 38,424 | 418,361 |
| Time on our machine (s) | 1.4 | 6.3 | 38 | 55 | 495 |

The counts do not depend on the machine. The PHY needs 1.3 GB of memory.

## 3. Reference defect lists (Table III, Sec. V-B)

The benchmark ships lists of shorts and opens for the bandgap, the LDO and the PLL. The comparison uses the original
test benches of the benchmark, not the workspaces of the tool:

```sh
git clone https://github.com/Infineon/adsbenchmark <ads> && git -C <ads> checkout d1f5c9b
bash ets27/scripts/prepare_reference.sh <ads> <out>/reference_netlists
bash ets27/scripts/compare_ref_all.sh . <ads> <out>/reference \
     bandgap=<out>/reference_netlists/bandgap ldo=<out>/reference_netlists/ldo \
     pll=<out>/reference_netlists/pll pll_v21=<out>/reference_netlists/pll_v21
python3 -I ets27/scripts/universe_circuits_tex.py <out>/universe <out>/reference <out>/universe_circuits.tex
```

Expected: no reference site is missing in the bandgap (162 shorts, 178 opens), in the LDO (998 and 1,038) and in the
PLL on netlist release 2.0 (8,506 and 8,529); on release 2.1, the one of Table III, 211 reference shorts and 204
reference opens name elements that the release removed. Five reference shorts get a zero weight (three in the
bandgap, two in the LDO). The messages of `uniquify.py`, `probe_universe.py` and `compare_ref_hier.py` are in
Italian, as in the runs behind the paper; `universe_circuits_tex.py` reads the logs. Its output is
`expected/universe_circuits.tex`, apart from the times and the peak memory of the runs.

## 4. Bandgap campaign (Table IV, Sec. V-C)

```sh
python3 <tool>.py -dut bandgap -i top.hsp -m workspace/bandgap/manifest_bandgap.json -t 150 --headless --workers 6
python3 <tool>.py -dut bandgap -i top.hsp -m workspace/bandgap/manifest_bandgap.json -t 600 --headless --workers 6
python3 -I ets27/scripts/label_tied_shorts.py workspace/bandgap/output/defect_coverage_details.json \
        workspace/bandgap/output/llm_triage
python3 <tool>.py -dut bandgap -i top.hsp -m workspace/bandgap/manifest_bandgap.json -t 600 --headless --workers 1 --no-llm
```

The second command simulates again, with 600 s, only the defects that timed out. The third writes the 28 engineer
labels (shorts between nodes that the test bench ties together, Rule 3.4e); the fourth repeats the analysis on the
stored results and applies them. The Defect Coverage Summary is `workspace/bandgap/output/coverage_report.txt`.

Sec. V-C also gives the coverage with a ±5 % band around the defect-free output in place of the test limits. It is an
analysis of the same stored results with another manifest, in a copy of the tool folder:

```sh
cp -r ../<tool> ../<tool>_relative && cd ../<tool>_relative
cp ets27/manifest_bandgap_relative_tolerance.json workspace/bandgap/
python3 <tool>.py -dut bandgap -i top.hsp -m workspace/bandgap/manifest_bandgap_relative_tolerance.json -t 600 \
        --headless --workers 1 --no-llm
cd ../<tool>
```

The numbers of the paper:

```sh
python3 -I ets27/scripts/make_results_tex.py workspace/bandgap <out>/results.tex --relative ../<tool>_relative/workspace/bandgap
python3 -I ets27/scripts/bandgap_universe_tex.py workspace/bandgap <out>/universe_stats.tex
```

| Bandgap | Shorts | Opens | Hard | Parametric |
|---|---|---|---|---|
| Simulated | 280 | 335 | 615 | 176 |
| Detected | 185 | 96 | 281 | 53 |
| Unknown | 3 | 7 | 10 | 0 |
| DC (%) | 72.4 | 40.3 | 51.4 | 30.1 |
| DDC (%), 28 labels | 85.3 | 40.3 | 54.2 | 30.1 |
| DC (%) with the ±5 % band | 63.5 | 30.4 | 41.8 | 5.7 |

## 5. LDO campaign (Table IV, Sec. V-C)

```sh
python3 <tool>.py -dut ldo -i top.hsp -m workspace/ldo/manifest_ldo.json -t 1500 --headless --workers 7
python3 -I ets27/scripts/ldo_label_tied_shorts.py . workspace/ldo
python3 <tool>.py -dut ldo -i top.hsp -m workspace/ldo/manifest_ldo.json -t 1500 --headless --workers 7 --no-llm
python3 -I ets27/scripts/ldo_results_tex.py workspace/ldo <out>/results_ldo.tex
```

The first command runs both passes that the manifest declares: 4,499 defects with `top.hsp` (45 h), then 615 of them
again with `top_second_pass.hsp` (Gear integration, 100 TΩ shunt, time-out 3,600 s; 8.3 h). An interrupted campaign
resumes with the same command. The second command writes the 189 engineer labels and the third applies them.
`ldo_results_tex.py` stops if a percentage that it computes differs from the Summary, or if a statement of the paper
about the LDO does not hold on the results.

| LDO | Shorts | Opens | Hard | Parametric |
|---|---|---|---|---|
| Simulated | 1,796 | 2,027 | 3,823 | 676 |
| Detected | 990 | 476 | 1,466 | 38 |
| Unknown | 22 | 39 | 61 | 2 |
| DC (%) | 93.4 | 83.8 | 90.5 | 5.6 |
| DDC (%), 189 labels | 95.0 | 83.8 | 91.6 | 5.6 |

In the campaign of the paper the first pass was simulated with an earlier commit of the same series, before the
second pass became a function of the tool; the tool resumed it because the campaign signature (defects, netlists,
entry point, simulator) was the same.

## 6. Integration method (Sec. VI)

Not scripted. The drain–bulk short of M82 in the bandgap (defect D410 of the universe above) is detected in the
campaign, where ngspice integrates with the trapezoidal method and the output oscillates. With `.options method=gear`
added to a copy of `workspace/bandgap/top.hsp`, the same defect netlist settles at 1.4009 V and passes all three
tests. `expected/fixed_instants.csv` has the measurements of the variants that we simulated.

## 7. What can differ on another machine

Counts, weights and universes are deterministic. Detection statuses come from ngspice transients: with another
ngspice version, build or platform, a simulation that the solver abandons, a time-out near the limit or a
measurement near a test limit can end differently, as Sec. VI of the paper discusses. Expect the unknown statuses
and a few detected or undetected ones to move, and the coverage figures with them in the last digit.

## Files

| Path | Content |
|---|---|
| `scripts/cli_universe_all.sh` | `--universe-only` on the five circuits, with time and memory |
| `scripts/prepare_reference.sh`, `scripts/uniquify.py` | netlists for the comparison with the reference lists |
| `scripts/compare_ref_all.sh`, `scripts/probe_universe.py`, `scripts/compare_ref_hier.py` | the comparison |
| `scripts/universe_circuits_tex.py` | numbers of Table III |
| `scripts/label_tied_shorts.py`, `scripts/ldo_label_tied_shorts.py` | engineer labels of the bandgap and of the LDO |
| `scripts/make_results_tex.py`, `scripts/bandgap_universe_tex.py` | numbers of the bandgap |
| `scripts/ldo_results_tex.py` | numbers of the LDO |
| `manifest_bandgap_relative_tolerance.json` | bandgap manifest without test limits (±5 % band) |
| `labels/` | the 28 and 189 engineer labels that the two scripts wrote for the paper, one file per circuit |
| `expected/*.tex` | the numbers of the paper as the scripts generated them (LaTeX macros) |
| `expected/fixed_instants.csv` | measurements of section 6 |

The Defect Coverage Summaries, the Defect Coverage Details and the per-defect measurements of the two campaigns are
too large for the repository: they are an attachment of its `ets27` release.
