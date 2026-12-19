# UART Peripheral

`uart_tlul` is a byte-oriented memory-mapped UART with TileLink-UL register
access.

| Offset | Register | Access | Reset | Description |
| --- | --- | --- | --- | --- |
| `0x00` | TX | RW | `0x00000000` | Write byte `[7:0]` to start a transfer |
| `0x04` | RX | RO | `0x00000000` | Last received byte |
| `0x08` | STATUS | RO | `0x00000000` | RX ready and TX busy |
| `0x0C` | CONTROL | RW | `0x00000000` | TX/RX interrupt enables |
| `0x10` | BAUD | RW | `0x00000010` | 16-bit baud divider |

Writes to RX/STATUS and accesses outside this register block are denied.

## Frame format

8 data bits, no parity, one stop bit (8N1), least significant bit first. Every bit lasts
`BAUD + 1` clock cycles, so the bit rate is `clk / (BAUD + 1)`; for example 40 MHz and
`BAUD = 347` gives 114,943 baud (0.2% below 115,200). `STATUS.busy` stays set until the stop bit
has lasted one full bit time, so software that refills `TX` as soon as `busy` drops sends frames
that a standard receiver accepts. The receiver samples each bit in the middle and does not
synchronize `RX` itself: connect an asynchronous input through a synchronizer.

## Verification

```sh
make -C hw/peripherals/uart test    # frames, stop bit time, receive
```
