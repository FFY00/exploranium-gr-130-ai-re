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
2. Take first and second derivatives with a [filter width](7-data.md#peak-search-filters) that grows with energy. *F: 101D6*
3. At each candidate, fit a straight background line, and measure position, half height width and net area. *F: 10650*
4. Keep the peak when the width is within 35 % (below 300 keV) or 25 % (above) of the expected one, **and** the relative error of the area is below 0.2. At most 20 peaks.

5.16F skips the width check below 160 keV, and always accepts peaks from 140 to 160 keV. This looks made for Tc-99m or for U-235, but it also lets false peaks through: with a plain simulated Cs-137 spectrum 5.16F lists an extra "142 keV" peak that 5.15 does not. *E*

## Nuclide identification *F: 2D50*

The library is worked through **from top to bottom**. Each entry has up to five lines, how many must be found, and how many leading ones count for that.

- A peak matches a line within ±15 % below 100 keV, ±4 % from 100 to 300 keV, and ±3 % above. From 2000 keV the upper limit is twice as wide.
- A **negative** energy is a line that must be present. With several negative lines in one entry, only the last one decides.
- **Peaks used by one nuclide are not offered to later ones.** So the order in the library changes the result.
- What is left over is shown as "N.I." (not identified).
- The list is sorted by area, not by certainty.

Practical meaning: the instrument answers "which library entries can explain these peaks", not "what is this". A nuclide that is not in the library can be shown under another name with lines in the same windows.

## Test with real spectra

SpecView 4.0 contains two spectra of a real GR-130 from 1998 (3 MeV range). [real_spectra.py](tools/real_spectra.py) gives them to the firmware as if the measuring processor had sent them. All 254 channels arrive in memory unchanged. *E*

| Source | Peaks found, keV | Name shown |
|---|---|---|
| Co-57, 30 s, 6891 counts | 49, 119 | N.I. |
| Th-232 with daughters, 100 s, 167924 counts | 90, 233, 325, 584, 724, 1588, 2130, 2620 | **Th-232**, and N.I. for the rest |

![Screens of 5.16F with the two real spectra](images/real-spectra.png)

- The thorium result is right. The lines at 239, 583, 727, 1588 and 2614 keV are all found, 2614 with a width of 3.4 %. 5.15 finds the same nuclide.
- Cobalt is missed by 1 keV: the library line is 125 keV and the window begins at 120. The two spectra come from another unit and an older version, so this says little about 5.16F with its own detector.
- The double line at 911 and 969 keV is too wide for one peak and is not listed. *I*

This tests everything after the measuring processor. The dose, survey and stabilization functions have not seen real data.

## Dose *F: 5F56, A730*

The dose meter always measures in the 3 MeV range, one block each second. "Live" is the live time of that block in ms, reported by the measuring processor.

**NaI crystal:**

dose rate = sum of (counts × weight) × U × (1 − 0.000015 × counts) ÷ live × correction % × factory %

- The [weights](7-data.md#dose-weights) are given for each channel from 5 to 254. The factory % is FF90.
- For R, U is the NaI constant (35.0). For Gy it is 35.0 × 0.00875. Sv has its own weights and U is 3.6, **so the NaI constant is not used for Sv.**
- The third term makes up for pulses that arrive together. It uses all counts of the block.

**Geiger tube:**

dose rate = (c0 + c1·p + c2·p² + c3·p³) × V × correction % × factory %

- c0 to c3 are at FF80, the factory % is FF92. V is 100 for R (result in nR/h), 0.875 for Gy, and 1 for Sv.
- p is an average pulse rate, but **not the true one: it is 4/5 of it.** The program keeps five places, writes only four of them in turn, and divides by five. *F: 6674 to 66FB* The factory constants were probably made with this in place, because then the result is right. Anyone who calculates dose from pulses must include the 0.8.
- With the constants in the chip the result is 0 below about 9 pulses per second. The program then falls back to the crystal and shows "noGM".

The result of zero below 9 pulses, and the shares above, are calculated from the program and not measured.

**Which one is shown:** the Geiger tube takes over when the live time drops below 300 ms per second, and the crystal again above 400 ms. "GM DETECTOR OVERLOAD" comes at 10 R/h, 100 mSv/h or 87.5 mGy/h.

**Alarm:** it compares each new value, not the average. Survey and dose alarms are silent while data goes to a PC or in remote mode.

## Survey *F: 50F8*

Counts ÷ live time, so dead time is corrected. Below 2 counts it shows error 3.

- The bar and the curve show the last 60 values. The scale can be fixed or automatic.
- **Audio:** the clicks begin when the average of eleven 50 ms counts exceeds a level. With AUDIO "ON" the level is the background of the first period plus two times its square root, and with a number it is that count rate. The pitch rises with the rate. *F: 548B to 5EB1*

## Counting in ANALYSIS *F: 231A*

Each second the measuring processor hands over a block of 256 channels, and the program adds it up. When a channel would pass 65535 the measurement stops with TERMINATED BECAUSE OF OVERFLOW.

**There is one exception, and it can falsify a spectrum.** If the first channel to overflow is one of 9 to 13 in the 1.5 MeV range (5 or 6 in the 3 MeV range), the program notes it and goes on. The channel starts again from about 0, and **from then on no other overflow is noticed either.** These channels are about 45 to 75 keV, where the 60 keV line of Am-241 is. It was probably done on purpose, so that a strong americium source does not end the measurement. *I* A deep hole in the spectrum there is this effect.

## Spectrum record

Channels 0 and 1 are not channels: while a spectrum is stored or sent, this place holds the live time or clock time in ms.

## Time limits that are easy to miss

| What | Value |
|---|---|
| Stabilization warning | 4 h, wrong across a change of month |
| Channel overflow | 65535 counts stops the measurement |
| Peaks in one analysis | 20 |
