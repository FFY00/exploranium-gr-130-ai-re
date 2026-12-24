# GR-130 serial port

RS-232, **9600 baud, 8 data bits, no parity, 1 stop bit**, no handshake. The jack and the bottom pins are described in [Hardware](../../Hardware/README.md#connectors).

**How sure is this?** The formats were read in the firmware and agree with the manual's Appendix C. Exploranium's own SpecView 3.2 and 4.0 were then connected to the emulated instrument. They accepted the spectrum and loaded a library through the remote mode. The header also agrees with [Explore 4's own definition](../../Software/README.md#explore-4), and the place of the live time with [printed spectra](../../Research/README.md#real-spectra-from-serial-9955) of a real unit. **Recordings of [unit 1475 from 2024](../../Research/unit-1475-2024/README.md) have exactly this format**: survey, dose and spectra. The remote mode has not been used with a real instrument.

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

For a calibration, use [gr130_calibrate.py](../../Calibration/README.md) instead of `set`: it changes only the calibration, and compares afterwards. For libraries, [gr130_library.py](../../Library/README.md) also checks them first.

## Getting data out

| What | Where |
|---|---|
| One spectrum | ANALYSIS > OUTPUT SPECTRUM |
| Everything stored | DATA MEMORY > DUMP |
| Live survey or dose values | SET UP > SURVEY or DOSE METER, output to PC |
| Spectra as they are measured | SET UP > ANALYSIS, sampling REP-PC |

**Opening files in InterSpec or Cambio:** the counts are right, but **do not trust the energies.** Their library, [SpecUtils](https://github.com/sandialabs/SpecUtils/blob/master/src/SpecFile_gr135.cpp), reads the calibration at byte 31, and the firmware writes it at 32. In a test record with the constants of unit 1502, the Cs-137 peak (662 keV) was shown at 40 keV with no warning. Use [gr130_format.py](gr130_format.py) for the energies.

## Record header, 47 bytes

Every record starts with it. Numbers of two or four bytes have the **low byte first**.

| Byte (from 0) | Type | Meaning |
|---|---|---|
| 0 | text | `ZZZZ` |
| 4 | word | Length of the whole record. **0 for live output of survey and dose** |
| 6 | letter | `A` spectrum, `S` survey, `D` dose |
| 7 | 6 BCD bytes | Year, month, day, hour, minute, second |
| 13 | byte | Battery volts × 10, not BCD: 1Ah is 2.6 V |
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
| 44 | 3 bytes | Always 0. *F: header_build* |

Then:

| Type | Contents | End |
|---|---|---|
| A | Live time in ms (long), then 254 words for channels 2 to 255 (the last one collects all above the range) | 1 check byte. 560 bytes in all |
| S | One long for each sample, cps | 1 check byte |
| D | One float for each sample, in **nano** units per hour, such as nSv/h | 1 check byte |

All bytes of a record XORed together give 0. **Live output of survey and dose has no check byte**: the samples just stop. *E, and seen on the real unit*

**The length has only 16 bits.** A stored survey of more than 16371 samples (4 h 33 min at 1 s) has a length that starts again from 0. gr130_format.py corrects it. Whether SpecView can read such a record was not tested.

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

The check is all sent bytes XORed together. The data must start soon after `*H` (about 0.4 s), and a pause of about 0.5 s ends it. **The instrument stores a library as it arrives and checks only afterwards**, so a failed upload leaves a damaged library until the next good one. **Long uploads often fail**, because the instrument loses count of the bytes: [numbers and the way around it](../../Library/README.md#long-libraries-often-fail-with-other-programs). There is also no length limit, and a very long library would overwrite other memory.

The instrument also reports what it does: `*T` menu line (a line was chosen), `*E` menu line (a function started), `*S` in setup, `*X` a b (waits for button a or b), `*C` 00 key, and `*!` 00 n for errors: 1 measuring processor, 3 no counts, 4 gain, 5 no Cs-137 peak.

[Settings](../../Boards/87020-cpu/GR130-V5V16F/6-reference.md#settings) and [library format](../../Boards/87020-cpu/GR130-V5V16F/6-reference.md#library-format) are on the reference page.

## Wrong data: A9 A9 A9 A9

**If a record begins with `A9 A9 A9 A9` instead of `ZZZZ`, the signal is upside down, and nothing is wrong with the instrument.** The adapter then expects logic levels (TTL) and gets RS-232, which has the opposite polarity. A serial receiver that gets `ZZZZ` inverted reads exactly four times A9, and the bytes after that are garbage too. **This is proven:** with this rule, 87 of 88 readings noted from the display of unit 1475 in 2024 come out exactly.

It looked like a different protocol in 5.16F, and is not. Old recordings of this kind are not lost: [70 spectra were rebuilt](../../Research/unit-1475-2024/README.md#how-the-upside-down-data-was-read).

Use an adapter with real RS-232 levels. RS-232 on the pins of a TTL adapter can also damage it.

## No data

1. Is the output switched on (SET UP), or are you using DUMP or OUTPUT SPECTRUM?
2. 9600 8N1, and the right wires: try the other ring of the jack for receive.
3. The levels at the COM jack are RS-232. A 3.3 V or 5 V adapter needs a level converter, or it can be damaged. **The pins under the case are different:** a [user's guide](https://www.wataugaskies.net/rad/GPS-DL/GPS-DL_DataLoggerGuide.pdf) says that they have TTL levels. Do not connect RS-232 there.
4. Try another adapter. With unit 1475 in 2024 a Prolific PL-2303 gave wrong data, and one with RS-232 levels worked. Another user's guide says that SpecView does not work with USB adapters at all, but in the test here it worked with an emulated port.
5. The instrument only sends what you start. It does not answer anything outside REMOTE.
