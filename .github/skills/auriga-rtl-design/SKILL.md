---
name: auriga-rtl-design
description: [Module-level] Design synthesizable SystemVerilog RTL for Auriga core, peripheral, register, datapath, and bus-device blocks while keeping timing, reset, widths, and interfaces explicit.
---

# auriga-rtl-design

## Scope

Use this skill for isolated RTL implementation or review. Its primary unit is
one module or a small hierarchy owned by one hardware block. Use an SoC-level
skill instead for top-level composition, address windows, cross-block resets,
master/device routing, wrapper pin muxing, or implementation system topology.

## Required workflow

### 1. Define the module contract

Before editing, inspect existing RTL, bus packages, register maps, testbenches,
and source-adjacent specifications.

Record:

| Item | Required answer |
| --- | --- |
| Clock(s) | Names, domains, and assumptions |
| Reset(s) | Polarity, assertion, deassertion, and synchronization |
| Ports | Direction, exact width, type, and timing |
| Protocol | Handshake, request retention, response, and errors |
| State | Reset state, idle state, legal transitions |
| Registers | Offset, width, access, reset, masks, and side effects |
| Outputs | Registered or combinational timing and disable value |

Do not infer a protocol or width that the repository does not specify.

### 2. Separate the RTL

Prefer:

```text
module
├── interface/bus adaptation
├── register or configuration decode
├── sequential control state
├── datapath/arithmetic/shift logic
└── status/output assembly
```

Use explicit `logic` widths, `always_ff` for sequential state, and `always_comb`
for combinational logic. Assign every combinational output a default.

Parameters should represent meaningful implementation variants. Avoid hiding
unrelated SoC policy in module parameters.

### 3. Make timing and protocol explicit

- Capture request fields only on a valid/ready handshake.
- Hold ready-valid response data stable until accepted.
- Preserve transaction source/size in protocol responses.
- Deny unsupported operation, offset, size, alignment, mask, or access.
- Define behavior in idle, busy, disabled, and error states.
- Define reset and back-to-back behavior.
- Keep external pins and clock domains named and documented.
- Never combinationally gate a clock.
- Do not introduce CDC logic without documenting source and destination domains.

### 4. Implement defensive SystemVerilog

```systemverilog
always_comb begin
    next_state = state_q;
    next_output = reset_output_value;

    unique case (state_q)
        IDLE: begin
            // Define idle behavior.
        end
        ACTIVE: begin
            // Define active behavior.
        end
        default: begin
            next_state = IDLE;
        end
    endcase
end

always_ff @(posedge clk_i or negedge arst_ni) begin
    if (!arst_ni)
        state_q <= IDLE;
    else
        state_q <= next_state;
end
```

Avoid partial reset state, inferred latches, implicit widths, side-effecting
combinational register writes, and undetermined X-dependent behavior.

## Module verification surface

Every change should identify:

- Reset and idle behavior.
- Normal operation.
- Busy/back-to-back behavior.
- Denied or malformed inputs.
- Status and interrupt side effects.
- Register reset/access/mask behavior.
- Parameter variants.
- Relevant clock/reset behavior.

Use the module's existing test target. Do not invent a top-level command when
the module has a dedicated Makefile or README.

## Review checklist

- [ ] Port widths and protocol handshakes are explicit.
- [ ] Reset and idle states are deterministic.
- [ ] Every combinational output has a default.
- [ ] No latches or width surprises are introduced.
- [ ] Register/decode behavior matches JSON and documentation.
- [ ] Unsupported requests have defined results.
- [ ] Busy and back-to-back behavior are implemented and tested.
- [ ] CDC, clock gating, and voltage assumptions are explicit.
- [ ] Module documentation and focused tests are synchronized.

## Gotchas

- Do not duplicate reference protocol behavior inside each combinational block.
- Do not add wrapper address policy to a standalone module.
- Do not describe an RTL block as compliant or production-ready without tests.
- Do not use stale register maps or generated headers.
