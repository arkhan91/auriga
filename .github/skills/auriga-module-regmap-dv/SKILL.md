---
name: auriga-module-regmap-dv
description: [Module-level] Design and verify one register-mapped Auriga block using JSON as the source of truth across RTL decoding, Verilator UVM tests, software headers, and module documentation.
---

# auriga-module-regmap-dv

## Scope

Use this skill for a module with memory-mapped registers, especially TileLink,
APB, or SPI-register wrappers that participate as one device in a larger SoC.
The module is still isolated from SoC interconnect arbitration and address-map
integration.

## Register source of truth

Before changing RTL:

1. Inspect the module JSON register map.
2. Resolve or add each register's name, offset, width, access, reset value,
   byte mask, and bitfields.
3. Define read-only, write-only, write-one-to-clear, self-clearing, and
   side-effecting behavior explicitly.
4. Generate or update the software header and RTL constants consistently.
5. Do not leave the DUT, UVM, or documentation using independent offsets.

## RTL workflow

- Separate bus/device adaptation from register decode and datapath.
- Decode aligned and masked accesses according to the bus protocol.
- Define partial-write behavior exactly.
- Return denied or error responses for unsupported opcode, offset, size,
  alignment, access type, and mask.
- Keep readback values and reset state aligned with the JSON map.
- Hold valid response channels stable until their ready handshake.
- Record all register write side effects and whether software writes are stored.

## UVM workflow

Build focused register tests for:

- Reset values and read-only fields.
- Every register offset.
- Every access type.
- Supported and unsupported masks.
- Reserved/unknown fields.
- Partial writes and zero-length or malformed requests.
- Side effects such as start, clear, interrupt acknowledgement, and mode changes.
- Back-to-back register accesses while the block is busy.

Keep protocol transaction fields separate from raw pins:

```text
transaction: address, opcode, size, mask, data, response
interface:   clock, reset, bus/device channel, pins
driver:      schedules handshakes and request timing
monitor:     passively samples request and response transactions
scoreboard:  independently computes expected register/datapath behavior
```

Clone queued transactions. Verify the scoreboard detects an intentional
mismatch before scaling to SoC verification.

## Documentation

The module README/specification must list:

- Interface and clock/reset contract.
- Address-relative register offsets and bitfields.
- Reset values and access types.
- Request acceptance and denied-access behavior.
- Interrupt, status, and side-effect semantics.
- Exact module-level test command and verified scope.

## Gotchas

- Do not let generated headers silently diverge from JSON.
- Do not infer W1C or reserved-field behavior that is not encoded in data.
- Do not put global SoC windows, external master arbitration, or wrapper
  instances inside the module verification plan.
- Do not claim register coverage if only reset values and smoke accesses run.
