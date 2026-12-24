# Calibrating a GR-130

**Always start with a stabilization. Most wrong energies are only a drifted gain, and need no calibration.**

[gr130_calibrate.py](gr130_calibrate.py) does the calculations, and reads and writes the instrument. It was tested with spectra of a real unit and with the real firmware in the emulator. **It has never been used on a real instrument.**

In one hour of recordings in 2024 the Cs-137 peak of unit 1475 [slid by 0.7 %](../Research/unit-1475-2024/README.md#the-cs-137-peak-moves), just after a repair. So check a known source before a measurement that matters.

## Which one do you need?

| What you see | Do this |
|---|---|
| Energies are wrong, or no stabilization in the last 4 hours | [1 Stabilize](#1-stabilize), then [2 Check](#2-check) |
| GAIN ERROR #4, or a gain far from 128 | [3 Coarse gain](#3-coarse-gain-p4) |
| 662 keV is right after stabilization, but other energies are wrong | [4 Energy](#4-energy) |
| Dose rate is wrong in a known field | [5 Dose](#5-dose) |
| The result must survive DEFAULT and an empty memory battery | [6 Program chip](#6-make-it-permanent) |

## What can be adjusted

| | Where it is kept | Lost when |
|---|---|---|
| Coarse gain | P4 trimmer, on the 87030 board | Never |
| Fine gain, 10 to 250 | Set by each stabilization | DEFAULT |
| E0, E1, E2: channel to keV | Settings, and the factory values in the program chip | DEFAULT brings back the factory values |
| Dose correction, NaI constant, Geiger constants | The same | The same |

**The two parts belong together.** Stabilization puts Cs-137 at channel 110 (55 in the 3 MeV range), whatever the constants say. So good constants must give about 662 keV there, and the tool refuses any others.

## You need

- **Cs-137**, always. A small sealed check source is enough.
- For the energy calibration also a low and a high energy. Easy ones:
  - **Low: Am-241 (59.5 keV)**, a smoke detector of the ionization type. **Never open it.**
  - **High: K-40 (1460.8 keV)**, a bag of low-sodium salt or potassium chloride. It needs a long measurement.
  - Co-60 (1173 and 1332 keV), if you have a source.
- A cable with real RS-232 levels ([why](../Communication/serial-port/README.md#wrong-data-a9-a9-a9-a9)), and Linux or macOS with Python 3.

Do not use Ba-133 or Co-57: their lines lie too close together for this detector, so the peak is not where the table says.

Run the commands in this folder. They use `/dev/ttyUSB0` as the port. Yours may differ.

## 1 Stabilize

1. Switch on and wait 10 minutes.
2. STABILIZATION, with Cs-137 at the head and other sources far away.
3. Write down PEAK, FWHM and GAIN.

| | Good | Look closer |
|---|---|---|
| Peak | 109 to 111 (54.5 to 55.5 in the 3 MeV range) | Anything else |
| FWHM | About 7 % | Above 9 %: crystal, its coupling, or too many counts |
| Gain | Near 128. A [healthy unit](../Boards/87020-cpu/GR130-V5V16F/4-firmware.md#against-the-display-of-a-real-instrument) had 119 to 123 | Below 40 or above 215 |

## 2 Check

1. ANALYSIS with a known source, 60 s or longer.
2. On the PC:

```bash
python3 ../Communication/serial-port/gr130_remote.py /dev/ttyUSB0 capture cs.bin
```

3. ANALYSIS > OUTPUT SPECTRUM, press UP.

```bash
python3 gr130_calibrate.py check cs.bin Cs-137
```

It prints the true and the shown energy, the width, the gain, and says what is out of order. The firmware can still name a nuclide when a line is off by 15 % (below 100 keV), 4 % (to 300 keV) or 3 % (above). **Below half of that, leave the calibration alone.**

## 3 Coarse gain, P4

Only when the gain is near a limit, or with error #4. **The photomultiplier has a dangerous high voltage, and the unit must be open and running for this.** The way to open it and to find P4 is in [Troubleshooting](../Boards/87020-cpu/GR130-V5V16F/3-troubleshooting.md#stabilization-fails-or-energies-are-wrong).

```bash
python3 gr130_calibrate.py monitor /dev/ttyUSB0
```

1. On the first STABILIZATION page press **LEFT once, short**, not the long press DOWN. This is the hidden [service mode](../Boards/87020-cpu/GR130-V5V16F/2-operation.md#service-mode-for-the-gain).
2. A line appears about every 20 to 40 s. Mark the old position of P4, turn it **a little**, and wait for **two** more lines. The first one after a turn is still a mix.
3. Which way is right is not known. If the gain moves away from 128, turn back.
4. Stop near 128. Press DOWN short, then stabilize normally. The service mode does not keep its result.

If error #4 comes at once, the service mode ends too. Then use the older way with the cursor on the Troubleshooting page.

## 4 Energy

**Stabilize first, then measure everything without a break.** Use the same range for all spectra.

1. Save what is in the instrument. Choose MAINTENANCE > REMOTE, and within 25 s:

```bash
python3 gr130_calibrate.py backup /dev/ttyUSB0 saved.json
```

   **Keep this file for ever.**
2. Measure each source by itself and capture it, as in [2 Check](#2-check): `am.bin`, `cs.bin`, `k40.bin`. Take at least 1000 counts in each peak. For salt, 30 to 60 minutes.
3. Calculate. This changes nothing in the instrument:

```bash
python3 gr130_calibrate.py energy saved.json new.json am.bin=Am-241 cs.bin=Cs-137 k40.bin=K-40
```

   Look at the table. The column "with new" should be within 1 % of the true energies. If not, a source name is wrong or a peak is not clean: do not go on.
4. Write it. Choose MAINTENANCE > REMOTE again:

```bash
python3 gr130_calibrate.py write /dev/ttyUSB0 new.json
```

   It asks first, saves the old settings in a file `before-….json`, changes only the calibration, reads everything back and compares.
5. Do [2 Check](#2-check) again with a source that you did **not** use for the calculation.

**To undo it:** write `saved.json` the same way, or choose MAINTENANCE > DEFAULT, which also erases stored data.

With only two energies, or without a low and a high one, the curve (E2) stays as it was. Outside your energies the result is a guess: with Cs-137, Co-60 and K-40 alone, 60 keV can be 10 keV off.

## 5 Dose

**Leave this alone unless you have a field with a known dose rate**, such as from a calibration laboratory. A check source on the desk is not enough. The manual says the same.

```bash
python3 gr130_calibrate.py dose saved.json new.json 2.31 2.10
```

The numbers are what the instrument shows and what is true. Then use `write` as above.

- The menu has steps of 5 %. Over the serial port any whole percent works. *E*
- It changes the crystal **and** the Geiger tube.
- The NaI constant (35) works only for R and Gy, not for Sv. *F: 5F56* So do not use it to correct a reading.

## 6 Make it permanent

The constants in the settings are gone after DEFAULT, or when the memory chip's battery is empty. Writing them again takes a minute, so **this step is rarely worth it.**

```bash
python3 gr130_calibrate.py chip original.bin new.json new.bin
```

This makes a copy of the program with your constants, for a **new** AM27C010 type EPROM. `original.bin` must come from **your own** chip. Keep the original chip: it can go back at any time. The changed program starts in the emulator, and DEFAULT then gives the new constants.

## How the tool works

- It fits a bell curve on a sloping background, and gives the place of the peak in the firmware's own channel numbers.
- It searches where the line must be after a good stabilization, not where the present calibration says. So it also works when the calibration is badly wrong.
- It throws out spectra without a good stabilization, and peaks with an odd width.
- It refuses to write constants that are far from those of any known unit.

| Unit | E0 | E1 | E2 |
|---|---|---|---|
| 1475 | −7.435 | 11.771 | 0.00729 |
| 1502 | −2.152 | 11.918 | 0.00287 |
| Example in the manual | −11.798 | 12.010 | 0.00567 |

[test_with_emulator.py](test_with_emulator.py) checks all of it, with both firmware versions.
