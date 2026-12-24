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

- **[A hidden service mode](#service-mode-for-the-gain)** shows gain, peak and width on a PC, again and again.
- **The manual says the stabilization warning comes after 60 minutes. The program waits 4 hours** (14400 s). *F: 1D0A*
- **That warning is unreliable at the end of a month.** The program counts time from the day of the month only, so when the month changes the elapsed time comes out wrong. *F: 903B, 1D0A*
- **NiCd COND only works when BATTERY is set to NiCd.** Otherwise it returns to the menu at once. It then shows "NiCd DISCHARGING" and the voltage, **turns the screen light on to use up the battery**, and stops at 2.0 V. *F: 8EAB, E*
- **DEFAULT and ERASE need three presses DOWN**, and each press adds a word at the bottom. UP cancels. *E*
- **OUTPUT SPECTRUM waits for a press UP** before it sends. *E*
- **REP-MEM and REP-PC** start again one REP.TIME after the last start, and show the time of the next one. *E*
- **REMOTE waits 25 s**, not 60 s. *E*
- **STATUS counts headers as samples**, so a small survey shows more samples than were taken. *E*
- **PEAK ANALYSIS and NUCLIDE IDENT look at the measured spectrum as it is.** No background is subtracted. *F: 1110F*

## Service mode for the gain

On the first STABILIZATION page ("PUT Cs SOURCE TO THE HEAD"), press **LEFT once, short**, instead of a long press DOWN. The instrument then stabilizes again and again and never says OK. After each pass, 20 to 40 s here with an invented source, it sends one line of text at 9600 baud: *F: 71D3, E*

```
 220   870  1030   954 109.92  7.49 220
```

| Column | Meaning |
|---|---|
| 1 | Gain before this pass |
| 2 to 4 | Counts in three channels around the peak |
| 5 | Peak channel. The target is 110, or 55 in the 3 MeV range |
| 6 | Width, % |
| 7 | New gain. **128 is the middle** |

A short press DOWN ends it, with the message "CANNOT FIND Cs-137 STABILIZATION WAS INTERRUPTED". The old gain is then put back, so **stabilize normally afterwards**.

This looks made for adjusting the P4 trimmer: in the emulator, the last column follows a change of the coarse gain within a pass or two. It has not been tried on a real instrument. A gain outside 10 to 250 still ends it with error #4.

## The spectrum screen

![Spectrum screen with nuclide name, 128 channel mode, regions and survey settings](images/spectrum-screens.png)

- UP and DOWN change the vertical scale. Hold LEFT or RIGHT to move the cursor faster.
- **After PEAK ANALYSIS**, putting the cursor on the exact channel of a peak shows its energy, FW (width), AR (net area) and IN (all counts in the peak, background included). The manual's text does not explain IN. *F: 469C to 47C5, E*
- **Run NUCLIDE IDENT first**, and the name appears at the top when the cursor is on the peak's exact channel. The regions are then switched off, so RI# stays 0. *E*
- With 128 channels shown, moving past the edge changes to the next part: channels 0 to 127, 64 to 191, 128 to 255. The small bar beside the clock shows which. *E*
- In NUCLIDE IDENT, a long press on a name shows its lines. `*` marks a line that was found, `?` one that was not. *E*

## Screens

![Dose meter, survey, clock, error and memory full screens](images/more-screens.png)

From the emulator, with an invented source. "ERR 3" is no counts, "MF" is memory full, "GM" means that the Geiger tube has taken over.
