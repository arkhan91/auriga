# TileLink-UL I2C Controller Specification (`i2c_tlul`)

## 1. Overview

`i2c_tlul` is a single-beat, 32-bit **TileLink-UL (Uncached Lightweight)** I2C master peripheral for the Auriga SoC (`hw/peripherals/i2c/`). It mirrors the register layout, byte-mask semantics, and single-outstanding-transaction D-channel behavior of `spi_engine` and `auriga_tlul_soc`.

- **Bus Interface**: 32-bit TileLink-UL (`tlul_pkg::tl_h2d_t` / `tlul_pkg::tl_d2h_t`)
- **Supported Opcodes**: `TL_A_GET`, `TL_A_PUT_FULL`, `TL_A_PUT_PARTIAL`
- **Access Granularity**: 32-bit word-aligned (`a.size == 2'd2`, `a.address[1:0] == 2'b00`)
- **I2C Modes**: Standard-mode (100 kHz), Fast-mode (400 kHz), and custom baud divider
- **Open-Drain Signalling**: Separate `_o` and `_oe` outputs (`scl_o`, `scl_oe`, `sda_o`, `sda_oe`) plus `_i` inputs (`scl_i`, `sda_i`) for FPGA/ASIC tri-state IO pads without internal `inout` ports

---

## 2. Suggested SoC Address Map Integration

In `auriga_soc.sv`, assign the next 4 KiB peripheral window after `DMA` (`0x4000_5000`) in `hw/auriga/data/auriga_soc.json`, regenerate the address map, and connect the I2C device in the peripheral subsystem:

| Peripheral | Base Address | Address Mask | Window Size |
| :--- | :--- | :--- | :--- |
| GPIO | `0x4000_0000` | `0xFFFF_F000` | 4 KiB |
| Timer | `0x4000_1000` | `0xFFFF_F000` | 4 KiB |
| UART | `0x4000_2000` | `0xFFFF_F000` | 4 KiB |
| SPI Master | `0x4000_3000` | `0xFFFF_F000` | 4 KiB |
| DMA Control | `0x4000_4000` | `0xFFFF_F000` | 4 KiB |
| **I2C Controller** | **`0x4000_5000`** | **`0xFFFF_F000`** | **4 KiB** |

---

## 3. Register Map (32-Bit Aligned Offsets)

All offsets are relative to the decoded peripheral base address (`address[7:0]`). Accesses to unmapped offsets, unaligned addresses (`address[1:0] != 2'b00`), non-word sizes (`size != 2'd2`), `corrupt == 1`, or writes to read-only registers return `d.denied = 1'b1`.

| Offset | Name | Access | Reset | Description |
| :--- | :--- | :--- | :--- | :--- |
| `0x00` | `CMD` | WO (reads `0`) | `0x0000_0000` | Command trigger register (denied if `busy == 1`) |
| `0x04` | `TX` | RW | `0x0000_0000` | Transmit byte buffer (`[7:0]`) |
| `0x08` | `RX` | RO | `0x0000_0000` | Received byte buffer (`[7:0]`) |
| `0x0C` | `STATUS` | RO | `0x0000_0000` | Controller flags (`busy`, `done`, `nack_err`, `arb_lost`) |
| `0x10` | `CONTROL` | RW | `0x0000_0000` | Interrupt enable, core enable, and ACK/NACK policy |
| `0x14` | `BAUD` | RW | `0x0000_00F9` | Quarter-SCL clock divider (`[15:0]`) |

### 3.1 `CMD` (`0x00`) — Command Register
Writing a `1` to `CMD[0]` (`START`) starts the requested bus phase when `busy == 0` and `CONTROL[1]` (`EN`) is set. Writing `CMD` while `busy == 1` returns `d.denied = 1'b1`.

| Bit(s) | Field | Access | Description |
| :--- | :--- | :--- | :--- |
| `0` | `EXEC` | WO | `1` = Execute command encoded in bits `[3:1]` |
| `3:1` | `OP` | WO | `3'b001`: START condition<br>`3'b010`: WRITE byte (`TX[7:0]`) + read target ACK<br>`3'b011`: READ byte into `RX[7:0]` + send master ACK/NACK<br>`3'b100`: STOP condition<br>`3'b101`: REPEATED START condition |
| `4` | `RX_NACK` | WO | For `OP = READ`: `0` = drive ACK (`SDA=0`), `1` = drive NACK (`SDA=1`, final byte) |
| `31:5` | — | RO | Reserved, reads as `0` |

### 3.2 `TX` (`0x04`) — Transmit Data Register

| Bit(s) | Field | Access | Description |
| :--- | :--- | :--- | :--- |
| `7:0` | `TX_DATA` | RW | Byte shifted out MSB-first during `OP = WRITE` (e.g., `{addr[6:0], rw_bit}` or payload byte) |
| `31:8` | — | RO | Reserved, reads as `0` |

### 3.3 `RX` (`0x08`) — Receive Data Register

| Bit(s) | Field | Access | Description |
| :--- | :--- | :--- | :--- |
| `7:0` | `RX_DATA` | RO | Byte captured MSB-first during `OP = READ` |
| `31:8` | — | RO | Reserved, reads as `0` |

### 3.4 `STATUS` (`0x0C`) — Status Register

| Bit(s) | Field | Access | Description |
| :--- | :--- | :--- | :--- |
| `0` | `DONE` | RO | `1` when the last command completed (cleared automatically when a new `CMD` starts) |
| `1` | `BUSY` | RO | `1` while an I2C START, byte transfer, or STOP sequence is active |
| `2` | `NACK` | RO | `1` if the target failed to pull `SDA` low during the 9th ACK clock of `OP = WRITE` |
| `3` | `BUS_ACTIVE` | RO | `1` between START/REPEATED START and STOP (bus owned by this controller) |
| `31:4` | — | RO | Reserved, reads as `0` |

### 3.5 `CONTROL` (`0x10`) — Control Register

| Bit(s) | Field | Access | Description |
| :--- | :--- | :--- | :--- |
| `0` | `IRQ_EN` | RW | `1` = Assert `IRQ` when `STATUS.DONE == 1` |
| `1` | `EN` | RW | `1` = Enable I2C engine; `0` = Hold FSM in idle and release `SCL`/`SDA` (`_oe = 0`) |
| `2` | `CLK_STRETCH_EN` | RW | `1` = Pause SCL high phase while target holds `scl_i == 0` |
| `31:3` | — | RO | Reserved, reads as `0` |

### 3.6 `BAUD` (`0x14`) — Quarter-Bit Clock Divider

Each SCL period is divided into **4 equal phases** (Setup, SCL High, Hold, SCL Low).

$$f_{\text{SCL}} = \frac{f_{\text{clk}}}{4 \times (\text{BAUD}[15:0] + 1)}$$

- At $f_{\text{clk}} = 100\text{ MHz}$:
  - `BAUD = 249` (`0x00F9`, default) $\rightarrow f_{\text{SCL}} = 100\text{ kHz}$ (Standard-mode)
  - `BAUD = 61` (`0x003D`) $\rightarrow f_{\text{SCL}} = 403.2\text{ kHz}$ (Fast-mode)

---

## 4. Firmware Programming Sequence (Single-Byte Register Write Example)

```c
#define I2C_BASE    0x40005000u
#define I2C_CMD     (*(volatile uint32_t *)(I2C_BASE + 0x00u))
#define I2C_TX      (*(volatile uint32_t *)(I2C_BASE + 0x04u))
#define I2C_RX      (*(volatile uint32_t *)(I2C_BASE + 0x08u))
#define I2C_STATUS  (*(volatile uint32_t *)(I2C_BASE + 0x0Cu))
#define I2C_CONTROL (*(volatile uint32_t *)(I2C_BASE + 0x10u))
#define I2C_BAUD    (*(volatile uint32_t *)(I2C_BASE + 0x14u))

#define I2C_CMD_START   ((1u << 1) | 1u)
#define I2C_CMD_WRITE   ((2u << 1) | 1u)
#define I2C_CMD_READ_AK ((3u << 1) | 1u)
#define I2C_CMD_READ_NK ((3u << 1) | (1u << 4) | 1u)
#define I2C_CMD_STOP    ((4u << 1) | 1u)

static inline void i2c_wait_done(void) {
    while ((I2C_STATUS & 0x2u) != 0u) { } // Wait while BUSY == 1
}

int i2c_write_reg(uint8_t dev_addr7, uint8_t reg_addr, uint8_t val) {
    I2C_CONTROL = 0x6u; // Enable I2C + clock stretching, IRQ masked
    I2C_CMD = I2C_CMD_START;
    i2c_wait_done();

    I2C_TX  = ((uint32_t)dev_addr7 << 1) | 0u; // 7-bit address + Write(0)
    I2C_CMD = I2C_CMD_WRITE;
    i2c_wait_done();
    if (I2C_STATUS & 0x4u) { I2C_CMD = I2C_CMD_STOP; i2c_wait_done(); return -1; }

    I2C_TX  = reg_addr;
    I2C_CMD = I2C_CMD_WRITE;
    i2c_wait_done();

    I2C_TX  = val;
    I2C_CMD = I2C_CMD_WRITE;
    i2c_wait_done();

    I2C_CMD = I2C_CMD_STOP;
    i2c_wait_done();
    return 0;
}