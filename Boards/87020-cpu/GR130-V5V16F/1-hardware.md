# CPU board hardware

## Chips

| Chip | Job |
|---|---|
| DS80C320 | CPU, 8051 type, 12 MHz crystal (the program's baud rates and timers fit 12 MHz) |
| AM27C010 (U3) | Program, 128 KB EPROM |
| DS1646-120 (U4) | 128 KB memory with a built-in clock and lithium battery |
| DS275 (U8) | RS-232 level converter |
| AD654 (U17) | Battery voltage to frequency |
| MAX749 | Display contrast voltage |
| MAX757, MAX777, MAX667 | Power supplies |
| MAX708 | Reset |
| 74HC148 (U12) | Joystick encoder |
| 74HC573, 574, 138, 175, 00 | Address latch, output latches, decoding |

*P.* The jobs of the power chips and the logic are from their data sheets, not traced.

## CPU pins

| Pin | Use | Evidence |
|---|---|---|
| P1.0 | Sound | *F: A106* |
| P1.2, P1.3 | Serial 1, to the measuring processor, 375 kbaud | *F: A22A* |
| P1.4, P1.5 | Select what the outside address space reaches, see below | *F: A77F to A78E* |
| P1.6, P1.7 | Which joystick direction: 0 left, 1 right, 2 down, 3 up | *F: 9E68* |
| P3.0, P3.1 | Serial 0, RS-232, 9600 baud | *F: A185* |
| P3.2 | Gates timer 0, used for live time. Driven by the measuring side | *F: 9EC6*, source *I* |
| P3.3 | Low while the joystick is pressed | *F: 9E68, 15E1* |
| P3.4 | Measuring processor ready | *F: 8652*, meaning *I* |
| P3.5 | Battery frequency | *F: A341* |

| P1.4 | P1.5 | MOVX reaches |
|---|---|---|
| 1 | 1 | DS1646 memory |
| 1 | 0 | LCD controller (SED1335 type) |
| 0 | 0 | Latch 0 |
| 0 | 1 | Latch 1 |

## Latch 0 (copy in internal RAM 2Dh)

| Bit | Use |
|---|---|
| 0 | Data for the gain setting |
| 1 | EPROM bank |
| 2 | Memory bank (A16 of the DS1646) |
| 3 | Reset of the measuring processor |
| 4 | Clock for the gain setting |
| 5, 6 | Contrast up and down |
| 7 | Always 1 |

## Latch 1 (copy in internal RAM 47h)

| Bit | Use |
|---|---|
| 4 | 0 while the processor sleeps, 1 when awake. What it switches is not known. *F: 1AC0, 1AEA* |
| 5 | 100 ms pulse, range relay to 1.5 MeV |
| 6 | **Screen light.** *F: A310, M 4.1.4* |
| 7 | 100 ms pulse, range relay to 3 MeV |

Which relay pulse belongs to which range follows from the program, not from the relay. *I*

## Memory

| Memory bank | Address | Contents |
|---|---|---|
| 0 | 0000 to FDE7 | Stored spectra, survey and dose records |
| 1 | 0003 to 4FFF | Working variables, spectrum at 0005, record table at 2583 |
| 1 | E000 up | Nuclide library |
| 1 | FE00 to FE49 | Settings, 74 bytes |
| 1 | FFF8 to FFFF | Clock |
