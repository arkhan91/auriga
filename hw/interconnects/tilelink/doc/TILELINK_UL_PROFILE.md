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

### Master/slave communication waveforms

In these diagrams, **master** means the TileLink host and **slave** means the
selected TileLink device. Transfers occur on a rising edge where `valid` and
`ready` are both asserted. These are implementation waveforms for the
single-beat profile, not burst timing.

#### Normal read

![TileLink Get and AccessAckData](figures/tlul_get.svg)

The master keeps the request valid until A handshakes. The slave later returns
one `AccessAckData`, preserving `size` and `source`.

*Source: [`wavedrom/tlul_get.json`](wavedrom/tlul_get.json).*

#### Full and partial writes

![TileLink full and partial writes](figures/tlul_puts.svg)

Both `PutFullData` and `PutPartialData` return `AccessAck`. The mask for a full
word is `1111`; a partial write names only the implemented byte lanes.

*Source: [`wavedrom/tlul_puts.json`](wavedrom/tlul_puts.json).*

#### A-channel wait state

![TileLink A-channel wait state](figures/tlul_a_wait.svg)

If the selected slave cannot accept a request, the grant is held and the
master must keep `a_valid` and every A field stable.

*Source: [`wavedrom/tlul_a_wait.json`](wavedrom/tlul_a_wait.json).*

#### D-channel backpressure

![TileLink D-channel backpressure](figures/tlul_d_wait.svg)

The slave holds D and all response fields stable while `d_ready` is low. The
interconnect keeps that device busy until the owning master accepts the
response.

*Source: [`wavedrom/tlul_d_wait.json`](wavedrom/tlul_d_wait.json).*

#### Two masters contend for one slave

![TileLink round-robin contention](figures/tlul_contention.svg)

The selected slave serves one master at a time. The losing master keeps its A
request stable; after the current D handshake, the next round-robin grant is
issued.

*Source: [`wavedrom/tlul_contention.json`](wavedrom/tlul_contention.json).*

#### Two master/slave pairs run in parallel

![Parallel TileLink transfers](figures/tlul_parallel.svg)

Different masters can transfer to different slaves concurrently because each
device has an independent arbiter and busy state.

*Source: [`wavedrom/tlul_parallel.json`](wavedrom/tlul_parallel.json).*

#### Denied fabric response

![Denied TileLink response](figures/tlul_denied.svg)

An address with no match or multiple matches receives a fabric-generated
`denied` response. No slave port sees the A request. Reads use
`AccessAckData` and writes use `AccessAck`.

*Source: [`wavedrom/tlul_denied.json`](wavedrom/tlul_denied.json).*

#### Slave-generated denied response

![TileLink slave denied response](figures/tlul_slave_denied.svg)

A mapped slave can accept an A request and then reject it for reasons such as a
corrupt operation, unsupported opcode/size/mask, misalignment or an address
inside the fabric window but outside the implemented storage. The slave must
not perform the requested side effect and returns `denied = 1`.

*Source: [`wavedrom/tlul_slave_denied.json`](wavedrom/tlul_slave_denied.json).*

#### Core reset/flush during an in-flight request

![TileLink bridge flush](figures/tlul_flush.svg)

A core-only reset does not reset the fabric. The bridge continues accepting the
eventual D response, then drops it because the request belonged to the old core
state. It does not present `inst_valid` or `data_grant` to the reset core.

*Source: [`wavedrom/tlul_flush.json`](wavedrom/tlul_flush.json).*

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

### Crossbar data flow

![Auriga TileLink-UL crossbar](figures/tlul_crossbar.svg)

Each host is decoded independently. A matching target feeds the corresponding
device arbiter; a device owns at most one request and routes its response to the
owning host. Hosts targeting different devices can transfer in parallel. No
match or multiple matches select the denied-response path.

The editable Draw.io source is
[`figures/tlul_crossbar.drawio`](figures/tlul_crossbar.drawio). It can be opened
in diagrams.net or the draw.io desktop app. The SVG is the rendered figure shown
above.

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
