# How the program works

## Structure

Everything is driven by menu tables. Each line has a text, a position and either the address of a function or the next menu. *F: C625, 03D9* A 50 ms timer interrupt talks to the measuring processor and keeps time. *F: 9A5A* The second EPROM bank holds only the peak search. The first bank calls it through a small copy of code in both banks. *F: 0080, 100D5, 1110F*

## Channels and energy

keV = E0 + E1·c + E2·c², where c is the channel in the 3 MeV range, or half the channel in the 1.5 MeV range. *F: 4DD6* The three constants are set at the factory for each unit.

## Stabilization *F: 71D3*

1. Gain is set to 127 and a spectrum is collected.
2. The Cs-137 peak is searched and measured. *F: 100D5*
3. New gain = (122 + gain) × target ÷ peak − 122. Target: channel 110, or 55 in the 3 MeV range.
4. Repeat until the peak is within 1 channel (0.5 in the 3 MeV range) and the width has changed by less than 0.3.
5. The width gives the constant for the expected peak width: 25.729 × width in %, because the relative width follows 1/√E.

In the emulator this always ended within about 90 s for starting gains from 100 to 240, with the peak at channel 110.0 to 110.1.

## Peak search *F: 1110F*

1. Smooth the spectrum. *F: 103B0*
2. Take first and second derivatives with a filter width that grows with energy. *F: 101D6*
3. At each candidate, fit a straight background line, and measure position, half height width and net area. *F: 10650*
4. Keep the peak when the width is within 35 % (below 300 keV) or 25 % (above) of the expected one, **and** the relative error of the area is below 0.2. At most 20 peaks.

5.16F skips the width check below 160 keV, and always accepts peaks from 140 to 160 keV. This looks made for Tc-99m or for U-235, but it also lets false peaks through: with a plain simulated Cs-137 spectrum 5.16F lists an extra "142 keV" peak that 5.15 does not. *E*

## Nuclide identification *F: 2D50*

The library is worked through **from top to bottom**. Each entry has up to five lines, how many must be found, and how many leading ones count for that.

- A peak matches a line within ±15 % below 100 keV, ±4 % from 100 to 300 keV, and ±3 % above. From 2000 keV the upper limit is twice as wide.
- A **negative** energy is a line of which at least one must be present.
- **Peaks used by one nuclide are not offered to later ones.** So the order in the library changes the result.
- What is left over is shown as "N.I." (not identified).
- The list is sorted by area, not by certainty.

Practical meaning: the instrument answers "which library entries can explain these peaks", not "what is this". A nuclide that is not in the library can be shown under another name with lines in the same windows.

## Dose *F: 5F56, A730*

- **NaI:** each channel's counts are multiplied by a weight for its energy (table at D5EB, for Sv at D7E9), added up, and multiplied by the NaI constant (35.0) and the percent value of the unit.
- **Geiger tube:** a cubic polynomial of the 5 s average pulse rate, times its own percent value.
- It changes to the Geiger tube when the live time drops below 300 ms per second, and back above 400 ms.
- The percent value in SET UP > DOSE METER is applied on top. *I*

## Survey *F: 50F8*

Counts ÷ live time, so dead time is corrected. Below 2 counts it shows error 3.

## Time limits that are easy to miss

| What | Value |
|---|---|
| Stabilization warning | 4 h, wrong across a change of month |
| Channel overflow | 65535 counts stops the measurement |
| Peaks in one analysis | 20 |
