# GR-130 hardware

No schematic is known. Everything here is from photos, chip data and what the program does with each pin.

```mermaid
flowchart LR
  X[NaI crystal and<br/>photomultiplier] --> A[87030 board<br/>amplifier, gain, peak hold, ADC]
  G[Geiger tube, optional] --> B
  A --> B[87021 board, SPU<br/>DS87C520]
  B <-->|serial, 375 kbaud| C[87020 board<br/>DS80C320 CPU]
  C -->|gain setting, range relay| A
  C --> D[LCD 128x128, light]
  K[Joystick] --> C
  C <--> M[DS1646 memory and clock]
  C <--> P[RS-232 jack and bottom pins]
```

Both processors are 8051 types from Dallas. The CPU asks, and the measuring processor sends finished spectra. How the ADC on 87030 is connected to the measuring processor has not been traced.

| Board | Job | Page |
|---|---|---|
| ASSY 87020 | CPU, display, buttons, memory, clock, serial port, battery | [87020](../Boards/87020-cpu/README.md) |
| ASSY 87030-21 rev U | Pulse amplifier, gain, analog to digital converter, trimmers | [87030](../Boards/87030-mca/README.md) |
| ASSY 87021 (PCB 87021-99 rev F) | Measuring processor (DS87C520), Geiger tube input | [87021](../Boards/87021-processor/README.md) |

## Connectors

| Connector | Use |
|---|---|
| COM, 3.5 mm stereo jack behind the battery door | RS-232, 9600 baud. A user's guide measured about +7 V and −5 V. Which ring is which is not known |
| 3VDC, 2.5 mm power jack, + in the center | Charger, or a 2 to 5 V supply **with the batteries removed**. *M* |
| Three pins under the case | From left to right with the label readable: **GND, TD** (data out), **CH** (charger). From an annotated photo of another unit. **TD has TTL levels, not RS-232**, according to a [user's guide](https://www.wataugaskies.net/rad/GPS-DL/GPS-DL_DataLoggerGuide.pdf). Not measured here |

**Never connect the charger with alkaline batteries fitted.** They can leak and damage the instrument. *M*

## Power

- Two D cells. The program measures the voltage through a voltage-to-frequency converter. *F: A341*
- It shows LOW BATTERY and then switches off below **1.6 V (alkaline) or 2.0 V (NiCd)** for both cells together, in the program's own units. The volts are calculated from the table and have not been measured. *F: 044D, A35F*
- Hold UP to switch off. A 3, 2, 1 countdown appears, and letting go cancels it. *F: 15E1, E*
- High voltage for the photomultiplier is inside the instrument. **Do not touch the detector side of an open, powered unit.**
