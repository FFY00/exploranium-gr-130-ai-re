# Research

**[Recordings of unit 1475 from 2024](unit-1475-2024/README.md)**, the first data from a real instrument here.

## On the web

Searched on 2026-12-24. Little is public.

| Source | What it has |
|---|---|
| [GR-130 miniSPEC manual](https://manualzilla.com/doc/5943327/gr-130-minispec) | The same manual, rev 15.1 for 5V15 |
| [GR-135 system manual](https://www.aseg.org.au/public/200/files/digital-library-files/gr-135.pdf) | The successor. It says that the GR-135 replaces the GR-130 |
| [GR-135 Plus](https://cbrnetechindex.com/p/6220/Leidos/EXPLORANIUM-GR-135-Plus-Identifier) | Later model, sold by Leidos |
| [DS87C520 data sheet](https://www.pjrc.com/tech/8051/DS83C520-DS87C520.pdf) | The measuring processor, with the lock bits and the reading mode |

| [SpecUtils source](https://github.com/sandialabs/SpecUtils/blob/master/src/SpecFile_gr135.cpp) | Reads GR-130 records in InterSpec and Cambio. [Wrong energies](../Communication/serial-port/README.md#getting-data-out) |
| [KD5HM GPS logger](https://www.wataugaskies.net/rad/GPS-DL/gps-dl.php) | Arduino logger for survey data. Source of the TTL level note |
| [Forum thread, 2024](https://www.gammaspectacular.com/phpBB3/viewtopic.php?t=1198) | Unit 1475 with SpecView, and the adapter that failed |
| RadSafe, 2010: [1](http://health.phys.iit.edu/archives/2010-June/028842.html), [2](http://health.phys.iit.edu/archives/2010-June/028851.html) | "Slave error" after a shock |

No schematic, no service manual, no teardown with chip details and no other firmware dump was found.

The rest of this page was read through a tool that summarizes pages. **Check a number at its source before you rely on it.**

## Measured performance

| Quantity | Value |
|---|---|
| Crystal | 38 × 38 × 51 mm, 74 cm³ |
| Cs-137, 1 MBq at 1 m | 80 counts/s |
| Typical background | 52 counts/s in all, 1.2 counts/s from 599 to 725 keV |

Source: [HPA-RPD-044](https://assets.publishing.service.gov.uk/government/uploads/system/uploads/attachment_data/file/340106/HPA-RPD-044_for_website.pdf). The background is a quick health check for any unit: a count rate far below it points to a weak detector or too little gain. *I*

## Real spectra from serial 9955

[NRC ML050330404](https://www.nrc.gov/docs/ML0503/ML050330404.pdf) prints nine spectra channel by channel: background, Cs-137 in sand, and Cs-137 and Co-60 button sources. "Channel 1" is 9, 18 and 27 for 600, 1200 and 1800 s, which is exactly the high half of the live time in ms. So the live time is where [the record format](../Communication/serial-port/README.md#record-header-47-bytes) says. All values were read from the scan for [the test with the firmware](../Boards/87020-cpu/GR130-V5V16F/4-firmware.md#test-with-real-spectra), and the nine column sums agree exactly with the sums printed in the report.

Sensitivity in that report:

| | |
|---|---|
| Cs-137 in soil, about 24 counts per minute for 1 pCi/g | Detection limit 0.83, 0.66 and 0.42 pCi/g in 10, 20 and 30 minutes |
| Cs-137 button, 0.713 µCi, 12 inches away, 20 minutes | 6440 net counts |
| Co-60 button, 0.573 µCi, 12 inches away, 20 minutes | 2221 net counts at 1332 keV |

A button source of known activity at 12 inches makes a good health check: compare your counts with these.

## Versions and serial numbers seen

| Version | Serial number | Where |
|---|---|---|
| 3.10 | 9849 | Sample data in SpecView 4.0, 1998 |
| 4.04 | 9999 | Sample data in SpecView 3.2, 1999. Probably a test number |
| 4.15G | 1099 | [Swedish site survey](https://skb.com/publication/20306/P-03-26webb.pdf), BGO crystal |
| 5.15 | 1502 | Dump |
| 5.16F | 1475 | Dump |
| Not given | 9955, [9676](https://gisera.csiro.au/wp-content/uploads/2018/01/A.1.1.1-Talinga-February-2010.pdf) | Reports |

## Who made it

The calibration block in both dumps says "EXPLORANIUM (c) ENVI BRNO". *F: FF12* SAIC Canada [bought Exploranium in December 2003](https://www.lexpert.ca/big-deals/saic-canada-purchases-exploranium/345573). [Georadis in Brno](https://spekom.pl/rsi-inc-georadic) continued with similar instruments in 2006 and offered to look at a broken GR-130 in 2010, so it may know the measuring processor's program. That Envi and Georadis are linked is not confirmed. *I* [Radiation Monitor Services](https://www.radiationmonitor.ca/services.html) in Ontario still lists GR-130 repair.
