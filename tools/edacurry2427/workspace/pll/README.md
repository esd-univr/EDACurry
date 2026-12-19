# PLL DUT (defect universe only)

The phase-locked loop of Infineon adsbenchmark. The DUT is hierarchical (cell `pll`, instance `XDUT`, 589 subcircuit
instances below it); the manifest sets `dut_instance`, and the tool gives every instance its own copy of its
subcircuit before enumerating defects.

This workspace is meant for the defect universe only:

```bash
python3 edacurry2427.py -dut pll -m workspace/pll/manifest_pll.json --universe-only
```

Command-line options, manifest keys, output files, stored results (resume, restart), triage labels and the review of LLM proposals are described once for all workspaces in the "Usage" section of
[`../bandgap/README.md`](../bandgap/README.md#usage).

A fault-simulation campaign would need an ngspice equivalent of the Verilog-A stimulus and checker `pll_stim`
(`src/checker/pll_checker.va` upstream). Unlike the LDO checker, its sequence is not fixed: it polls the lock signal
every 100 ns and the next measurements and states start from the instant of lock, so an equivalent testbench must
react to the circuit. Moreover, a single transient (VCO up to about 460 MHz, 48.5 µs of sequence) takes hours under
ngspice.

## Provenance

These sources are **not original work of the EDACurry project**. They are derived from the
[adsbenchmark](https://github.com/Infineon/adsbenchmark) project by Infineon Technologies AG.

| | |
|---|---|
| Upstream repository | <https://github.com/Infineon/adsbenchmark> |
| Upstream path | `PLL/src/tb_pll.hsp` |
| Upstream commit | `d1f5c9b` (2022-06-24; netlist release 2.1 of 2022-03-08) |
| Upstream license | MIT (see [LICENSE](LICENSE)) |

`tb_pll.hsp` is unchanged (line endings only). Note that the reference defect lists in `PLL/ref/` upstream (released
in December 2021) describe netlist release 2.0 (commit `d11bf56`); release 2.1 removed and renamed some devices.
