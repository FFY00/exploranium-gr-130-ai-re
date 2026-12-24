# Troubleshooting

## Messages

| Message | Cause in the program | What to do |
|---|---|---|
| **ERROR #1, SWITCH OFF !** | The measuring processor did not answer correctly at start, or once during a measurement. There is no retry. *F: 00D5, 71D3, E* | Try fresh batteries first. Then press the boards together: [advice from Georadis](http://health.phys.iit.edu/archives/2010-June/028842.html) for a dropped GR-130. **Batteries out first, and mind the high voltage** |
| ERROR #2 | **Never shown.** The text and "RAM TEST" are in the chip, but no code uses them. *F: AB70* | A bad memory chip will show itself as "DEFAULT LOADED" or strange settings instead |
| ERR 3 | SURVEY sees fewer than 2 counts per second. *F: 50F8, E* | Even background gives far more, so check the high voltage and the detector |
| GAIN ERROR #4! | The gain needed is outside 10 to 250. *F: 71D3* | See below |
| CANNOT FIND Cs-137 | No suitable peak near the expected place. Remote error 5. *F: 100D5, E* | Put the Cs-137 source on the head and repeat |
| LOW BATTERY! | Battery reading at the bottom of the scale. *E* | Replace or charge |
| MEMORY FULL, or "MF" in SURVEY | Records reached the end of the memory. SURVEY goes on without storing | DUMP, then ERASE |
| OVF in SURVEY | More counts than the fixed chart range. *M 4.9.1.3* | Set CHART RANGE to AUTO |
| NaI DETECTOR OVERLOAD, OVLD, noGM | The dose rate is too high for the crystal, so the total is not correct. noGM: no Geiger tube value to use instead | **Move away from the source** |
| TERMINATED BECAUSE OF OVERFLOW | A channel reached 65535 counts. *F: 231A* | Measure for a shorter time |
| STAB-TIMEOUT exceeded | More than 4 h since the last stabilization, or never done | Stabilize, or press on |

## Stabilization fails or energies are wrong

The [calibration guide](../../../Calibration/README.md) leads through all of this step by step.

Stabilization puts the 662 keV peak at channel 110 (1.5 MeV range) or 55 (3 MeV range) by changing the electronic gain:

new gain = (122 + gain) × target ÷ measured peak − 122

The result must be 10 to 250. So the electronics can correct the total gain by a factor of about 2.8 from end to end. When the detector has drifted further, only the P4 trimmer on the [87030 board](../../87030-mca/README.md) helps.

1. Repeat with only a Cs-137 source close to the head. Another nuclide can cause the same error.
2. Read the gain shown at the end. **Near 128 is healthy. Near 250 means the detector is getting weak.** A healthy unit [showed 119 to 123 and a width of about 7 %](4-firmware.md#against-the-display-of-a-real-instrument) in 2004. Unit 1475 was at 220 and 8.3 %.
3. If error #4 stays, adjust the coarse gain. **This worked on unit 1475 in July 2024.** The steps come from a company that services the GR-130, by e-mail to the owner in 2024:
   1. MAINTENANCE > DEFAULT, to start from the factory values. **This erases stored data**, so DUMP first.
   2. Switch off, take the outer can off, put the batteries in, switch on. **Keep away from the photomultiplier's high voltage.**
   3. Measure Cs-137 for 30 s in ANALYSIS. In SEE SPECTRUM, move the cursor to 662 keV.
   4. Mark the position of P4 on the [87030 board](../../87030-mca/README.md). It is beside the mu-metal cover.
   5. Turn P4 a little and measure again, until the 662 keV peak is at the cursor.
   6. Stabilize. It should pass now, and the gain shown should be near 128.

   **Possibly easier:** the [hidden service mode](2-operation.md#service-mode-for-the-gain) sends the gain to a PC after each pass, so you can see the effect of P4 without starting over. Not tried on a real instrument.

## DEFAULT LOADED at every start

The settings, the library and the clock live in the DS1646, which has a lithium cell inside. When it is empty, the check of the memory fails at each start and the program loads its defaults. *F: 01EF to 02AC*

**The factory calibration is not lost.** The energy and dose constants are also in the program chip and are copied back with the defaults. *F: 1690* You lose stored data, your settings, an uploaded library, the clock and the last gain. Stabilize again after that.

The DS1646 is out of production, and used ones are often old. A user on the GammaSpectrometry list found a chip dated 1996 still working in 2015.

## Buttons or screen

- **For the light, keep DOWN pressed for 3 s while switching on.** It cannot be turned on later, and not below 2 V (the manual says 2.2 V). *F: 01F1, M 4.1.4*
- Display too pale or too dark: LEFT and RIGHT in a menu change the contrast, during the first minute after switching on. *M 3.4* The two ends are 25 and 39. *E*
- From 1 minute after switching on, the processor sleeps whenever a menu waits for a button. A press wakes it. The manual says that the unit switches itself off after 2.5 minutes. The program has no code for that, so a circuit must do it. *F: 1ABC, E*
