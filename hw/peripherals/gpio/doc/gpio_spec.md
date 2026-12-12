# GPIO Peripheral

`gpio` exposes a 32-bit TileLink-UL output register and an alternate-function
enable register. It is mapped externally by the SoC wrapper.

| Offset | Register | Access | Reset | Description |
| --- | --- | --- | --- | --- |
| `0x00` | OUT | RW | `0x00000000` | 32-bit GPIO output data |
| `0x04` | ALT_FUNC | RW | `0x00000001` | Bit 0 enables alternate GPIO functions |

All accesses use aligned 32-bit TileLink-UL words. Unsupported offsets,
sizes, alignment, and corrupt requests are denied.
