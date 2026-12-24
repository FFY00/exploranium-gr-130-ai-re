# 87030-21, detector amplifier and converter

Rev U in unit 1475. From photos only: no program and no schematic.

| Part | Probable job |
|---|---|
| AD8031, AD820 | Pulse amplifiers |
| MAX189 | 12 bit serial ADC |
| CD4094 (U3) | Shift register. The CPU board clocks 8 bits of gain into it. *F: A695*, link to this chip *I* |
| Relay | Range, 1.5 or 3 MeV. The CPU gives one of two 100 ms pulses. *F: A657, A676* |
| MAX667 | 5 V regulator |
| P4, next to the mu-metal can | **Coarse gain.** Turn it only when error #4 stays, see [here](../87020-cpu/GR130-V5V16F/3-troubleshooting.md#stabilization-fails-or-energies-are-wrong) |
| Test marks "10mV", "50mV" on the shield can | Not known |
| U2, U18 | Not readable in the photos |
