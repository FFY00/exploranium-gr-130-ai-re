# GR-130 serial port

RS-232, **9600 baud, 8 data bits, no parity, 1 stop bit**, no handshake. The jack and the bottom pins are described in [Hardware](../../Hardware/README.md#connectors).

**How sure is this?** The formats were read in the firmware and agree with the manual's Appendix C. Exploranium's own SpecView 4.0 was then connected to the emulated instrument. It accepted the spectrum, and it loaded a library through the remote mode. **No real instrument has been used.**

## Programs

| File | Use |
|---|---|
| [gr130_format.py](gr130_format.py) | Decodes received data, writes CSV |
| [gr130_remote.py](gr130_remote.py) | Records data, reads and writes settings, loads a library, presses buttons. Linux and macOS |
| [test_with_emulator.py](test_with_emulator.py) | Tests both against the real firmware in the emulator |

```bash
python3 gr130_remote.py /dev/ttyUSB0 capture data.bin
```

```bash
python3 gr130_format.py data.bin out
```

**Settings and calibration:** `set` overwrites all 74 bytes, **including the energy and dose calibration**. Save them with `get` first. MAINTENANCE > DEFAULT brings back the factory values from the program chip.

## Getting data out

| What | Where |
|---|---|
| One spectrum | ANALYSIS > OUTPUT SPECTRUM |
| Everything stored | DATA MEMORY > DUMP |
| Live survey or dose values | SET UP > SURVEY or DOSE METER, output to PC |
| Spectra as they are measured | SET UP > ANALYSIS, sampling REP-PC |

## Record header, 47 bytes

Every record starts with it. Numbers of two or four bytes have the **low byte first**.

| Byte (from 0) | Type | Meaning |
|---|---|---|
| 0 | text | `ZZZZ` |
| 4 | word | Length of the whole record |
| 6 | letter | `A` spectrum, `S` survey, `D` dose |
| 7 | 6 BCD bytes | Year, month, day, hour, minute, second |
| 13 | BCD | Battery volts × 10 |
| 14 | word | Clock time of the measurement, s |
| 16 | byte | Range: 0 = 1.5 MeV, 1 = 3 MeV |
| 17 | byte | Gain |
| 18 | word | Stabilization peak, channel × 10 |
| 20 | word | Its width, % × 10 |
| 22 | letter | Dose unit: R, G, S |
| 23 | long | Geiger pulses |
| 27 | word | Serial number |
| 29 | word | Version, 516 = 5.16 |
| 31 | byte | Modification, 0 |
| 32 | 3 floats | **E0, E1, E2 of the energy calibration.** The manual calls these bytes "spare" |
| 44 | 3 bytes | Not decoded |

Then:

| Type | Contents | End |
|---|---|---|
| A | Live time in ms (long), then 254 words for channels 2 to 255 | 1 check byte. 560 bytes in all |
| S | One long for each sample, cps | 1 check byte |
| D | One float for each sample, in **nano** units per hour, such as nSv/h | 1 check byte |

All bytes of a record XORed together give 0.

## Remote mode

The manual only mentions it. It makes the instrument obey a PC.

1. Choose MAINTENANCE > REMOTE. It waits **25 s** (the manual says 60).
2. The PC sends `U` until the instrument answers `*`.
3. The PC sends single letters. An answer starts with `*`.

| PC sends | Answer | Effect | Seen |
|---|---|---|---|
| `U` (55h) | `*` | Connects | *F, E, W* |
| `V` | `*H` 00 `V` and 4 letters, `516 ` | Version | *F, E, W* |
| `P` | `*H` 00 `P` and 74 bytes | Reads the settings | *F, E* |
| `D` | `*H` 00 `D`, then the PC sends 74 bytes, then `*K` 00 check | Writes the settings | *F, E* |
| `L` | `*H` 00 `L`, then the PC sends the library, then `*K` 00 check | Replaces the library | *F, E, W* |
| 10h to 13h, 30h to 33h | | Buttons: left, right, down, up | *F, E* |
| B2h | | Long press DOWN, enters a line | *F, E* |
| `M` | none | Main menu | *F, E* |
| `R` | none | Leaves remote mode. SpecView sends it on CANCEL | *F, E, W* |

The check is all sent bytes XORed together. The data must start soon after `*H` (about 0.4 s), and a pause of about 0.5 s ends it. **The instrument stores a library as it arrives and checks only afterwards**, so a failed upload leaves a damaged library until the next good one. There is also no length limit, and a very long library would overwrite other memory.

The instrument also reports what it does: `*T` menu line (a line was chosen), `*E` menu line (a function started), `*S` in setup, `*X` a b (waits for button a or b), `*C` 00 key, and `*!` 00 n for errors: 1 measuring processor, 3 no counts, 4 gain, 5 no Cs-137 peak.

[Settings](../../Boards/87020-cpu/GR130-V5V16F/6-reference.md#settings) and [library format](../../Boards/87020-cpu/GR130-V5V16F/6-reference.md#library-format) are on the reference page.

## Wrong data: A9 A9 A9 A9

**If a record begins with `A9 A9 A9 A9` instead of `ZZZZ`, the signal is upside down, and nothing is wrong with the instrument.** The adapter then expects logic levels (TTL) and gets RS-232, which has the opposite polarity. A serial receiver that gets `ZZZZ` inverted reads exactly four times A9, and the bytes after that are garbage too. This was calculated bit by bit.

Unit 1475 gave this in 2024, and it looked like a different protocol in 5.16F. It is not: the [firmware](../../Boards/87020-cpu/GR130-V5V16F/README.md) sends `ZZZZ`.

Use an adapter with real RS-232 levels. RS-232 on the pins of a TTL adapter can also damage it.

## No data

1. Is the output switched on (SET UP), or are you using DUMP or OUTPUT SPECTRUM?
2. 9600 8N1, and the right wires: try the other ring of the jack for receive.
3. The levels are RS-232. A 3.3 V or 5 V adapter needs a level converter, or it can be damaged.
4. A user's guide says SpecView needs a built-in serial port and does not work with a USB adapter. In the test here SpecView 4.0 worked with an emulated port, so its own protocol is not the obstacle.
5. The instrument only sends what you start. It does not answer anything outside REMOTE.
