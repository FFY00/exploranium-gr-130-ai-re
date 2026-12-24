# Troubleshooting

## Messages

| Message | Cause in the program | What to do |
|---|---|---|
| **ERROR #1, SWITCH OFF !** | The measuring processor did not answer correctly at start, or once during a measurement. There is no retry. *F: 00D5, 71D3, E* | Try fresh batteries first, then the connectors between the boards |
| ERROR #2 | **Never shown.** The text and "RAM TEST" are in the chip, but no code uses them. *F: AB70* | A bad memory chip will show itself as "DEFAULT LOADED" or strange settings instead |
| ERROR #3 | Fewer than 2 counts in a survey sample. *F: 50F8* | Even background gives far more, so check the high voltage and the detector |
| GAIN ERROR #4! | The gain needed is outside 10 to 250. *F: 71D3* | See below |
| CANNOT FIND Cs-137 | No suitable peak near the expected place. Remote error 5. *F: 100D5, E* | Put the Cs-137 source on the head and repeat |
| LOW BATTERY! | Battery reading at the bottom of the scale. *E* | Replace or charge |
| MEMORY FULL | Records reached the end of the memory | DUMP, then ERASE |
| TERMINATED BECAUSE OF OVERFLOW | A channel reached 65535 counts. *F: 231A* | Measure for a shorter time |
| STAB-TIMEOUT exceeded | More than 4 h since the last stabilization, or never done | Stabilize, or press on |

## Stabilization fails or energies are wrong

Stabilization puts the 662 keV peak at channel 110 (1.5 MeV range) or 55 (3 MeV range) by changing the electronic gain:

new gain = (122 + gain) × target ÷ measured peak − 122

The result must be 10 to 250. So the electronics can correct the total gain by a factor of about 2.8 from end to end. When the detector has drifted further, only the P4 trimmer on the [87030 board](../../87030-mca/README.md) helps.

1. Repeat with only a Cs-137 source close to the head. Another nuclide can cause the same error.
2. Read the gain shown at the end. **Near 128 is healthy. Near 250 means the detector is getting weak.** Unit 1475 was at 220.
3. If error #4 stays: a note kept with the original files says to turn P4 while watching the 662 keV peak in ANALYSIS until it is in the right place, then stabilize. The unit is open and powered during this, so **keep away from the photomultiplier's high voltage**. The note names no torque or number of turns. Mark the original position first.

## DEFAULT LOADED at every start

The settings, the library and the clock live in the DS1646, which has a lithium cell inside. When it is empty, the check of the memory fails at each start and the program loads its defaults. *F: 01EF to 02AC*

**The factory calibration is not lost.** The energy and dose constants are also in the program chip and are copied back with the defaults. *F: 1690* You lose stored data, your settings, an uploaded library, the clock and the last gain. Stabilize again after that.

The DS1646 is out of production, and used ones are often old. A user on the GammaSpectrometry list found a chip dated 1996 still working in 2015.

## Buttons or screen

- Display dark but beeps: hold DOWN for the light, then change the contrast in the menu.
- The screen light goes out after a time and the processor sleeps. A press wakes it.
