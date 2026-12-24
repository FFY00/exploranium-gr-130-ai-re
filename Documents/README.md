# Documents

The documents are not copied here. The main one is the **GR-130 miniSPEC User Manual, part 87010, rev 15.1, July 2001**, for software 5V15.

## Where the program disagrees with the manual

| Manual | Program |
|---|---|
| Stabilization warning after 60 minutes | 4 hours, and wrong across a change of month |
| REMOTE waits 60 s | 25 s |
| ERROR #2 for a failed memory test | Never shown |
| Header bytes 33 to 47 are spare | The first 12 hold the energy calibration |
| Settings list (C.5): the region starts are listed twice | The second list is the region **ends** |
| Remote mode is described in "Section D" | There is no such section. [Described here](../Communication/serial-port/README.md#remote-mode) |

## Models, from the manual

| Model | Difference |
|---|---|
| GR-130 | NaI crystal only |
| GR-130 +GM | With Geiger tube, dose up to about 1 R/h |
| GR-130M | Medical, other ranges (up to 750 keV) and library |
| GR-130G | Geophysical, NaI or BGO crystal |

## Other papers in the collection

GR-130 COM port guide by KD5HM (2015), a mailing list discussion about the memory chip (2015), a note on the gain trimmer, and the manuals of the GR-100, GR-101, GR-135, GR-320, GR-526, KT-9, 526mLINK and Explore 4.
