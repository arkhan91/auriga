# SPI Controller Specification

## 1. Purpose and implementation status

This document covers both SPI blocks in this directory:

- `spi_master_tlul`: a memory-mapped, byte-oriented SPI master connected to a
  TileLink-UL host interface.
- `spi_slave`: an externally clocked SPI slave with a small transmit shifter.

The register map and software-facing API apply to the master only. The slave
has no register bus. This specification describes behavior present in
`rtl/spi_master_tlul.sv` and `rtl/spi_slave.sv`; items explicitly labeled
**Future** are proposals, not implemented guarantees.

## 2. Features

### Master (`spi_master_tlul`)

- 8-bit, single-byte, full-duplex transfers using `MOSI`, `MISO`, `SCLK`, and
  active-low `SS`.
- TileLink-UL memory-mapped programming interface.
- Programmable 16-bit baud divider, reset default 16.
- Busy and sticky completion status, plus completion interrupt enable.
- One transfer at a time; no FIFO or queuing.
- Current serial timing is fixed to clock idle-low and MSB-first; there are no
  implemented CPOL/CPHA or bit-order controls.

### Slave (`spi_slave`)

- 8-bit transmit data load and MSB-first shifting.
- `cpol`/`cpha` select the edge used to clock the transmit shifter according
  to the mux table below.
- Active-low chip select and high-impedance MOSI while deselected.
- Receive and system-clock control ports are declared but not implemented.

## 3. Theory of operation

### 3.1 Master transfer

The master accepts a start command when it is idle. It lowers `SS`, initializes
`SCLK` low, presents the transmit MSB on `MOSI`, clears the receive byte and
starts the baud counter. While busy, the baud counter advances on `clk_i`. Once
it reaches the programmed divider, it clears and toggles `SCLK`.

On each low-to-high SCLK transition, the current `MISO` value is stored into
the corresponding receive bit. On each high-to-low transition, the master
advances the bit index and updates `MOSI` to the next transmit bit. After the
falling edge for bit 7, it deasserts `SS`, clears busy, and sets completion.
Thus all eight bits are transferred MSB-first, with data sampled on rising
edges and changed on falling edges (SPI mode 0 behavior).

The divider comparison is `baud_count_q >= baud_div_q`; since the count starts
at zero and increments before a toggle, a programmed divider value `D` gives
an SCLK half-period of `D + 1` input-clock cycles. The resulting SCLK frequency
is `clk_i / (2 * (D + 1))` while transferring.

### 3.2 Slave transmit

The slave computes `clk_out` from `spi_clk`, `cpol`, and `cpha`, then uses its
rising edge as the clock for the shift register and bit counter. While selected
(`spi_cs == 0`), `load_tx` loads a byte and clears the counter. Subsequent
selected `clk_out` rising edges shift left until the count reaches seven, after
which the state holds. MOSI continuously reflects the current shift-register
MSB while selected; it is `Z` while deselected.

The slave does not sample `spi_miso`, produce a valid receive byte, synchronize
SPI pins to `clk`, or reset its transmit state on chip-select transitions.

## 4. Master register map

All registers are accessed as aligned 32-bit TileLink-UL words. Offsets below
are decoded from `host_i.a.address[7:0]`, so the RTL aliases the same offsets
throughout larger address regions unless the surrounding interconnect prevents
that. A transfer with a non-word size, a nonzero low address alignment, an
unknown offset, corrupt request, or unsupported opcode is denied.

| Offset | Register | Access | Reset | Description |
|---:|---|---|---:|---|
| `0x00` | `CMD` | R/W | N/A | Write data bit 0 as 1 to start when idle. Read returns zero. |
| `0x04` | `TX` | R/W | `0x00` | Transmit byte in bits `[7:0]`; upper bits read as zero. |
| `0x08` | `RX` | R | `0x00` | Last completed/active receive shift result in bits `[7:0]`; writes are denied. |
| `0x0C` | `STATUS` | R | `0x0` | Bit 0 `done`; bit 1 `busy`; upper bits zero. Writes are denied. |
| `0x10` | `CONTROL` | R/W | `0x00` | Bit 0 enables completion IRQ. Other bits are stored but have no defined effect. |
| `0x14` | `BAUD` | R/W | `0x0010` | Divider in bits `[15:0]`; upper bits read as zero. |

### 4.1 Register details

- **CMD (`0x00`)**: a write with `data[0] == 1` starts a transfer if idle.
  A command access while busy is denied. Command writes are not stored. The
  start detector does not check the byte mask for bit 0.
- **TX (`0x04`)**: writing updates the byte only when `mask[0]` is set. The
  shifter reads `tx_data_q` for the initial MOSI bit and again when selecting
  each subsequent bit. Since TX writes are not blocked while busy, changing
  TX during a transfer can alter the unsent portion of that transfer.
- **RX (`0x08`)**: receive bits are written as the transfer runs and the
  register is cleared when a transfer starts. It is not explicitly cleared at
  reset beyond its reset value. Read access is permitted while busy.
- **STATUS (`0x0C`)**: `done` is set when the eighth bit finishes and remains
  set until the next accepted start command or reset. `busy` is asserted from
  start until the final SCLK falling edge.
- **CONTROL (`0x10`)**: writes with `mask[0]` update the entire 8-bit control
  register from `data[7:0]`. Only bit 0 is consumed by `IRQ`; bits `[7:1]` are
  retained but unused.
- **BAUD (`0x14`)**: byte masks `[0]` and `[1]` independently update divider
  bits `[7:0]` and `[15:8]`. A divider of zero is allowed and produces an SCLK
  toggle every input clock cycle while busy.

## 5. API and programming model

### 5.1 Master hardware API

`spi_master_tlul` exposes a TileLink-UL device endpoint through `host_i` and
`device_o`, plus `IRQ`, `SCLK`, `MOSI`, `MISO`, and `SS`. Integrators must
connect the TileLink endpoint to a host/address decoder, connect the four SPI
signals to the peripheral, and route the interrupt if needed. The RTL does not
provide a base address; that is assigned by the system interconnect.

TileLink requests must use 32-bit word accesses with offsets aligned to four
bytes. Writes to RX and STATUS, command starts while busy, malformed requests,
and unsupported addresses/opcodes return a denied response.

### 5.2 Master software API sequence

The recommended single-transfer sequence is:

1. Poll `STATUS.busy` until clear.
2. Write the outgoing byte to `TX`.
3. Optionally write `BAUD` to select the SCLK rate.
4. Optionally set `CONTROL.bit0` to enable completion IRQ.
5. Write `CMD.bit0 = 1` to begin the transfer.
6. Wait for `STATUS.done == 1` or for `IRQ` if enabled.
7. Read the received byte from `RX`.

Starting a new transfer clears the previous `done` indication. There is no
separate interrupt-clear register; software clears completion by starting the
next transfer or resetting the block.

## 6. Master interface summary

| Signal | Direction | Description |
|---|---|---|
| `clk_i` | Input | Register/TLUL and transfer engine clock. |
| `arst_ni` | Input | Asynchronous active-low reset. |
| `host_i` / `device_o` | Input / Output | TileLink-UL host/device channel records. |
| `IRQ` | Output | `CONTROL[0] && STATUS.done`. |
| `SCLK` | Output | Serial clock; idle low in current implementation. |
| `MOSI` | Output | MSB-first transmit data. |
| `MISO` | Input | Sampled on SCLK rising edges. |
| `SS` | Output | Active-low slave select; high when idle. |

## 7. Slave interface summary

| Signal | Direction | Width | Description |
|---|---:|---:|---|
| `clk` | Input | 1 | Declared system clock; currently unused. |
| `rst_n` | Input | 1 | **Active-high asynchronous reset** in RTL, despite the suffix. |
| `cen` | Input | 1 | Declared clock enable; currently unused. |
| `sync_rst` | Input | 1 | Declared synchronous reset; currently unused. |
| `tx_data` | Input | 8 | Byte to load into transmit shift register. |
| `load_tx` | Input | 1 | Loads TX and clears bit counter on a selected clock edge. |
| `rx_data` | Output | 8 | Declared but not driven by current RTL. |
| `rx_valid` | Output | 1 | Declared but not driven by current RTL. |
| `cpol`, `cpha` | Input | 1 each | Select slave shifter clock polarity/phase. |
| `spi_clk` | Input | 1 | External SPI serial clock. |
| `spi_cs` | Input | 1 | Active-low select. High pauses state and tri-states MOSI. |
| `spi_miso` | Input | 1 | Declared but not sampled by current RTL. |
| `spi_mosi` | Output | 1 | Shift-register MSB while selected, `Z` otherwise. |

### 7.1 Slave clock selection

The slave sequential logic responds to a rising edge of `clk_out`:

| `cpol` | `cpha` | `clk_out` | `clk_out_inv` |
|---:|---:|---|---|
| 0 | 0 | `spi_clk` | `~spi_clk` |
| 0 | 1 | `~spi_clk` | `spi_clk` |
| 1 | 0 | `~spi_clk` | `spi_clk` |
| 1 | 1 | `spi_clk` | `~spi_clk` |

`clk_out_inv` is calculated but unused. The `clk_out` selection matches the
leading/trailing edge choices for the four conventional SPI modes, but full
mode-correct slave transmit/receive behavior is not implemented.

## 8. Reset behavior

- Master `arst_ni` is asynchronous active-low. It resets TX/control to zero,
  baud divider to 16, SCLK/MOSI low, SS high, busy/done low, and receive state
  to zero.
- Slave `rst_n` is asynchronous active-high. It resets the shift register and
  bit counter to zero. This polarity conflicts with the signal name and its
  comment in RTL and should be treated as an implementation caveat.

## 9. Future considerations (not implemented)

The following would require RTL changes and must not be assumed by software or
integration today:

- Slave-side receive shifter, `rx_valid` pulse/handshake, and defined receive
  byte framing.
- Slave use of `clk`, `cen`, and `sync_rst`, with a documented reset polarity.
- Master CPOL/CPHA, configurable word width/bit order, multiple chip selects,
  FIFO or DMA support, and a distinct interrupt-clear mechanism.
- Explicitly defined semantics for unused `CONTROL` bits and a software header
  with base-address integration constants.

## 10. Source files

- Master: `rtl/spi_master_tlul.sv`
- Slave: `rtl/spi_slave.sv`
