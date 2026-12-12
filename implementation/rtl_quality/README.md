# RTL lint and CDC/RDC

## Verible lint

Verible provides SystemVerilog parsing and style linting. It is separate from
the Verilator/Slang elaboration and synthesis checks in the ASIC flow, and it
does not perform clock-domain crossing (CDC) or reset-domain crossing (RDC)
analysis.

Install a Verible binary from the
[official releases](https://github.com/chipsalliance/verible/releases) that
matches the host where the checks will run. WSL2/Ubuntu is recommended to match
the project's existing Make-based ASIC workflow. Add the directory containing
`verible-verilog-lint` to `PATH`, then verify the installation:

```sh
verible-verilog-lint --version
```

From the repository root, validate the source list and run the linter:

```sh
make -C implementation/rtl_quality check-sources
make -C implementation/rtl_quality lint
```

`make -C implementation/rtl_quality all` runs the source-list check and the
Slang elaboration/synthesis checks below; it does not require Verible. Run
`lint` explicitly when Verible is installed and you also want style checks.

If Verible is not on `PATH`, pass its executable path:

```sh
make -C implementation/rtl_quality lint \
  VERIBLE=/path/to/verible-verilog-lint
```

The lint target uses the ordered `VERILOG_FILES` list from
[`../asic/config.json`](../asic/config.json), so it checks the actual
`auriga_asic_wrapper` implementation sources, not testbenches or unrelated RTL. The list is
generated from [`../asic/auriga_asic.f`](../asic/auriga_asic.f).
Verible's default lint rule set is used with `--lint_fatal` and `--parse_fatal`;
reported violations fail the target. Fix findings or add narrowly scoped,
documented waivers after reviewing them. Keep the Verible release version
consistent across developers and CI because lint rules can change between
releases.

The initial run with Verible `v0.0-4298-g085eef05` parsed all 31 sources but
reported 174 existing style violations: parameter naming, trailing spaces,
line length, missing `default` cases, EOF newlines, unpacked array ordering,
and explicit function lifetime. The lint target therefore currently exits
nonzero until those findings are addressed or narrowly waived; it does not
silently treat the existing baseline as clean.

## Slang elaboration and synthesis checks

Run the same Slang frontend used by Auriga's ASIC implementation:

```sh
make -C implementation/rtl_quality slang-check
```

This delegates to the ASIC `synth` target, which uses `USE_SLANG=true`, the
ordered `VERILOG_FILES` list, and the configured ASIC top, then runs the
Yosys unmapped-cell and synthesis-consistency checks. It is an elaboration and
synthesis check—not a style linter, simulation, CDC/RDC analysis, or physical
signoff. The run is stored under
`implementation/asic/runs/auriga-slang-check/`; use a different
`RUN_TAG` when invoking the ASIC target directly to keep independent reports.

## CDC and RDC analysis

Verible is not a CDC/RDC tool. Its linter does not prove that clock crossings
are synchronized, that data handshakes are safe, or that reset assertion and
deassertion are safe. The asynchronous clock groups in
[`../asic/constraints/auriga.sdc`](../asic/constraints/auriga.sdc) only inform
static timing analysis; they do not verify CDC behavior.

Auriga's SoC top has the `clk_i` system clock and `jtag_tck_i` JTAG clock.
JTAG debug logic crosses between those domains; resets include the system
`arst_ni` and JTAG `jtag_trst_ni` inputs. These are starting points for a
CDC/RDC review, not a complete crossing inventory or evidence of signoff.

For signoff-quality static analysis, use a CDC/RDC-capable tool available to
your organization (for example, Synopsys SpyGlass or Siemens Questa CDC, with
RDC analysis enabled where supported) and configure the actual design top,
clock definitions, reset definitions, waivers, and recognized
synchronizer/FIFO structures. Review every reported crossing and reset path;
do not blanket-waive paths just because the SDC marks clocks asynchronous.
Capture the tool version, constraints, waiver rationale, and reports with the
implementation run.

Before that analysis is available, a manual CDC/RDC review can inventory each
clock and reset domain, trace crossings in both directions, check synchronizer
stages and multi-bit transfer protocols, and review asynchronous reset
assertion/deassertion for each destination domain. This is useful preparation,
but is not a substitute for CDC/RDC analysis and signoff. The repository does
not yet contain CDC/RDC constraints, waivers, or validated reports.
