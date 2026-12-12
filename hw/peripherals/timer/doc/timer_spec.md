# Timer Peripheral

`timer` exposes one 32-bit counter, a 32-bit compare value, and an enable
control through TileLink-UL.

| Offset | Register | Access | Reset | Description |
| --- | --- | --- | --- | --- |
| `0x00` | COUNT | RW | `0x00000000` | Free-running counter while enabled |
| `0x04` | COMPARE | RW | `0x00000000` | Interrupt compare threshold |
| `0x08` | CONTROL | RW | `0x00000000` | Bit 0 enables counting |

`timer_interrupt` asserts when `COUNT >= COMPARE` and the timer is enabled.
