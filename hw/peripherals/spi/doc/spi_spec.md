# SPI Controller Specification

## 1. Purpose and implementation status

`spi_engine` is the source implementation for both roles. Its
`MASTER_MODE` parameter selects:

- `MASTER_MODE=1`: TileLink-controlled, active-low `SS`, master clock/data
  outputs, and `MISO` input.
- `MASTER_MODE=0`: externally clocked/slave-selected, synchronous slave data
  receive/transmit, and TileLink register access.

The SoC instantiates `spi_engine` directly in master mode. Slave mode uses the
same module and register interface with `MASTER_MODE=0`.

## 2. Features

### Master mode (`MASTER_MODE=1`)

- 8-bit, single-byte, full-duplex transfers using `MOSI`, `MISO`, `SCLK`, and
  active-low `SS`.
- TileLink-UL memory-mapped programming interface.
- Programmable 16-bit baud divider, reset default 16.
- Busy and sticky completion status, plus completion interrupt enable.
- One transfer at a time; no FIFO or queuing.
- 8-bit MSB-first transfers support CPOL/CPHA values 0-3 through `CONTROL`.

### Slave mode (`MASTER_MODE=0`)

- 8-bit full-duplex transmit/receive shifting.
- `CONTROL[3:4]` select CPOL/CPHA in unified slave mode.
- Active-low `SLV_CS_N_I`; `SLV_MISO_O` is high impedance when deselected.
- `TX` loads the transmit byte and `RX` provides the last received byte.
- `STATUS` reports selected state and received-byte valid state.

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

### 3.2 Slave transfer

The unified slave synchronizes `SLV_SCLK_I`, `SLV_CS_N_I`, and
`SLV_MOSI_I` into `clk_i`. On chip-select assertion it loads `TX`, clears the
receive shift and bit count, and clears receive valid. For CPHA=0 it samples
MOSI on the leading clock edge and updates MISO on the trailing edge. For
CPHA=1 it updates MISO on the leading edge and samples MOSI on the trailing
edge.

After the eighth clock edge completes the frame, `STATUS.rx_valid` is set and
`RX` contains the received byte. A later chip-select assertion clears the
valid indication and prepares the next frame.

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
| `0x10` | `CONTROL` | R/W | `0x00` | Bit 0 enables completion IRQ; bits 3/4 select CPOL/CPHA. |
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
- **CONTROL (`0x10`)**: bit 0 enables completion IRQ. In unified master/slave
  mode, bit 3 selects CPOL and bit 4 selects CPHA. Reserved bits are retained
  only for data visibility and have no external effect.
- **BAUD (`0x14`)**: byte masks `[0]` and `[1]` independently update divider
  bits `[7:0]` and `[15:8]`. A divider of zero is allowed and produces an SCLK
  toggle every input clock cycle while busy.

## 5. API and programming model

### 5.1 Master hardware API

`spi_engine` in master mode exposes a TileLink-UL device endpoint through `host_i` and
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
| `clk_i` | Input | 1 | Unified slave register and synchronization clock. |
| `arst_ni` | Input | 1 | Active-low asynchronous reset. |
| `SLV_SCLK_I` | Input | 1 | External SPI serial clock. |
| `SLV_CS_N_I` | Input | 1 | Active-low chip select. |
| `SLV_MOSI_I` | Input | 1 | Slave receive data from the external master. |
| `SLV_MISO_O` | Output | 1 | Shift-register MSB while selected; `Z` when deselected. |
| `host_i` / `device_o` | Input / Output | TL-UL | Slave register access. |

### 7.1 Slave clock selection

CPOL and CPHA are stored in `CONTROL[3:4]`. CPOL 0 leaves idle low and CPOL 1
leaves idle high. CPHA 0 samples MOSI on the leading edge and changes MISO on
the trailing edge. CPHA 1 changes MISO on the leading edge and samples MOSI on
the trailing edge.

## 8. Reset behavior

- Master `arst_ni` is asynchronous active-low. It resets TX/control to zero,
  baud divider to 16, SCLK/MOSI low, SS high, busy/done low, and receive state
  to zero.
- Unified slave `arst_ni` is asynchronous active-low and resets TX/RX/control,
  baud state, synchronization registers, and transfer valid state.

## 9. Future considerations (not implemented)

The following would require RTL changes and must not be assumed by software or
integration today:

- Configurable word width/bit order, multiple chip selects,
  FIFO or DMA support, and a distinct interrupt-clear mechanism.
- Explicitly defined semantics for unused `CONTROL` bits and a software header
  with base-address integration constants.

## 10. Source files

- Unified master/slave: `rtl/spi.sv`
- Register map: `data/spi_regs.json`
