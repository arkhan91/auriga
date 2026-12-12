---
name: auriga-module-bringup
description: [Module-level] Coordinate one Auriga hardware block from source contract through RTL, register definition, focused verification, and documentation before SoC integration.
---

# auriga-module-bringup

## Scope

Use this skill as the module-level lifecycle entry point. It owns the sequence
for bringing up one isolated hardware block, from interface and reset contract
through implementation, focused verification, and source-adjacent documentation.

Use this skill instead of a SoC skill when the deliverable can be designed,
simulated, and reviewed independently of wrappers and global address maps.

## Work in this order

1. **Define the module boundary**
   - Name the DUT and its one primary responsibility.
   - Inspect existing RTL, adjacent interfaces, register definitions, tests,
     and module documentation.
   - Record every clock/reset domain and external pin or bus interface.
   - List exact signal widths, polarities, reset values, and timing assumptions.

2. **Create the implementation contract**
   - State request/response behavior and legal state transitions.
   - Define reset and idle behavior.
   - Define busy, done, error, interrupt, and back-to-back behavior.
   - Separate register decode, control, datapath, and interface adaptation.
   - For register blocks, create or update the module JSON map before RTL.

3. **Implement the smallest coherent RTL**
   - Use the repository's SystemVerilog conventions.
   - Keep combinational blocks fully assigned.
   - Initialize required state deterministically.
   - Make protocol handshakes, response ordering, and error behavior explicit.
   - Do not add SoC address windows or unrelated top-level glue at this stage.

4. **Build focused verification**
   - Start with reset and idle behavior.
   - Test normal operation and relevant busy/back-to-back sequences.
   - Test malformed requests and every error or denied condition.
   - Test register reset, access, write masks, and side effects.
   - Test interrupt, status, and parameter boundaries.

5. **Synchronize deliverables**
   - Update the module README/specification.
   - Synchronize RTL, JSON, generated headers, tests, and documentation.
   - Record the exact test command and verified scope.
   - Mark timing, CDC, electrical, or corner-case items as open where untested.

## Completion criteria

Before declaring module bring-up complete:

- [ ] The module boundary and clock/reset contract are explicit.
- [ ] RTL is synthesizable and uses repository conventions.
- [ ] Protocol and register behavior match the source data.
- [ ] Focused tests pass with the repository's existing runner.
- [ ] Module documentation describes only verified behavior.
- [ ] Known limitations are separated from future proposals.
- [ ] No wrapper, interconnect, or unrelated subsystem change is required.

## Skill routing

- Use `auriga-rtl-design` for RTL structure and synthesizable coding details.
- Use `auriga-module-regmap-dv` for a JSON-register-mapped bus module.
- Use `auriga-module-dv` for a generic module-level UVM environment.
- Use `auriga-docs` for detailed documentation formatting.

## Gotchas

- Do not pull a whole SoC into a module bring-up test.
- Do not treat a JSON proposal or stale note as implemented RTL.
- Do not claim timing, voltage, CDC, or compliance closure without evidence.
- Do not define address windows or host/devices in a DUT that has no
  interconnect responsibility.
