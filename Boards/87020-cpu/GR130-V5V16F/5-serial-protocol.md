# Link to the measuring processor

Serial port 1 of the CPU, 375 kbaud, 8 bits. The CPU sends one letter, the measuring processor answers. The last byte of longer answers is a checksum: all bytes XORed together, starting from 2Ah. *F: A230, A27A*

**Seen only from the CPU's side.** The meaning of the answers comes from how the program uses them.

| Letter | Answer | Use |
|---|---|---|
| `U` | 2Ah | Hello after reset |
| `T` | 2 bytes | Self test |
| `G` | 1 byte and check | Range relay state |
| `L`, `C` | 2Ah | Start, counting live or clock time |
| `S` | 2Ah | Stop |
| `Y` | 10 bytes | Status, every 50 ms |
| `M` | 522 bytes | Status and spectrum |

Status: a zero byte, counts (2 bytes), live time in ms (2 bytes), Geiger pulses (4 bytes), check. `M` has the same 9 bytes, then 256 channels of 2 bytes, then the check. Numbers are high byte first.

**There is no retry.** One missing or wrong answer during a measurement stops it with ERROR #1. *F: 1DC4, 50F8* The measuring processor is reset at the start of each measurement.
