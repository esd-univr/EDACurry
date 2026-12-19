# SARADC DUT (defect universe only)

The 11-bit successive-approximation ADC of Infineon adsbenchmark (analog part). The DUT is hierarchical (cell
`saradc_11b_top`, instance `xdut`, 1202 subcircuit instances below it); the manifest sets `dut_instance`, and the
tool gives every instance its own copy of its subcircuit before enumerating defects.

This workspace is meant for the defect universe only:

```bash
python3 edacurry2427.py -dut saradc -m workspace/saradc/manifest_saradc.json --universe-only
```

Command-line options, manifest keys, output files, stored results (resume, restart), triage labels and the review of LLM proposals are described once for all workspaces in the "Usage" section of
[`../bandgap/README.md`](../bandgap/README.md#usage).

The digital controller of the converter is written in SystemVerilog (`src/digital/` upstream) and is an empty
subcircuit (`saradc_11b_dig_top`) in the netlist; stimuli and checkers are Verilog-A modules. A fault-simulation
campaign would need a mixed-signal co-simulation that ngspice alone does not provide.

## Provenance

These sources are **not original work of the EDACurry project**. They are derived from the
[adsbenchmark](https://github.com/Infineon/adsbenchmark) project by Infineon Technologies AG.

| | |
|---|---|
| Upstream repository | <https://github.com/Infineon/adsbenchmark> |
| Upstream path | `SARADC/src/tb_saradc_ramp.hsp`, `SARADC/src/saradc.hsp` |
| Upstream commit | `d1f5c9b` (2022-06-24) |
| Upstream license | MIT (see [LICENSE](LICENSE)) |

## Local modifications

| File | Change | Reason |
|---|---|---|
| `tb_saradc.hsp` | `tb_saradc_ramp.hsp` with the included `saradc.hsp` inlined | the EDACurry parser does not follow `.inc` |
