# GR-130 firmware

Copies of the program chip (U3, AM27C010, 128 KB) of the CPU board 87020, renamed. The contents are unchanged. SHA-256 sums are in [index.csv](index.csv).

| File | Version | Unit (from the file name) | 16-bit sum | Notes |
|---|---|---|---|---|
| `GR130-87020-U3-5V15-1502.bin` | 5V15 | 1502, GM-B | 40E8 | The version the 87010 manual, rev 15.1, describes |
| `GR130-87020-U3-5V16F-1475.bin` | 5V16F | 1475, GM-B | DE7A | The sum matches the one in the original file name |

"GM-B" is part of the original names and of the chip label. It probably refers to the Geiger tube fitted (inferred).

**1475 is Filipe's unit.** Its chip label reads 5V16F, SN 1475+GM-B, Csum DE7A, the same as the dump.

**A third chip exists but has not been dumped.** An older photo, of unit 1502, shows a label with 5V16F and checksum DB9F. Unit 1502 was probably updated from 5V15 to 5V16F. Because each chip holds the calibration of its own unit, two chips with the same version still differ. See [the calibration block](../Boards/87020-cpu/GR130-V5V16F/6-reference.md#calibration-block).

**The second processor's program is missing.** It is inside the DS87C520 on [board 87021](../Boards/87021-processor/README.md#reading-the-program).

**There is also a dump of the battery-backed memory** (U4, DS1646) of unit 1475, taken 2023-01-25. It is not copied here, because it holds leftovers of log text from some other, unrelated device. What it shows about the GR-130 is described in the memory pages.
