# PC software

The programs themselves are not in this repository. This page says what each one is and what was found out about it.

| Program | For | Notes |
|---|---|---|
| **SpecView 4.0** (2003) | GR-130 | Windows installer (MSI). LabVIEW 7 program. Receives data, shows it, exports to spreadsheet and IAEA format, edits and uploads libraries |
| SpecView 3.2 (2000) | GR-130 | The same, older. LabVIEW 5.1. Its installer carries two library files that 4.0 does not |
| **Explore 4**, rev 5.2 (2000) | GR-320 and GR-130 | Receives GR-130 data through DUMP or REP-PC, and calculates K, U and Th from windows |
| GR-320 labSPEC 2.8 | GR-320 | Not examined |
| 526mLINK | GR-526 | Not examined |
| Monitor 1.7 | GR-100 | Not examined |
| KT9 | KT-9 | Program and its C source. Not examined |

## SpecView 4.0 with the emulated GR-130

SpecView 4.0 was installed under Wine, and its COM1 was connected to the firmware running in [the emulator](../Boards/87020-cpu/GR130-V5V16F/README.md#run-it).

![A simulated Cs-137 spectrum in SpecView 4.0](images/specview-4.0-spectrum.png)
![Library upload accepted](images/specview-4.0-upload.png)

What this showed:

- It uses only `U`, `V`, `L` and `R` of [the remote mode](../Communication/serial-port/README.md#remote-mode). It never reads or writes the settings.
- **SpecView 4.0 loses the minus sign of library energies.** The library file has −609 for Ra-226, meaning "one of these must be present". SpecView sends 0, meaning "no line". The nuclide is then recognized under different conditions than intended. [gr130_remote.py](../Communication/serial-port/gr130_remote.py) keeps the sign. *Seen with the library files of SpecView 3.2. Whether 3.2 does the same has not been tested.*
- **It can miss the last record of a file.** With a six value dose record at the end, it counted no dose data. With the same record also at the start, it counted one of the two. The raw file is complete, and [gr130_format.py](../Communication/serial-port/gr130_format.py) finds all records.
- It checks the upload properly: a damaged one gave "Transfer Failed".
- It looks for libraries in `C:\SpecView\Library`, files `*.lib`.

## Library files

Plain text: the name, then one line for each nuclide with *needed*, *of the first*, five energies and the name, then `END`. The meaning is explained [here](../Boards/87020-cpu/GR130-V5V16F/6-reference.md#library-format).

```
My library
1 1 662 30 197 431 0 Cs-137
2 2 1173 1332 221 0 0 Co-60
END
```

SpecView 3.2 comes with "Default" (7 nuclides) and "Nuclear Options" (44 nuclides).

## Unpacking the old installers

`DATA.001` of SpecView 3.2 and Explore 4 is a chain of files packed with PKWARE "implode". [blast.py](../Tools/blast.py) unpacks them:

```bash
python3 -I Tools/blast.py out_dir DATA.001
```

For Explore 4, give all three parts: `DATA.001 DATA.002 DATA.003`.
