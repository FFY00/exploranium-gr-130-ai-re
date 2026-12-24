# Recordings of unit 1475, July and August 2024

**The first data from a real instrument in this project.** Filipe recorded it. The [record format](../../Communication/serial-port/README.md) read from the firmware fits all of it.

| Files | What |
|---|---|
| live-survey-5.16.bin, live-survey-5.15.bin | Survey sent live, 16 August, one for each program version. Clean, as sent |
| [received](received) | Spectra, survey and dose, 26 to 28 July, 23 files. Received [upside down](../../Communication/serial-port/README.md#wrong-data-a9-a9-a9-a9) |
| [rebuilt](rebuilt) | The 70 Cs-137 spectra as normal records again, for [gr130_format.py](../../Communication/serial-port/gr130_format.py) |
| [check.py](check.py) | Turns the rebuilt spectra upside down and compares them with the received bytes |

## How the upside-down data was read

An inverted line gives a fixed result for each number that was sent. So one can calculate what each number looks like, and compare.

- **87 of 88 survey readings** that were written down from the display come out exactly. 3EFF FF00 stands for 131, and 121 was written down.
- Of 396 more readings, taken from photos by text recognition, 364 agree. Eight of the others were checked by eye. The decoder was right in seven, and one photo shows a value of another sample.
- The headers have one solution each, except for gain, peak and width: date and time to the second, serial 1475, version 5.16, and the energy constants of the program chip.

**The spectra are not certain in every number.** Some different counts look the same upside down. The likeliest smooth spectrum was taken, and the check byte of the instrument was used to choose. In 8 of 70 the likeliest one had the right check byte at once, where chance would give 0.3. Single counts can still be wrong. Totals and peaks are hardly affected. The files in "rebuilt" always have a good check byte, because it was used to make them.

## What it shows

### The Cs-137 peak moves

All spectra have the values of the same stabilization in their header: gain 128, peak at channel 109.7, width 8.7 %.

| Time, 26 to 27 July | Cs-137 peak shown at |
|---|---|
| 22:19 | 659.8 keV |
| 00:26 | 661.6 to 663.4 keV |
| 01:03 | 660.5 keV |
| 01:04 to 02:16 | **No recordings** |
| 02:16 to 02:20 | 651.9 keV |
| 02:41 to 02:45 | 649.7 keV |
| 03:16 to 03:20 | 647.2 keV |

- **The slide from 652 to 647 keV is real and gradual**: 65 spectra, one a minute, with no step. That is about 0.7 % an hour, and it was getting slower.
- **The change of 9 keV between 01:03 and 02:16 is not explained.** The slide at its later speed gives about 5 keV of it. The rest can be a faster slide, or someone turning P4 or moving the source. The header does not show a turn of P4.
- **P4 was adjusted around that time.** Filipe got the instructions some hours before the first recording, and does not remember if a change here comes from that.

Before 03:24 the unit was stabilized again, and the gain went from 128 to 134.

**So this is one night just after a repair, and does not show how the unit behaves normally.** To find out, stabilize, leave the source and the unit in place, and record for four hours.

### Resolution

The stabilizations gave 8.7 % and then 8.8 or 9.0 %. It was 8.3 % in January 2023, and a healthy unit has about 7 %.

### Peaks and names

The rebuilt spectra were given to the real firmware in the emulator. Six of them, at different times, were tested with both versions. **Cs-137 is named in all.** The peaks are 32 keV (barium X-ray), about 200 keV (backscatter) and 662 keV. In one spectrum 5.16F also shows a **false peak at 141 keV**, and 5.15 does not.

### The last channel

**Channel 255 has about 44 counts in 30 s**, and its neighbours have 0 or 1. It collects everything above the range. *I*

### Dose

| Time | Setting | Mean |
|---|---|---|
| 01:56, source near | Sv | 1.57 µSv/h |
| 03:24 to 03:32, source near | R | 138 to 139 µR/h |
| 06:52 to 06:56 | Sv | 134 to 140 nSv/h |
| 06:56 | Gy | 119 to 122 nGy/h |
| 06:59 | R | 13.9 µR/h |

The times are from the instrument's clock, which was about an hour behind. The last three were probably taken at the same place: *I* 100 R are 0.875 Gy in the program *F: 5F56*, and 13.9 µR/h are then 122 nGy/h. **So the values are sent in nano units**, as the firmware says. Single values are uncertain by a few percent, for the reason above.

### Survey

The scatter of the values fits counting statistics for the sample time in the header. With 5 s it is roughly a quarter of that with 1 s.

### Not explained

- In the two files of 16 August the date reads `FF FE`, the hour `FB`, and the day, minute and second are right. In July the clock was good. The settings were also back at the factory values.
- The battery reads 1.6 and 1.9 V there, and 2.5 to 2.7 V in July.
