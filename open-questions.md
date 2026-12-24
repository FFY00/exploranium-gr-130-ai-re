# Open questions

## Most useful first

| Question | How to answer it |
|---|---|
| **What does the measuring processor do?** Dead time, pile-up, Geiger counting and the ADC are all inside it | Read the DS87C520 on board 87021, if it is not locked. [How, and the risk](Boards/87021-processor/README.md#reading-the-program) |
| **Do the serial programs work on a real instrument?** | Plan, step 3 |
| Do the bottom pins and jack match the photo notes? | Plan, step 1 |
| Is unit 1475's detector still drifting? Its gain ran out in 2024 and was set again with P4 | Plan, step 4 |
| What happens on the 87030 board, and what do its trimmers other than P4 do? | Trace it from sharp photos of both sides |
| Which relay state is which range? | Watch the peak move when the range changes |
| What was different in the other versions? 3.10, 4.04 and 4.15G are known to have existed | More dumps |
| What does a `.spe` file of SpecView 4.0 really contain? | Run "Save in IAEA format" under Windows |
| What switches the unit off after 2.5 minutes, and what does bit 4 of latch 1 do? *F: A5C6* | Trace the power circuit of board 87020 |
| What do the models M and G, and the Geiger tubes GM-A and GM-B, change in the program? | No dump known. Both dumps are GM-B |

## Measurement plan

**Never open the unit with batteries in it, except where a step says so: the photomultiplier has high voltage.**

1. **Off, batteries out.** With a meter, find which ring of the COM jack and which bottom pin are connected to ground, and which carry TD.
2. **On, closed.** Note the version, the serial number, the clock, SET UP values, and if "DEFAULT LOADED" appears.
3. **PC connected**, with an adapter for real RS-232 levels ([why](Communication/serial-port/README.md#wrong-data-a9-a9-a9-a9)). Do these in order, because the first two change nothing on the instrument:
   1. `capture`, with DATA MEMORY > DUMP or OUTPUT SPECTRUM. Decode it.
   2. `version`, then `get`, in REMOTE. **Keep the saved settings file.**
   3. Only then `library`, if you want another library.
4. **Stabilize** with the Cs-137 source, and also try the [service mode](Boards/87020-cpu/GR130-V5V16F/2-operation.md#service-mode-for-the-gain) with a PC capturing. Note the gain, peak and width. Compare with 220 and 8.3 % from January 2023, before the repair, and with 6.3 % on the crystal label.
5. **Analysis with Cs-137**, 60 s, then without a source. This tests the peak search on real data, including whether 5.16F shows a false peak at about 140 to 160 keV.

Please send the captured files. They would be the first check with data from the instrument itself.
