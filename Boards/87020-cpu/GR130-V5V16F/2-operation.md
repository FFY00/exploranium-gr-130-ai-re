# Operation

The manual (87010 rev 15.1) covers normal use. This page has the menu tree of the program, and what the manual leaves out.

Joystick: short presses move, **a long press DOWN (about 1 s) enters**, holding UP switches off.

| Menu | Lines |
|---|---|
| MAIN MENU | SURVEY, STABILIZATION, ANALYSIS, DOSE METER, DATA MEMORY, SET UP, MAINTENANCE |
| ANALYSIS | STORE SPECTRUM, START MEAS, SEE SPECTRUM, PEAK ANALYSIS, NUCLIDE IDENT, OUTPUT SPECTRUM |
| DATA MEMORY | STATUS, DUMP, ERASE, SPEC SCAN |
| SET UP | SURVEY, ANALYSIS, ROI'S, DOSE METER, CAL/CLOCK, BATTERY |
| MAINTENANCE | LIBRARY, NiCd COND, REMOTE, DEFAULT |

*F: menu tables from C625*

## Not in the manual

- **Extra stabilization report.** Leaving the first stabilization page with a short press LEFT, instead of a long press DOWN, makes the instrument also send gain, peak counts, position and width over RS-232. *F: 71D3*
- **The manual says the stabilization warning comes after 60 minutes. The program waits 4 hours** (14400 s). *F: 1D0A*
- **That warning is unreliable at the end of a month.** The program counts time from the day of the month only, so when the month changes the elapsed time comes out wrong. *F: 903B, 1D0A*
- **NiCd COND only works when BATTERY is set to NiCd.** Otherwise it returns to the menu at once. It then shows "NiCd DISCHARGING" and the voltage. *E*
- **DEFAULT and ERASE need three presses DOWN**, and each press adds a word at the bottom. UP cancels. *E*
- **REP-MEM and REP-PC** start again one REP.TIME after the last start, and show the time of the next one. *E*
- **REMOTE waits 25 s**, not 60 s. *E*
- **STATUS counts headers as samples**, so a small survey shows more samples than were taken. *E*
- **PEAK ANALYSIS and NUCLIDE IDENT look at the measured spectrum as it is.** No background is subtracted. *F: 1110F*

## Screens

![Dose meter, survey, clock, error and memory full screens](images/more-screens.png)

From the emulator, with an invented source. "ERR 3" is no counts, "MF" is memory full, "GM" means that the Geiger tube has taken over.
