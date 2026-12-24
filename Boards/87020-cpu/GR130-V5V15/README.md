# GR-130 CPU program 5.15

From unit 1502. Almost the same as [5.16F](../GR130-V5V16F/README.md), whose pages apply here too. [listings](listings) has its own disassembly and pseudo-C with the same names. It passes the same 11 emulator checks.

## Differences, found by comparing the pseudo-C of both

| | 5.15 | 5.16F |
|---|---|---|
| Built-in library | "DEFAULT LIBRARY", 8 nuclides | "FBI", 19 nuclides |
| Peak width check | Skipped below 90 keV | Skipped below 160 keV |
| Peaks at 140 to 160 keV | Normal error check | Always accepted |
| Sound in ANALYSIS | Follows the setting | Never |
| Geiger dose without pulses | Taken from the polynomial | 0, and the NaI value is shown |
| Version text | 5.15 | 5.16F |

There is also a small index correction in the nuclide code.

**"F" stands for FBI**: 5.16F is a special version made for the FBI. This comes from a company that services the GR-130, by e-mail to the owner in 2024, and the library name agrees. It is not a general bug-fix release: a user who wants the library of 5.15 can [upload it](../../../Communication/serial-port/README.md) instead of changing chips.

## Addresses

| Address in 5.16F | In 5.15 |
|---|---|
| Up to 5F56 | up to 11 higher (50F8 becomes 5103) |
| From 71D3 | 14 lower (71D3 becomes 71C5) |
| Runtime library, first bank | 234 lower |
| Runtime library, second bank | 98 lower |

![Screens of 5.15 in the emulator](images/screens.png)
