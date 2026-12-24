# GR-130 CPU program 5.16F

An 8051 program written in Keil C, 128 KB in two banks, for the DS80C320 on [board 87020](../README.md). It is fully disassembled and turned into readable pseudo-C. The names in it are mine.

| Page | Contents |
|---|---|
| [1 Hardware](1-hardware.md) | Pins, latches, memory map |
| [2 Operation](2-operation.md) | Menus, and things the manual leaves out |
| [3 Troubleshooting](3-troubleshooting.md) | Messages, causes, checks |
| [4 Firmware](4-firmware.md) | How it stabilizes, finds peaks, names nuclides and calculates dose |
| [5 Serial protocol](5-serial-protocol.md) | The link to the measuring processor |
| [6 Reference](6-reference.md) | Calibration block, settings, library, addresses |
| [7 Data](7-data.md) | Every table, text and picture in the chip, with all settings values |
| [listings](listings) | `program.asm`, `program.pseudo.c`, names, and the script that makes them |

The PC link has [its own page](../../../Communication/serial-port/README.md). Marks such as *F: 1D0A* are explained in the [main README](../../../README.md#how-far-to-trust-a-statement).

## Run it

The emulator runs the unchanged firmware with a simulated display, joystick, clock, battery, serial port and radiation source. It needs Python with Pillow, and a C compiler.

```bash
python3 tools/scenarios.py
```

It checks 11 situations, and `tools/claims.py` checks 18 statements of these pages. Both firmware versions pass all of them. `tools/real_spectra.py` runs [eleven real spectra](4-firmware.md#test-with-real-spectra) through the program. `tools/random_test.py` presses random buttons with random sources, settings and faults. Twelve runs of 4 minutes found no crash or hang.

**Together these tests have run 96 % of the program**, not counting the compiler's library. The rest is mostly rare variants, such as counts above a million on the screen.

`tools/gr130.py` can also be used from Python to press buttons and read the screen.

![Screens of 5.16F in the emulator](images/screens.png)

**What this does and does not show:** the CPU's program, screens and calculations are the real ones. The spectra and the measuring processor's answers are made up, so nothing here says how well a real detector works. The letters come from the display controller's own character set, so I drew similar ones.
