# Tools

| Tool | Use |
|---|---|
| [m8051dis.py](m8051dis.py) | Disassembler for banked 8051 programs, follows the code and names |
| [m8051lift.py](m8051lift.py) | Turns that into C-like text. **Pseudo-C: made for reading, it does not compile** |
| [blast.py](blast.py) | Unpacks PKWARE "implode" data, as in Exploranium's older installers |
| [installshield.py](installshield.py) | Unpacks InstallShield 3 and 5 archives |
| [labview.py](labview.py) | Unpacks the modules inside a program built with LabVIEW 5 or 7 |

`build.sh` in each `listings` folder shows how the first two are used. Tools for the instrument itself: [calibration](../Calibration/README.md) and [nuclide libraries](../Library/README.md). The emulator is with [the CPU program](../Boards/87020-cpu/GR130-V5V16F/README.md#run-it), and the serial port programs are in [Communication](../Communication/serial-port/README.md).
