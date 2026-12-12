---
name: auriga-docs
description: Write source-backed Auriga documentation for module blocks or SoC integration, keeping interfaces, register maps, clock/reset behavior, verification, and implementation status accurate and separate.
---

# auriga-docs

## Scope

Use this skill for hardware documentation. Identify the document target before
writing:

- **Module scope:** block purpose, ports, local registers, local state,
  datapath, reset, protocol, and module-level tests.
- **SoC scope:** top composition, host/device ordering, global address map,
  cross-domain reset/clock behavior, wrapper/pads, firmware boot, and system
  verification.

Do not mix a module proposal or future enhancement into verified module
behavior. Do not mix ASIC/PDK or package constraints into RTL unless a
constraint source supports them.

## Required sources

Inspect sources before documenting:

- Current RTL and interface typedefs.
- JSON register maps or generated headers.
- Source-adjacent README/specification.
- Testbench and Make targets.
- Address-map and wrapper instantiation code.
- Implementation constraints only for implementation-specific sections.

## Module documentation structure

1. Purpose and implementation status.
2. Clock/reset contract.
3. Port or bus interface table.
4. Register table, if applicable.
5. Theory of operation and state behavior.
6. Timing, interrupts, and error/denied behavior.
7. Focused verification command and verified cases.
8. Known limitations and unverified assumptions.

## SoC documentation structure

1. SoC/wrapper boundary and responsibility.
2. Host and device inventory.
3. Address map and decoding rules.
4. Clock and reset topology.
5. Interrupt/error and DMA/cache policy.
6. Wrapper/pin/pad integration, if applicable.
7. Boot/firmware/SoC verification commands.
8. Limits and implementation signoff status.

## Accuracy rules

- Use exact signal names, widths, offsets, reset values, and units.
- Link to source RTL rather than copying a stale module description.
- Mark status as implemented, planned, historical, or unverified.
- Report command results exactly; do not infer pass/fail from a build.
- Separate simulation, lint, synthesis, timing, and silicon qualification.
- Keep module and SoC address/reset semantics in separate tables.

## Gotchas

- Do not call implementation complete or production-ready from documentation
  alone.
- Do not invent voltage, frequency, area, leakage, or coverage results.
- Do not place generated artifacts in an authoritative source section.
- Do not duplicate authoritative register maps across pages without linking or
  synchronization.
