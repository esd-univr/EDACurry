# Bandgap DUT

A bandgap voltage reference used as a device under test (DUT) by the
`edacurry2427` defect-injection and fault-simulation tool.

## Provenance

These sources are **not original work of the EDACurry project**. They are
derived from the [adsbenchmark](https://github.com/Infineon/adsbenchmark)
project by Infineon Technologies AG, a collection of benchmark circuits for
analog defect simulation and IEEE P2427 standard validation.

| | |
|---|---|
| Upstream repository | <https://github.com/Infineon/adsbenchmark> |
| Upstream path | `BANDGAP/src/` |
| Upstream commit | `ce4f658ff890a136d0f826391abffbfeb24bd8dc` (2022-05-24) |
| Upstream license | MIT (see [LICENSE](LICENSE)) |

The MIT License permits redistribution and modification; the required
copyright and permission notice is reproduced in [LICENSE](LICENSE). The
original Infineon disclaimer headers have been preserved verbatim in every
source file.

Upstream also ships `BANDGAP/doc/` (circuit documentation) and `BANDGAP/ref/`
(reference open- and short-defect lists). Those are not redistributed here;
refer to the upstream repository for them.

## Local modifications

The circuits were adapted to run under ngspice, which does not support the
Spectre `simulator lang` directive nor Verilog-A compiled models. All changes
are listed below; nothing else differs from upstream.

| File | Change | Reason |
|---|---|---|
| `model/bip_nom.scs` | `simulator lang = spice` commented out | Spectre-only directive, rejected by ngspice |
| `model/mosfets.scs` | `simulator lang = spice` commented out | Spectre-only directive, rejected by ngspice |
| `top.hsp` | `.hdl "checker/bg_checker.va"` commented out | ngspice cannot load Verilog-A modules |
| `top.hsp` | `.measure tran max_fail max v(fail)` commented out | `fail` is driven by the disabled Verilog-A checker |
| `top.hsp` | added `.measure tran v_bg_val AVG v(bg) from=50m to=100m` | replacement observation point: average bandgap output once settled |
| `top.hsp` | added `.measure tran` `v_idle`, `v_bg50`, `v_bg100` (output at 10, 50 and 100 ms) and `v_drift` (difference of the last two) | the tests of the Verilog-A checker at its instants; the manifest compares `v_idle`, `v_bg50` and `v_drift` with the checker's limits (`test_limits`) |
| `tb_bandgap.hsp` | `'vsup'` → `'{vsup}'` in the `V3` pulse source | ngspice parameter-substitution syntax |
| `tb_bandgap.hsp` | checker instance `XI89 bg fail testnr bg_chk` commented out | instantiates the disabled Verilog-A checker |

`checker/bg_checker.va` and `model/readme.txt` are unmodified. The Verilog-A
checker is kept in the tree for reference and for future use with a simulator
that supports it.

To diff against upstream:

```sh
git clone https://github.com/Infineon/adsbenchmark.git
diff -r adsbenchmark/BANDGAP/src .
```

## Usage

This section applies to every workspace; the other workspace READMEs refer to it. Clause numbers refer to
IEEE Std 2427-2025. Commands are run from `tools/edacurry2427`.

```sh
python3 edacurry2427.py -dut bandgap -i top.hsp -m workspace/bandgap/manifest_bandgap.json -t <timeout_s>
python3 edacurry2427.py -dut bandgap -m workspace/bandgap/manifest_bandgap.json --universe-only
```

The first command builds the defect universe, simulates the defect-free circuit and every defect with ngspice,
analyses the results and writes the reports. The second one stops after the defect universe.

### Command line

| Argument | Meaning |
|---|---|
| `-dut <name>` | name of the workspace folder under `workspace/`; the netlist of the DUT is `tb_<name>.*` in that folder (the subcircuits to analyse are named by the manifest) |
| `-m <file>` | manifest (JSON), see below |
| `-i <file>` | simulation entry point, a file of the workspace folder that includes the netlist by its file name (`.include "tb_<name>.hsp"`); not needed with `--universe-only` |
| `-t <seconds>` | time-out of each simulation, measured on the simulation itself; not needed with `--universe-only` |
| `--universe-only` | write the Defect Universe Details and the element list, print the counts, and stop: no simulator is needed |
| `--headless` | no dashboard: plain progress lines, suitable for `nohup` and log files. Automatic when the output or the input is not a terminal. The LLM triage then runs without its dashboard too. The final question about removing the temporary files is not asked and nothing is removed |
| `--workers <N>` | number of simulation processes (default: one per CPU core); each runs ngspice with one thread |
| `--restart` | rename `simulation_results/` to `simulation_results_archived_<date>-<time>/` and simulate the campaign from the beginning (see "Stored results"). Triage and review files are not touched |
| `--restart-second-pass` | the same for `simulation_results_second_pass/` only: the defects of the second pass (manifest key `second_pass`) are simulated again and the results of the first pass are kept. `--restart` starts both again |
| `--no-llm` | do not ask the LLM, whatever the manifest says, e.g. to repeat the analysis and apply labels and review decisions |

### Manifest keys

Required keys:

| Key | Value | Use |
|---|---|---|
| `dut` | name, or list of names | subcircuits whose elements get defects (the application circuitry) |
| `dialect` | `"hspice"`, `"eldo"`, `"spectre"`, ... | dialect of the netlist. A Spectre netlist is translated by EDACurry to an Eldo/HSPICE netlist (`output/translated_*.hsp`, renamed instances in `output/spectre_renames.json`) on which the flow runs. For `hspice` and `eldo` ngspice is set to its HSPICE compatibility mode |
| `tolerance_limit` | number (percent) | a compared variable without absolute limits passes inside golden value ± this percentage |
| `cmp_vars` | list of names | measurements (`.measure`) of the entry point that are compared; a defect is detected when one of them is outside its limits. May be empty for `--universe-only` |
| `include_bulk_opens` | `true` / `false` | `false` gives weight 0, with its justification, to the opens of MOSFET bulk and BJT substrate terminals (Permission 3.1z, Rule 3.1m) |
| `excluded_target` | `{"contents": [...], "components": [...], "parameters": [...]}`, each a list of `{"name": ..., "exclusion_reason": ...}` | `components`: elements without defects, by instance name; `contents`: transistors without defects, by model name; `parameters`: instance parameters without parametric defects. Excluded elements are listed as `No_2427_defect` with the reason (Rule 3.1f); the defects of an excluded parameter keep their record with weight 0 and the reason (Rule 3.1m) |

Optional keys:

| Key | Value (default) | Use |
|---|---|---|
| `perform_optimization` | `{"merge": bool, "collapse": bool}` (both `false`) | `merge`: identical parallel elements (same instance line apart from the name) become one element with multiplier M (Permission 3.1x); the merged netlist is saved in `optimized netlists/`. `collapse`: the two terminal opens of a two-terminal element become one defect (Recommendation 3.1t), and so do the shorts of one element that join the same two nodes (Recommendation 3.2p); the collapsed defect has the sum of the weights (Rule 3.5a) |
| `dut_instance` | instance path, e.g. `"XI83"` | hierarchical DUT: every subcircuit instance below this instance gets its own copy of its cell (`output/uniquified_*`, `output/hierarchy_map.json`), so that each defect is in one instance only |
| `test_limits` | `{"<variable>": {"lower": x, "upper": y}}` | absolute limits of a compared variable, instead of golden ± tolerance; `null` leaves a side open |
| `process_model` | `{"pdk_name": ..., "corner": ..., ...}` | printed in the Summary |
| `df_pdk` | positive number (`2.0`) | DF_PDK of the parametric defects (Rule 3.2c, Recommendation 3.2q) |
| `pdk_corners` | `{"<type>.<quantity>": {"low": x, "high": y}}` | relative deviations of the two PDK corners from typical (`-1 < low <= 0`, `high >= 0`), e.g. `{"mosfet.w_over_l": {"low": -0.34, "high": 0.14}}`. Quantities: `resistor.r`, `capacitor.c`, `inductor.l`, `diode.is`, `mosfet.w_over_l`, and `<type>.<parameter>` for `bjt`, `jfet`, `mesfet`. Without it the tool assumes ±27.5 % for the W/L of a MOSFET and ±25 % for the other quantities, and the Summary says so |
| `spectre_device_types` | `{"<master>": "<EDACurry device type>"}` | Spectre input: type of a master that is defined in a file the tool does not read |
| `llm_triage` | `true` / `false` (`true`) | ask the LLM about undetected and unknown defects |
| `github_token` | text | needed only when the LLM is really used (download of the LLM engine); without it the analysis goes on without the LLM and says so |
| `accept_unreviewed_llm_classification` | `true` / `false` (`false`) | apply the classifications proposed by the LLM without the review described below; the Summary then says so, with their number |
| `test_description` | text | description of the tests, printed with the tested variables and their limits (Recommendation 3.7d); without it the Summary lists 3.7d as not exercised |
| `simulator_accuracy` | text | simulator options used and how they compare with those of design verification (Recommendation 3.3l); without it the Summary lists 3.3l as not exercised |
| `unused_circuitry` | list of `{"name": ..., "rationale": ...}` | unused circuitry stated in the Summary (Rule 3.7b); without it the Summary says that none is declared |
| `known_limitations` | list of texts | printed in the Summary under "Known limitations" |
| `second_pass` | `{"entry_point": file, "reason": text, "defect_models": [names], "unknown_causes": [causes], "timeout_s": seconds}` | a second pass of the campaign with another entry point for a declared group of defects (see "Second pass"). `entry_point` and `reason` are required, with at least one of `defect_models` (defect model names, e.g. `open_gate_model`) and `unknown_causes` (`simulator`, `computer`, `test`); `timeout_s` defaults to the time-out of the command line |

The tool adds `dut_subckts`, `dut_instance_paths`, `merged_elements`, `merge_plan` and `merged_netlist` to the manifest
in memory; they are not meant to be written in the file.

### Defect universe

- Shorts between every pair of terminals of each element, opens in every terminal, with the weights of the worked
  example of Annex E (the expressions in use are printed in Section 3 of the Summary). Two terminals on one node are
  not a short site: the record stays with weight 0 and its justification.
- An instance with a whole multiplier M of 2 or more has two opens for each terminal: the open in one of its M devices
  (`open_scope: "one_of_m"`, injected in a copy of the instance with one device, the instance keeping M-1), and the
  open of the whole instance (`open_scope: "instance"`). Bulk and substrate have the open of the instance only.
  `open_scope: "terminal"` is the open of an instance with M = 1.
- Two parametric defects for each element, `MIN` and `MAX`, on its principal quantity: the value of a resistor,
  capacitor or inductor, the saturation current `is` of a diode, the W/L of a MOSFET (through W), the model parameters
  given on the instance line of a BJT, JFET or MESFET. An element without such a parameter on its instance line has no
  parametric defect; the Summary counts these elements.
- The value of a resistor, capacitor or inductor may be written with its name (`r=10k`) or as the first value without a
  name (`R1 a b 10k`). A value that is an expression is not evaluated: the element then has the default weights and no
  parametric defect.
- Elements of a type that the tool does not handle, and instances of subcircuits outside `dut`, are listed as
  `No_2427_defect` with the reason and counted in the Summary.

### Output files

In `workspace/<dut>/output/`:

| File | Content |
|---|---|
| `defect_universe_details.json` | Defect Universe Details, `{subcircuit: [record, ...]}`: one record for each defect, also those with weight 0 (key `z_w_j`: the justification) and those collapsed into another one (`collapsed_into`), and one for each element without defects (`No_2427_defect`). Main keys: `defect_id`, `defect_type`, `defect_instance`, `name` (defect model), `n1`, `n2`, `terminals`, `terminal_index`, `open_scope`, `multiplier`, `weight`, `collapsed`, `collapsed_from`, `merged`; for parametric defects `parameter_name`, `typical_value`, `pdk_corner_value`, `deviation_corner`, `principal_quantity`, `parameters`, `corner_source`, `df_pdk`. After the analysis also `potentially_undetectable`, `structurally_undetectable`, `reason_code`, `category_explanation` (Recommendation 3.1s) |
| `defect_universe_elements.json` | the element list of the Defect Universe Details (Rule 3.1f): every circuit element of the DUT with its type, model, multiplier, the node on each terminal, `No_2427_defect` and its reason, `supported` |
| `defect_coverage_details.json` | Defect Coverage Details, `{defect id: record}` for the defects with weight > 0: `detection_status` (`detected`, `undetected`, `unknown`, `unsimulated`), `unknown_cause` and `unknown_detail`, the applied label (`undetectability_reason`, `reason_code`, `category_explanation`, `label_source`, `label_status`, `label_note`), the state of an LLM proposal, the simulation the status comes from (`simulation_pass`: 1 or 2; for a defect of the second pass also `second_pass_reason` and `first_pass_status`), and what the defect is applied to (`terminals`, `terminal_index`, `open_scope`, `parameters`, `collapsed_from`) |
| `coverage_report.txt` | Defect Coverage Summary |
| `llm_triage/triage@<defect id>.json` | labels of an engineer and answers of the LLM (see below) |
| `llm_review.csv`, `llm_review.previous.csv` | proposals of the LLM with the decisions of the reviewer; the file found at a run, when the tool rewrites it |

In `workspace/<dut>/`: `simulation_results/<defect id>.json` (one result for each defect: `target`,
`timeout_limit_exceeded`, `simulation_result` (the log), `simulation_attempted`, `simulation_error`, `timeout_s`,
`duration_s`), `simulation_results/golden_report.json`, `simulation_results/campaign/campaign_meta.json` (signature,
time-out, ngspice version, sessions, counts), `simulation_results_second_pass/` (the same files for the defects of a
second pass, with the defect-free simulation of its entry point), `ngspice_defected_netlists/<defect id>_netlist.txt`
(the netlist simulated for each defect), `tmp_logs/` (removed at the end of a campaign).

### Stored results: resume, longer time-out, restart

- Every result is written as soon as its simulation ends. Running the same command again continues an interrupted
  campaign; when every result is there, only the analysis is repeated and the reports are rewritten.
- Stored results are reused only if they belong to the same campaign. The campaign signature covers the list of the
  defects to simulate (elements, nodes, models, parameter values), the netlist, the entry point and every file it
  includes, the simulator settings that the tool sends, the dialect and the ngspice version. The time-out, the number of
  workers and the weights are not part of it.
- With a different signature, or with results that have no campaign metadata (for example those of an earlier version
  of the tool), the tool stops, says what changed and deletes nothing. `--restart` archives the results folder and
  starts again.
- A longer time-out on the same campaign simulates again only the defects that timed out. Each result records the
  time-out it was simulated with (`timeout_s`); the Summary states them.
- A defect whose simulation could not be started (`simulation_attempted: false`, e.g. an injection error) is tried again
  at the next run. A simulation that the simulator did not complete is a result (status unknown) and is not repeated,
  unless a second pass is declared for it.
- The progress lines count the simulations that ran to their end and, among them, those without all the compared
  measurements (the solver gave up, or a measurement failed: they become unknown), the time-outs, the crashes of the
  simulator process and the defects that could not be simulated.
- The campaign stops with an error, before the analysis, when the defect-free simulation gives no valid reference
  (failure, time-out, none of `cmp_vars` in its output), when a result is missing or belongs to no defect of the
  campaign, and when no simulation at all could be started.
- One campaign at a time can run on a workspace.

### Second pass

A simulator setting that the circuit needs can be wrong for one defect model: a shunt on every node, added so that the
defect-free circuit converges, also decides the voltage of the floating gate of an open gate defect (Annexes C.2.2 and
D). And a simulation that the solver abandons can often be completed with another integration method (Annex C.2.3).
The manifest key `second_pass` declares a second entry point, i.e. the same test with other simulator settings, and
the defects it applies to:

```json
"second_pass": {
    "entry_point": "top_second_pass.hsp",
    "reason": "why these defects need other settings (printed in the Summary)",
    "defect_models": ["open_gate_model"],
    "unknown_causes": ["simulator", "computer"],
    "timeout_s": 3600
}
```

- After the first pass, which simulates every defect with the entry point of the command line, the tool selects the
  defects whose model is in `defect_models` and those whose first simulation gave no result for a cause in
  `unknown_causes`. It simulates the defect-free circuit and the selected defects with the second entry point, in
  `simulation_results_second_pass/`.
- A selected defect takes its status from the second pass, compared with the defect-free simulation of the second
  pass, also when the first pass had a status for it. The measurements and their limits are those of the manifest for
  both passes; the second defect-free simulation must give the same compared variables as the first.
- `defect_coverage_details.json` says for each defect which pass its status comes from, why it was selected
  (`model:<name>` or `unknown:<cause>`) and what the first pass had found. The Summary states the two entry points, the
  statements in which they differ, the reason given in the manifest, the selection and what the second pass changed.
- The second pass has its own signature, which covers its entry point and the whole defect list. The same command
  resumes it; the selection is computed again at every run, so it follows the first pass (a longer time-out there
  leaves fewer defects without a result) and the results already stored for the second pass stay valid.
  `--restart-second-pass` archives its results only.

### Detection status

`detected`: one compared variable is outside its limits. `undetected`: every compared variable has a value inside its
limits. `unknown`: the simulation was attempted and did not give every value; the tool states the cause in
`unknown_cause` (Recommendation 3.3m): `computer` (time-out, job ended without a result), `simulator` (the solver gave
up), `test` (the simulation completed and a measurement has no value). `unsimulated`: no simulation was attempted. The
status and the cause are decided by the tool from the simulation results and are never changed by a label.

### Undetectable defects: labels and review

A defect leaves the detectable defect coverage only with a potentially or structurally undetectable label that carries
a reason of Rule 3.4d or Rule 3.4e. The files `output/llm_triage/triage@<defect id>.json` carry these labels:

- A file written by an engineer is applied as it is. It needs `defect_id`, `category` (`potentially_undetectable` or
  `structurally_undetectable`), `reason_code` and, for the reasons marked with *, `category_explanation`:
  - potentially undetectable: `OPEN_ONE_OF_N_PARALLEL`, `SHORT_ONE_OF_N_SERIES`, `TEST_ACCESS`*, `YIELD_REDUNDANCY`,
    `OTHER`*;
  - structurally undetectable: `YIELD_REDUNDANCY`, `OPEN_UNUSED_OUTPUT`, `SHORT_RESISTOR_INPUT_TO_RAIL`,
    `SHORT_SAME_VOLTAGE_NODES`, `DISALLOWED_STIMULUS`*, `OTHER`*.

  Labels without `reason_code` whose `technical_reason` starts with `Rule 3.4e:` or `Rule 3.4d:` followed by the reason
  in words keep working. `"source": "engineer"` is optional.
- Defect ids are serial numbers: they change when the defect universe changes (another netlist, other manifest options,
  another version of the tool). A label should therefore name its defect: `"instance_name"` (the element as named in
  `defect_coverage_details.json`, or its hierarchical name) and, optionally, `"defect_type"` (`short`, `open`,
  `parametric`) and `"terminals"` (e.g. `["D", "S"]` or `"D-S"`). The tool ignores, and reports as `stale`, a label
  whose id now belongs to another element, type or terminals. A label without `instance_name` is applied to whatever
  defect has its id; the tool prints one warning with the number of such labels and the Summary states how many of
  them were applied. Example:

  ```json
  {"defect_id": "D46", "instance_name": "toy.RS", "defect_type": "short", "terminals": ["P", "N"],
   "category": "structurally_undetectable", "reason_code": "SHORT_SAME_VOLTAGE_NODES",
   "technical_reason": "Both nodes are at 0 V in every test.", "suggested_remediation": "None"}
  ```
- A file written by the LLM (`"source": "llm"`) is a proposal. The tool lists the proposals in `output/llm_review.csv`;
  write `confirmed` or `rejected` in the `review_status` column, your name in `reviewer`, and run the tool again (with
  `--no-llm` to be sure that nothing is asked again). A required explanation that the LLM did not give can be written in
  `reviewer_note`. Until a proposal is confirmed the defect counts as detectable. A decision is bound to the proposal
  that was reviewed (column `proposal_fingerprint`: the defect and the text of the proposal): it is not applied to
  another defect nor to a new answer. The decisions stay in the file from run to run; the file found at each run is
  kept as `output/llm_review.previous.csv` when the tool rewrites it.
- A label that contradicts the results or the defect is discarded: an undetectable label on a detected or unknown
  defect, a reason about opens on a short (and the reverse), `OPEN_ONE_OF_N_PARALLEL` on the open of a whole instance
  (`open_scope: "instance"`). The reason is in `label_note` of `output/defect_coverage_details.json`.
- `--restart` leaves `output/llm_triage/`, `output/llm_review.csv` and `output/llm_review.previous.csv` as they are and
  prints what they contain. After a restart: check the labels of an engineer against the new
  `defect_universe_details.json`; answers of the LLM that carry a `defect_fingerprint` are ignored by the tool when
  their defect or its status changed; review decisions apply only to proposals with the same fingerprint.
