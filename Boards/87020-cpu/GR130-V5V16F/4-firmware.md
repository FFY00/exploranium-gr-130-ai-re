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

5.16F skips the width check below 160 keV, and always accepts peaks from 140 to 160 keV. This looks made for Tc-99m or for U-235, but it also lets false peaks through: with a plain simulated Cs-137 spectrum 5.16F lists an extra "142 keV" peak that 5.15 does not. *E* The same happens with a [real spectrum of unit 1475](../../../Research/unit-1475-2024/README.md#peaks-and-names).

## Nuclide identification *F: 2D50*

The library is worked through **from top to bottom**. Each entry has up to five lines, how many must be found, and how many leading ones count for that.

- A peak matches a line within ±15 % below 100 keV, ±4 % from 100 to 300 keV, and ±3 % above. From 2000 keV the upper limit is twice as wide.
- A **negative** energy is a line that must be present. With several negative lines in one entry, only the last one decides.
- **Peaks used by one nuclide are not offered to later ones.** So the order in the library changes the result.
- What is left over is shown as "N.I." (not identified).
- **5.15 has a mistake here, and 5.16F does not.** When a line that does not count toward the needed number was found, the next search can wipe its note, and the program then takes the lowest peak instead. The areas in the list are then wrong, and a peak can be used by a later nuclide too. *F: 2E27 in 5.16F, 2E31 in 5.15, E*
- The list is sorted by area, not by certainty.

Practical meaning: the instrument answers "which library entries can explain these peaks", not "what is this". A nuclide that is not in the library can be shown under another name with lines in the same windows. The factory library of 5.16F can even [show iodine-131 as plutonium](../../../Library/README.md#watch-out-with-the-factory-library-fbi).

## Test with real spectra

**The program in the emulator gives the same results as a real GR-130 did.** [real_spectra.py](tools/real_spectra.py) hands real spectra to the firmware as if the measuring processor had sent them, and reads the screens. *E*

### Against the display of a real instrument

A [report from 2004](https://www.nrc.gov/docs/ML0503/ML050330404.pdf) prints nine spectra of serial number 9955, and its data sheets say what the instrument showed. Both 5.15 and 5.16F were given the same counts.

| Spectrum | The real screen, 2004 | Firmware in the emulator |
|---|---|---|
| Sand, 600 s | 94 N.I. | 93 N.I. |
| Sand, 1200 s | 92 N.I. | 91 N.I. |
| Sand, 1800 s | 89 N.I. | 89 N.I. |
| Cs-137 in sand, 600 s | 92 N.I. | 92 N.I. |
| | **658 Cs-137, 675 counts, 5.2 %** | **657 Cs-137, 675 counts, 5.2 %** |
| | 1493 K-40 | Only at a slightly larger expected width, see below |
| Cs-137 in sand, 1200 s | 93 N.I. | 92 N.I. |
| | 659 Cs-137, 1467 counts, 6.0 % | 659 Cs-137, 1459 counts, 6.0 % |
| Cs-137 in sand, 1800 s | 92 N.I. | 91 N.I. |
| | 659 Cs-137, 2376 counts, 5.7 % | 658 Cs-137, 2147 counts, 5.7 % |

What to keep in mind:

- **The energy calibration of 9955 is not known.** It was set so that the three peaks of the fourth spectrum come out right. So the energies there prove nothing, but the counts, the widths, the other five spectra, and the fact that no extra peaks appear are independent.
- The 1200 s and 1800 s counts in the report are rounded to 2 and 3 counts, [because of SpecView](../../../Software/README.md#what-specview-does-with-the-data). This can explain the larger differences there. *I*
- In the fourth spectrum both peaks lie at the edge of the width rule. Cs-137 is kept with an expected width up to 6.96 %, and K-40 from 7.03 %. The sheet says 7.0 %. The real unit showed both, so its program or calibration differs a little. Its version is not known.
- The printed table has zeros for channels 253 to 255.

With the button sources, the firmware names Cs-137 and Co-60 correctly. The sheets do not say what the real unit showed.

The same sheets show **seven good stabilizations of a healthy unit: peak at channel 109.2 to 110.5, width 6.8 to 7.1 %, gain 119 to 123.** This confirms the target of 110.

### Thorium and cobalt

SpecView 4.0 contains two spectra of serial 9849 from 1998 (3 MeV range).

| Source | Peaks found, keV | Name shown |
|---|---|---|
| Co-57, 30 s, 6891 counts | 49, 119 | N.I. |
| Th-232 with daughters, 100 s, 167924 counts | 90, 233, 325, 584, 724, 1588, 2130, 2620 | **Th-232**, and N.I. for the rest |

![Screens of 5.16F with the two real spectra](images/real-spectra.png)

- The thorium result is right. The lines at 239, 583, 727, 1588 and 2614 keV are all found, 2614 with a width of 3.4 %. 5.15 finds the same nuclide.
- Cobalt is missed by 1 keV: the library line is 125 keV and the window begins at 120.
- The double line at 911 and 969 keV is too wide for one peak and is not listed. *I*

All this tests the part after the measuring processor. The stabilization has not seen real data. [Recordings of unit 1475](../../../Research/unit-1475-2024/README.md) add 70 spectra with Cs-137, and survey and dose values.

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

Counts ÷ live time, so dead time is corrected. Below 2 cps it shows "ERR 3" and keeps measuring, and the message goes away when counts return. *E*

- The bar and the curve show the last 60 values. The scale can be fixed or automatic.
- **Audio:** the clicks begin when the average of eleven 50 ms counts exceeds a level. With AUDIO "ON" the level is the background of the first period plus two times its square root, and with a number it is that count rate. The pitch rises with the rate. *F: 548B to 5EB1*

## Counting in ANALYSIS *F: 231A*

Each second the measuring processor hands over a block of 256 channels, and the program adds it up. When a channel would pass 65535 the measurement stops with TERMINATED BECAUSE OF OVERFLOW.

**There is one exception, and it can falsify a spectrum.** If the first channel to overflow is one of 9 to 13 in the 1.5 MeV range (5 or 6 in the 3 MeV range), the program notes it and goes on. The channel starts again from about 0, and **from then on no other overflow is noticed either.** A simulated strong Am-241 source ran to the end without a message, and a Cs-137 source of the same strength was stopped. *E* These channels are about 45 to 75 keV, where the 60 keV line of Am-241 is. It was probably done on purpose, so that a strong americium source does not end the measurement. *I* A deep hole in the spectrum there is this effect.

## Spectrum record

Channels 0 and 1 are not channels: while a spectrum is stored or sent, this place holds the live time or clock time in ms.

## Time limits that are easy to miss

| What | Value |
|---|---|
| Stabilization warning | 4 h, wrong across a change of month |
| Channel overflow | 65535 counts stops the measurement |
| Survey to memory, 1 s samples | Memory is full after about 4 h 33 min. The screen shows "MF" and goes on without storing. *E* |
| Peaks in one analysis | 20 |
