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

```sh
python3 edacurry2427.py -dut bandgap -i top.hsp -m workspace/bandgap/manifest_bandgap.json -t <timeout_s>
python3 edacurry2427.py -dut bandgap -m workspace/bandgap/manifest_bandgap.json --universe-only
```

When the simulation results of a campaign are already in `simulation_results/`, the first command only repeats the
analysis and rewrites the reports in `output/`. Add `--no-llm` to do so without the LLM, whatever the manifest says.

### Optional manifest keys for the analysis and the Defect Coverage Summary

These keys apply to every workspace. Clause numbers refer to IEEE Std 2427-2025.

| Key | Value | Use |
|---|---|---|
| `test_description` | text | description of the tests, printed with the tested variables and their limits (Recommendation 3.7d); without it the Summary lists 3.7d as not exercised |
| `simulator_accuracy` | text | simulator options used and how they compare with those of design verification (Recommendation 3.3l); without it the Summary lists 3.3l as not exercised |
| `unused_circuitry` | list of `{"name": ..., "rationale": ...}` | unused circuitry stated in the Summary (Rule 3.7b); without it the Summary says that none is declared |
| `known_limitations` | list of texts | printed in the Summary under "Known limitations" |
| `llm_triage` | `true` / `false` (default `true`) | ask the LLM about undetected and unknown defects; `github_token` is needed only when the LLM is really used |
| `accept_unreviewed_llm_classification` | `true` / `false` (default `false`) | apply the classifications proposed by the LLM without the review described below; the Summary then says so, with their number |

### Undetectable defects: labels and review

A defect leaves the detectable defect coverage only with a potentially or structurally undetectable label that carries
a reason of Rule 3.4d or Rule 3.4e. The files `output/llm_triage/triage@<defect id>.json` carry these labels:

- A file written by an engineer is applied as it is. It needs `category` (`potentially_undetectable` or
  `structurally_undetectable`), `reason_code` and, for the reasons marked with *, `category_explanation`:
  - potentially undetectable: `OPEN_ONE_OF_N_PARALLEL`, `SHORT_ONE_OF_N_SERIES`, `TEST_ACCESS`*, `YIELD_REDUNDANCY`,
    `OTHER`*;
  - structurally undetectable: `YIELD_REDUNDANCY`, `OPEN_UNUSED_OUTPUT`, `SHORT_RESISTOR_INPUT_TO_RAIL`,
    `SHORT_SAME_VOLTAGE_NODES`, `DISALLOWED_STIMULUS`*, `OTHER`*.

  Labels without `reason_code` whose `technical_reason` starts with `Rule 3.4e:` or `Rule 3.4d:` followed by the reason
  in words keep working. `"source": "engineer"` is optional. A label is matched to its defect by the id; add
  `"instance_name"` (the element as named in `defect_coverage_details.json`, or its hierarchical name) to have the
  tool ignore the label if that id later belongs to another element.
- A file written by the LLM (`"source": "llm"`) is a proposal. The tool lists the proposals in `output/llm_review.csv`;
  write `confirmed` or `rejected` in the `review_status` column, your name in `reviewer`, and run the tool again. A
  required explanation that the LLM did not give can be written in `reviewer_note`. Until a proposal is confirmed the
  defect counts as detectable. The decisions stay in the file from run to run; the file found at each run is kept as
  `output/llm_review.previous.csv` when the tool rewrites it.
- A label that contradicts the results (for example an undetectable label on a detected defect) is discarded; the reason
  is in `label_note` of `output/defect_coverage_details.json`.

The detection status and, for an unknown status, its cause (`unknown_cause`: simulator, computer or test) are decided by
the tool from the simulation results and are never changed by a label.
