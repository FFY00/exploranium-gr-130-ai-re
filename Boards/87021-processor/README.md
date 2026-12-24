# 87021, "SPU", the measuring processor

The board says "EXPLORANIUM GR-130 SPU REV.F". It joins the two side boards and counts everything that is measured.

![Component side of the SPU board, unit 1475](../../Hardware/images/unit-1475-87021-spu.jpg)

| Part | Marking | Job |
|---|---|---|
| U1 | **DS87C520**-MCL, date code 0131 | 8051 type processor with 16 KB of program inside. Same family as the CPU board's chip |
| XTAL1 | 12.000 MHz | |
| U2 | 74HC221 | Two pulse shapers |
| U3 | 74HC74 | Two flip-flops |
| U4 | 74HC00 | Gates |
| U5 | Maxim, 8 pins, looks like MAX941 | Comparator. It sits next to NEG, so it probably turns Geiger pulses into clean ones. *I* |
| POS, NEG | Red and black wires | Geiger tube |
| J1, J2 | 16 pins each | To the two side boards |

*P: 2026-12-24.* This fits what the CPU's program expects: a chip with a second serial port on P1.2 and P1.3 like its own, 12 MHz (which gives the 375 kbaud), and 1 KB of internal memory, enough for a spectrum of 512 bytes.

**Its program has not been read.** That is the biggest gap in this project. What it does is known only from the outside: [the protocol](../87020-cpu/GR130-V5V16F/5-serial-protocol.md).

## Reading the program

The chip is a one-time programmable type and is **soldered in, with no socket**. The data sheet describes four protection levels:

| Level | Can the program be read? |
|---|---|
| 1, no lock bits | Yes. If the encryption table was used, the result is scrambled |
| 2 | Yes, the same |
| 3 and 4 | No |

Nobody knows yet which level this one has. The way to find out:

1. The chip has to come off the board. In place, the other chips would fight the programmer for the pins. **There is no spare, and no copy of the program is known**, so this is a job for a good desoldering station. Fit a socket afterwards.
2. Use a programmer that lists the **DS87C520**. Do not choose a similar 87C52: the size and the checks differ.
3. Check the signature first: DAh, 20h, 01h at 30h, 31h, 60h. Wrong values mean a bad contact or a wrong setting.
4. **Only use "Read".** Never "Program", "Erase", "Lock", or an automatic sequence. Reading uses 5 V on every pin. The 12.75 V on EA/VPP is only for writing, and a wrong write is permanent.
5. Read twice and compare. A result of all FFh or all 00h probably means that it is locked. A 64 byte pattern repeated through empty areas means that the encryption table was used, and it can then often be worked out.
