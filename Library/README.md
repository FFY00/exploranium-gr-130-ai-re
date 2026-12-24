# Nuclide libraries

[gr130_library.py](gr130_library.py) shows, edits, checks, tries out and sends the library that NUCLIDE IDENT uses. **It has never been used on a real instrument.** With the real firmware in the emulator, its answers were the same in all of 900 random tests, for both versions.

Run the commands in this folder.

```bash
python3 gr130_library.py show libraries/factory-5.16F-FBI.lib
```

## Make your own

1. Copy a library from [libraries](libraries): the factory ones of 5.16F ("FBI", 19 nuclides) and 5.15 (8 nuclides).
2. Change it, in a text editor or like this:

```bash
python3 gr130_library.py add my.lib Na-22 2/2 511 1275
```

```bash
python3 gr130_library.py move my.lib K-40 1
```

3. Check it. **Do not send a library with errors.**

```bash
python3 gr130_library.py check my.lib
```

4. Ask what the instrument would answer to some peaks, for example 364 and 637 keV:

```bash
python3 gr130_library.py try my.lib 364 637
```

5. Send it. Choose MAINTENANCE > REMOTE, and within 25 s:

```bash
python3 gr130_library.py upload /dev/ttyUSB0 my.lib
```

6. Look at MAINTENANCE > LIBRARY.

**The instrument cannot send its library back**, so the old one is lost if you have no file of it. MAINTENANCE > DEFAULT brings back the factory library, but also erases stored data.

Other commands: `diff`, `merge`, `remove`, `convert`, `new`. The program explains them when started alone. It reads and writes `.lib` (SpecView), `.csv` (for a spreadsheet), `.json` and `.bin`. It can also read the library from a dump of the program or memory chip.

## How to write an entry

```
2 3 -364 722 637 106 0 I-131
```

| Part | Meaning |
|---|---|
| 2 | So many lines must be found |
| 3 | Only the first 3 count for that |
| −364 | Minus: this line **must** be there. On the command line write `=364` |
| 722, 637 | More lines, in keV, up to five. Fill up with 0 |
| 106 | Behind the first 3: it does not count, but its peak is taken as explained |
| I-131 | Name, up to 7 letters, no spaces |

Rules that follow from the program ([how it identifies](../Boards/87020-cpu/GR130-V5V16F/4-firmware.md#nuclide-identification-f-2d50)):

- **The order matters.** The program goes from top to bottom, and a peak that is used is gone. Put entries with strict conditions first.
- **One must-have line for each entry.** With more, only the last one is obeyed.
- **Two lines close together can both be satisfied by one peak**, and its counts are then added twice. `check` warns about it. *F: 2D50, E*
- Use the energies that the detector really shows. Two lines closer than about 8 % at 662 keV (15 % at 122 keV) melt into one, so write the place in between.
- Lines above 1480 keV need the 3 MeV range.
- **At most 203 nuclides.** The next ones would lie where the program builds its result list. *F: 315A*
- Never use 0 lines needed: such an entry is always "found".

## Watch out with the factory library "FBI"

`check` finds three entries that an earlier one can hide:

| True source | With all its library lines present it is shown as | Because |
|---|---|---|
| I-131 | **Pu-WEP** (plutonium) | 364 and 106 keV also fit Pu-WEP, which comes first. Without a peak at 100 to 108 keV, I-131 is named correctly |
| Pu-Pb | Pu-WEP | Three common lines |
| U-Nat (first entry) | U-235 | 184, 143 and 93 keV |

Iodine-131 is used in hospitals. So **"Pu-WEP" on this instrument does not prove plutonium.** Look at the peaks. *E, with calculated peaks, not with a real source*

## Long libraries often fail with other programs

The instrument sometimes loses count of the bytes it receives, and then does not take the last ones. Its answer has a wrong checksum, and SpecView would show "Transfer Failed". The counter is changed by the main program and by the serial interrupt, without protection. *F: A1DB, 99B5*

| Nuclides | Accepted in the emulator, plain upload |
|---|---|
| 4 | 18 of 20 |
| 8 | 17 of 20 |
| 19 | 12 of 20 |
| 44 | 8 of 20 |
| 100 | 2 of 20 |

This tool sends 40 extra FF bytes after the end, which the instrument ignores. With them all sizes up to 203 were accepted. **With SpecView, just try again**, and use version [3.2, not 4.0](../Software/README.md#which-specview-to-use).
