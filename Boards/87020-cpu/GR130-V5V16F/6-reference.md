# Reference

## Calibration block

At FF50 in the program chip, **different in every instrument**. The program copies it to the settings when it loads defaults.

| Address | Type | Meaning | 1475 (5.16F) | 1502 (5.15) |
|---|---|---|---|---|
| FF50 | text | Version, serial number, date | 516 1475, 2001-10-02 | 515 1502, 2001-07-23 |
| FF70 | float | E0, keV | −7.435 | −2.152 |
| FF74 | float | E1, keV per channel | 11.771 | 11.918 |
| FF78 | float | E2 | 0.007288 | 0.002867 |
| FF7C | float | NaI dose constant | 35.0 | 35.0 |
| FF80 to FF8F | 4 floats | Geiger polynomial c0 to c3 | −11071.8, 1522.4, 0.01148, 0.0000186 | the same |
| FF90 | word | NaI dose percent | 121 | 107 |
| FF92 | word | Geiger dose percent | 130 | 0, so its Geiger dose is always 0 |

Floats are low byte first, words high byte first. To move an instrument to another version, **keep its own FF50 to FF93** and change only the version text. This has not been tried. Nothing in the program was seen to check a sum over the chip.

## Settings

74 bytes at FE00 in memory bank 1. The same bytes travel over the serial port. Words are high byte first and floats low byte first.

| Offset | Type | Setting |
|---|---|---|
| 0 | byte | Contrast |
| 1 | word | Analysis time, s |
| 3 | byte | 0 live time, 1 clock time |
| 4 | byte | Range: 0 = 1.5 MeV, 1 = 3 MeV |
| 5 | byte | Analysis sound (used by 5.15 only) |
| 6 | byte | Sampling: 0 single, 1 repeat to memory, 2 repeat to PC |
| 7 | byte | Channels shown: 0 = 256, 1 = 128 |
| 8 | word | Repeat time |
| 10 | 4 + 4 bytes | Region start channels, 1.5 then 3 MeV. Order: 1, 2, 3, 0 |
| 18 | 4 + 4 bytes | Region end channels |
| 26 | 3 floats | E0, E1, E2 |
| 38 | byte | Survey period, s |
| 39 | word | Survey scale |
| 41 | byte | Survey sound |
| 42 | byte | Survey output: 0 off, 1 memory, 2 PC |
| 43 | word | Survey alarm |
| 45 | byte | Dose period, s |
| 46 | byte | Dose unit: 0 R, 1 Gy, 2 Sv |
| 47 | byte | Dose output: 0 off, **1 PC, 2 memory** (the other way round from survey) |
| 48 | byte | Averaging on |
| 49 | byte | Averaging points |
| 50 | word | Dose alarm |
| 52 | float | NaI dose constant |
| 56 | byte | Dose correction, % |
| 57 | 4 floats | Geiger polynomial |
| 73 | byte | Battery: 0 alkaline, 1 NiCd |

The manual's Appendix C.5 lists region **ends** as a second set of starts. That is a printing mistake.

## Library format

To look at or change a library, use [gr130_library.py](../../../Library/README.md). At most 203 nuclides.

17 bytes name with a zero at the end, then 20 bytes for each nuclide, then FFh.

| Byte | Meaning |
|---|---|
| 0 | How many lines must be found |
| 1 | How many of the first lines count for that |
| 2 to 11 | Five energies in keV, signed words, high byte first. 0 = none, negative = must be present, and the last negative one decides |
| 12 to 19 | Name, 7 letters and a zero |

## Built-in library of 5.16F, "FBI"

| Nuclide | Needed | Of the first | Lines, keV |
|---|---|---|---|
| U-233 | 2 | 4 | −440, 580, 725, 851, 1080 |
| U-235 | 2 | 2 | −184, 143, 93 |
| U-Nat | 2 | 3 | −184, 766, 1001, 143, 93 |
| U-Nat | 2 | 3 | −1001, 766, 93 |
| Pu-WEP | 2 | 3 | 60, 104, 371, 200, 631 |
| Ra-226 | 3 | 5 | 295, 352, −609, 1120, 80 |
| Th-232 | 3 | 5 | 239, −583, 338, 510, 87 |
| Am-241 | 1 | 1 | 60, 26, 114 |
| Cs-137 | 1 | 1 | 662, 30, 197, 431 |
| Co-60 | 2 | 2 | 1173, 1332, 221, 905 |
| Ba-133 | 2 | 2 | 356, 302, 81, 160, 30 |
| Tl-201 | 2 | 2 | 70, 167, 135 |
| Ir-192 | 2 | 2 | 314, 468, 606 |
| Pu-Pb | 3 | 3 | 631, 371, 200, 104, 60 |
| I-131 | 2 | 3 | −364, 722, 637, 106 |
| K-40 | 1 | 1 | 1461 |
| Co-57 | 1 | 1 | 125, 96 |
| Th-232 | 2 | 3 | −239, 87, 583, 338, 510 |
| Ba-133 | 3 | 3 | 356, 81, 30 |

Notes: two entries each exist for U-Nat, Th-232 and Ba-133, with different conditions. "Pu-WEP" and "Pu-Pb" are plutonium, the second probably behind lead. *I*

## Built-in library of 5.15, "DEFAULT LIBRARY"

| Nuclide | Needed | Of the first | Lines, keV |
|---|---|---|---|
| Ra-226 | 3 | 5 | 77, 295, 352, −609, 1120 |
| Th-232 | 3 | 5 | 87, −239, 338, −583, 2615 |
| Co-60 | 2 | 2 | 1173, 1332, 221 |
| Ir-192 | 2 | 2 | 314, 468, 606 |
| Am-241 | 1 | 1 | 60, 27, 114 |
| Co-57 | 1 | 1 | 125, 96 |
| Cs-137 | 1 | 1 | 662, 30, 197, 431 |
| K-40 | 1 | 1 | 1461 |

## Main functions

| Address | Name | Job |
|---|---|---|
| 00D5 | start | Self test, checks the memory, loads defaults if needed |
| 03D9 | menu_run | Menus |
| 1690 | load_defaults | |
| 1D0A | stab_timeout_check | |
| 1DC4 | analysis_measure | |
| 2D50 | state_nuclide_ident | |
| 50F8 | state_survey | |
| 5F56 | state_dose_meter | |
| 71D3 | state_stabilization | |
| 7A7E | state_remote | |
| 87C6 | header_build | The 47 byte record header |
| 9A5A | isr_tick | 50 ms interrupt |
| 991C | isr_serial0 | PC port, including the remote commands |
| 100D5 | cs_peak_find | Bank 1 |
| 1110F | peak_search | Bank 1 |

All names are in [names.txt](listings/names.txt).
