# PC software

The programs themselves are not in this repository. This page says what each one does and what was found inside.

| Program | For | Built with |
|---|---|---|
| **SpecView 3.2** (2000) | GR-130 | LabVIEW 5.1 |
| **SpecView 4.0** (2003) | GR-130 | LabVIEW 7 |
| **Explore 4**, rev 5.2 (2000) | GR-320 and GR-130 | LabVIEW 5.1 |
| labSPEC 2.8 | GR-320 | Borland C++ and Paradox tables, by Envi |
| 526mLINK | GR-526 vehicle monitor | Access database |
| Monitor 1.7 | GR-100 | Borland C++ |
| KT9 | KT-9 magnetic susceptibility meter | C, source included |

## Which SpecView to use

Both were run under Wine, with their COM1 connected to the real firmware in [the emulator](../Boards/87020-cpu/GR130-V5V16F/README.md#run-it).

| | SpecView 3.2 | SpecView 4.0 |
|---|---|---|
| Date, time, serial number, energies of a spectrum | Correct | Correct |
| **Last record of a file** | Read | **Always lost.** A file with one spectrum shows none |
| **Minus signs in a library upload** | Kept | **Lost.** "Must be present" lines become "no line" |

**So use 3.2 to upload libraries**, or [gr130_remote.py](../Communication/serial-port/gr130_remote.py). For 4.0, add the four letters `ZZZZ` to the end of a copy of the data file, and it shows every record:

```bash
printf 'ZZZZ' >> copy-of-data.spc
```

![A simulated Cs-137 spectrum in SpecView 3.2](images/specview-3.2-spectrum.png)
![The same instrument in SpecView 4.0](images/specview-4.0-spectrum.png)
![Library upload accepted](images/specview-4.0-upload.png)

SpecView 3.2 needs the file `serpdrv` beside the program, or it stops with "Error 37 Device not found".

## What SpecView does with the data

- **Counts become counts per minute:** counts ÷ live time in s × 60. The spreadsheet export has these values too, one line for each channel, with no energies. **It rounds to 0.1 per minute, so counts are lost in measurements longer than 10 minutes.** [Spectra in a report](../Research/README.md#real-spectra-from-serial-9955) show this: all 1200 s values are even, and all 1800 s values are multiples of 3. Use the raw file and [gr130_format.py](../Communication/serial-port/gr130_format.py) for exact counts.
- **Energy:** it uses the three constants from the record. If they are all zero, it uses −11.798 + 12.0102·c + 0.00567·c², a fixed guess for the 3 MeV range.
- **Remote mode:** only `U`, `V`, `L` and `R` of [the commands](../Communication/serial-port/README.md#remote-mode). It never touches the settings.
- It checks an upload properly: a damaged one gave "Transfer Failed". With a long library this can happen [without any fault of yours](../Library/README.md#long-libraries-often-fail-with-other-programs), so try again.
- Libraries are `*.lib` files in `C:\SpecView\Library`.

**Do not trust the details in a `.spe` file from "Save in IAEA format"** (4.0). The program holds a complete sample file from another instrument: serial number 409, date 08/18/2000, measuring time 100 s, high voltage 900 V. In what was found, only the channels and three energy points (channels 0, 128, 256) are filled in. *Read in the program, not tried: the menu does not react under Wine.*

## Real spectra inside SpecView 4.0

Its sample data has two spectra from a real GR-130 (serial 9849, version 3.10, 1998-12-09). They were given to the 5.16F and 5.15 programs: [result](../Boards/87020-cpu/GR130-V5V16F/4-firmware.md#test-with-real-spectra).

## Library files

| Program | File | Format |
|---|---|---|
| SpecView | `*.lib` | Below |
| labSPEC | `libvt.nuc` | Text. Name, lines needed, of the first, number of lines, then energy and intensity for each line. Ends with `EOF`. 18 nuclides |
| GR-130 | in memory | [20 bytes for each nuclide](../Boards/87020-cpu/GR130-V5V16F/6-reference.md#library-format) |

SpecView's file is plain text: the name, then one line for each nuclide with *needed*, *of the first*, five energies and the name, then `END`.

```
My library
1 1 662 30 197 431 0 Cs-137
2 2 1173 1332 221 0 0 Co-60
END
```

SpecView 3.2 comes with "Default" (7 nuclides) and "Nuclear Options" (44 nuclides), and offers 29 more nuclides in its editor.

## Explore 4

- It has Exploranium's own definition of the GR-130 record header. It agrees with [ours](../Communication/serial-port/README.md#record-header-47-bytes) for all 47 bytes, and gives the names "C gain" (our range) and "F gain" (our gain). It calls the calibration "spare 1 to 4".
- It calculates K, U and Th from three windows: 1370 to 1570, 1660 to 1860 and 2410 to 2810 keV. Its example calibration has backgrounds of 0.815, 0.304 and 0.112 counts/s and sensitivities of 2.430, 0.223 and 0.098. **These belong to one GR-320 detector. A GR-130 needs its own.**
- Data files are `*.dat`, records split at `ZZZZ`, ending with `EOD`.

## labSPEC

Its peak search has **the same smoothing tables, the same width constants and the same rule** (area error above 20 % is thrown out) as the GR-130 firmware. This is independent support for [our reading of the peak search](../Boards/87020-cpu/GR130-V5V16F/4-firmware.md#peak-search-f-1110f). Both programs carry the name of Envi, Brno.

## The other three

- **526mLINK:** reads alarms, graphs and history from a GR-526, 9600 baud 8N1, also by modem, into the database `GR526.mdb`.
- **Monitor 1.7:** reads a 31 byte block of customer parameters, the temperature and the voltage from a GR-100.
- **KT9:** 1200 baud 8N1, single letter commands U T D K C R. The meter answers with a 4 byte number, 100 times the susceptibility.

These were read only as far as needed to see that they hold nothing about the GR-130.

## Unpacking

| Packed as | Files | Tool |
|---|---|---|
| Chain of PKWARE "implode" | `DATA.001` of SpecView 3.2 and Explore 4 | [blast.py](../Tools/blast.py) |
| InstallShield 3 | labSPEC | [installshield.py](../Tools/installshield.py) |
| InstallShield 5 | 526mLINK, floppy version. The CD has the files unpacked | [installshield.py](../Tools/installshield.py) |
| LabVIEW "CPRF" | The modules inside SpecView and Explore 4 | [labview.py](../Tools/labview.py) |

```bash
python3 -I Tools/blast.py out_dir DATA.001
```

```bash
python3 -I Tools/labview.py SpecView.exe out_dir
```

For Explore 4, give all three parts: `DATA.001 DATA.002 DATA.003`. The LabVIEW diagrams were removed when the programs were built, so only names, texts, default values and machine code are left.
