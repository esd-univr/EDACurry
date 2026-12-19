# PHY DUT (defect universe only)

The analog part of the physical-layer transceiver of Infineon adsbenchmark (added in release 4.0). The DUT is
hierarchical (cell `phy_ana_top`, instance `xana`, 8772 subcircuit instances and about 35,600 devices below it); the
manifest sets `dut_instance`, and the tool gives every instance its own copy of its subcircuit before enumerating
defects.

This workspace is meant for the defect universe only (parsing takes several minutes):

```bash
python3 edacurry2427.py -dut phy -m workspace/phy/manifest_phy.json --universe-only
```

Command-line options, manifest keys, output files, stored results (resume, restart), triage labels and the review of LLM proposals are described once for all workspaces in the "Usage" section of
[`../bandgap/README.md`](../bandgap/README.md#usage).

Stimuli and checkers of the testbench are Verilog-A modules (state machines, PRBS checker, deserializer, PLL model)
that ngspice cannot run, so this workspace has no simulation entry point.

## Provenance

These sources are **not original work of the EDACurry project**. They are derived from the
[adsbenchmark](https://github.com/Infineon/adsbenchmark) project by Infineon Technologies AG.

| | |
|---|---|
| Upstream repository | <https://github.com/Infineon/adsbenchmark> |
| Upstream path | `PHY/src/phy_tb.hsp` |
| Upstream commit | `d1f5c9b` (2022-06-24) |
| Upstream license | MIT (see [LICENSE](LICENSE)) |

## Local modifications

| File | Change | Reason |
|---|---|---|
| `tb_phy.hsp` | `phy_tb.hsp` without its seven `.hdl` lines | Verilog-A modules; the EDACurry parser stops at `.hdl` |
