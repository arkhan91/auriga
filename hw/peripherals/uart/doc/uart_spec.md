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
