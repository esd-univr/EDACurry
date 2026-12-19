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

## Net-tie resistors

The netlist contains 78 resistors of 1 µΩ that only join two nets (`R='1u'` inside the logic cells). The tool gives
them defects like any other resistor, because it does not take small passive elements as parasitics: Recommendation
3.1o of IEEE Std 2427-2025 is listed as not exercised in the Defect Coverage Summary. In the defect universe they
count for 78 shorts, 78 opens and 156 parametric defects. With the resistor weights of the tool (short: 800 Ω / R)
each of these shorts weighs 8·10⁸, so the 78 of them would carry almost all the short weight of the circuit. A
fault-simulation campaign on this circuit should not count them: the manifest key `excluded_target` records the
elements it names as `No_2427_defect` with their rationale (Rule 3.1f).
