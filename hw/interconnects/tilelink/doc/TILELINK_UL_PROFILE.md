# Auriga TileLink-UL Profile

This document specifies the TileLink-UL subset implemented by Auriga's RTL.
It is an implementation profile, not a replacement for the official TileLink
specification.

For creating a named-port bus wrapper from user-defined master, device, and
address-map JSON, see the [fabric generator guide](GENERATOR.md).

## Scope

The current infrastructure uses a 32-bit data bus, single-beat transfers, a
4-bit source identifier, and one transaction outstanding across the complete
interconnect. It supports `Get`, `PutFullData`, and `PutPartialData`. It does
not implement bursts, atomics, TileLink-C coherence, multiple outstanding
transactions, or privilege/security metadata.

## Channels and types

The packed structs and opcode constants are defined in
[`../rtl/tlul_pkg.sv`](../rtl/tlul_pkg.sv).

| Direction | Signals | Meaning |
| --- | --- | --- |
| A, host to device | `a_valid`, `a` | Request and request fields |
| A, device to host | `a_ready` | Device can accept the request |
| D, device to host | `d_valid`, `d` | Response and response fields |
| D, host to device | `d_ready` | Host can accept the response |

An A request transfers on a rising clock edge where `a_valid && a_ready` are
both asserted. The host must keep `a_valid` and all A fields stable until that
handshake. A device returns exactly one D response for each accepted request.
It must hold `d_valid` and all D fields stable until `d_valid && d_ready`.

The A channel contains `opcode`, `param`, `size`, `source`, `address`, `mask`,
`data`, and `corrupt`. The D channel contains `opcode`, `param`, `size`,
`source`, `sink`, `denied`, `data`, and `corrupt`. Unused reserved fields are
zero in the current implementation.

## Operations and transfer sizes

| Operation | A opcode | Expected D opcode | Use |
| --- | --- | --- | --- |
| `PutFullData` | `3'b000` | `AccessAck` (`3'b000`) | Write all bytes in the transfer |
| `PutPartialData` | `3'b001` | `AccessAck` (`3'b000`) | Write selected byte lanes |
| `Get` | `3'b100` | `AccessAckData` (`3'b001`) | Read data |

`size` is the log2 transfer size in bytes: `2'd0` for one byte, `2'd1` for two
bytes, and `2'd2` for four bytes. The four-bit `mask` identifies byte lanes.
The data and mask lane alignment must follow the addressed byte within the
32-bit word. Register devices in this design generally accept aligned,
32-bit accesses only; device-specific restrictions are documented with each
device.

The response must preserve the request's `size` and `source`. A denied
operation sets `denied`; reads still use `AccessAckData` and writes use
`AccessAck`. The interconnect returns a denied response for an unmapped or
multiply-mapped address.

## Interconnect behavior

`tlul_interconnect` decodes an address against each device's base and mask:

```systemverilog
(address & slave_mask_i[device]) ==
(slave_base_i[device] & slave_mask_i[device])
```

Exactly one matching device is required. Every host decodes its own address, and
every device has its own round-robin arbiter, so a host talking to one device does
not wait for a host talking to another. A host has at most one request in flight
and is stalled until its response has been accepted; a device is not granted again
until its response has been accepted by the owning host. Responses are routed by
ownership, not by the `source` field. A grant that a device has not yet accepted is
held, so the request it sees stays stable. Requests with no match or several
matches are answered by the fabric with a denied response and never reach a
device. Supported parameter ranges are 1-16 hosts and 1-16 devices.

Use disjoint address windows. Conventional power-of-two windows use contiguous
high-order mask bits. A device may have a wider fabric window than its
implemented storage; such devices should deny out-of-range accesses.

## Core bridge behavior

`tlul_core_bridge` exposes independent instruction and data TileLink hosts.
Instruction requests become word-sized `Get` operations. Data reads become
word-sized `Get` operations; writes become `PutFullData` when all four byte
strobes are set and `PutPartialData` otherwise. Addresses are aligned down to
the containing 32-bit word and the data write strobes become the A-channel
mask. The bridge uses source 0 for instruction and source 1 for data.

The bridge presents a core-side grant/valid response after the corresponding
TileLink D response is received. Denied responses are exposed through the
instruction or data error output.

## Adding a device

1. Accept an A request only when the device can store and process it.
2. Capture request fields on `a_valid && a_ready`.
3. Perform the supported operation or mark it denied.
4. Return one response with matching `size` and `source`.
5. Hold the D response stable until `d_valid && d_ready`.
6. Connect the device's base and mask in the same array slot as its fabric
   device port.

For the integrated SoC's host/device ordering, address map, interrupts and
cache limitations, see the [SoC architecture](../../../../doc/SOC_ARCHITECTURE.md)
and the [TileLink SoC guide](../../../../doc/TILELINK_SOC_GUIDE.md). Registers
behind a TileLink device can use `tlul_reg_adapter`, which checks the profile
(opcode, size, alignment, mask, corrupt) and answers rejected accesses with
`denied` and zero data.
