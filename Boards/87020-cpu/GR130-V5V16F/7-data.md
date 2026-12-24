# Data in the program chip

Every byte of the 5.16F chip is accounted for on this page: code, texts, pictures, tables or empty. Addresses above FFFF are the second bank. Names such as `tab_magic` are the ones in the [listings](listings).

## Map

| Address | Contents |
|---|---|
| 00000 to 0AB5F | Program, with the formats and short texts of each function behind it |
| 0AB60 to 0B07E | Screen texts |
| 0B07F | `LUCINKAX206`. A copy at 2100 in the memory shows that the memory holds valid data. The start-up code compares it and loads the defaults if it differs. *F: 0214* |
| 0B08A to 0C3AA | [Pictures](#pictures) |
| 0C3AB to 0C618 | Program |
| 0C619 to 0CB51 | [Menus](#menus) |
| 0CB52 to 0D2FF | [Settings screens](#settings-screens) |
| 0D300 to 0D449 | Positions of the clock and region fields, texts of units and scales |
| 0D44A to 0D5EA | Built-in [library](6-reference.md#library-format) |
| 0D5EB to 0D9E8 | [Dose weights](#dose-weights) |
| 0DA00 to 0F1FF | Keil C51 library: floating point, long numbers, `sprintf`, `sscanf` |
| 0FF00 to 0FF93 | [Calibration of this instrument](6-reference.md#calibration-block) |
| 10010 to 1004B | [Width correction](#peak-search-filters) of the peak search |
| 1007B to 100D4 | Copy of the bank switch code |
| 100D5 to 11725 | Peak search |
| 117B1 to 11A08 | [Filters](#peak-search-filters) of the peak search |
| 11A00 to 121FF | Second copy of the floating point library |
| 1FE00 | Entry points of the second bank |
| 1FF00 to 1FFFF | The calibration block again, but as an empty template: "GR-130", "(c) ENVI BRNO", no numbers |
| everything else | FFh, empty |

The author is named as **ENVI, Brno**. *F: FF20, 1FF00*

## Never used

These show earlier versions of the program. *F*

| Address | What |
|---|---|
| 0A09C | Finds the largest 16 bit number in a list |
| 0A8CE | Puts the display's cursor at the start of the graphics page |
| 0AB70 | Texts "RAM TEST" and "ERROR #2" |
| 0B87A, 0BB18 | Titles "SET UP 5" and "ROI'S" |
| 0BD30 | Title **"ADC TEST"** |

## Menus

`tab_menu_screens` at C625 has a 3 byte pointer for each menu: 0 main, 1 maintenance, 2 analysis, 3 set up, 4 data memory, 5 the nuclide result list (built in memory at F000), 6 analysis of a stored spectrum.

A menu is a pointer to its title, the number of lines at byte 3, and then 29 bytes for each line:

| Byte of a line | Meaning |
|---|---|
| 0 | Number |
| 1, 2 | Column and row |
| 3 | Length |
| 4 to 20 | Text, ending in a zero |
| 21 | What it does: `T` go to a menu, `S` settings screen, `E` run a function |
| 22, 23 | T: line and menu. S: screen number. E: address of the function |
| 24 to 26 | Where to go afterwards: `T`, line, menu |
| 27, 28 | Second menu whose remembered line is changed, FFh = none |

## Settings screens

The first value of each list is the one that DEFAULT sets. "= n" is the number stored when it differs from the text.

| Setting | Address | Size | Values |
|---|---|---|---|
| **SURVEY** | | | |
| OUTPUT TO | FE2A | byte | **OFF** = 0, MEM = 1, PC = 2 |
| SAMPLE TIME s | FE26 | byte | **1**, 2, 3, 4, 5, 6, 7, 8, 9, 10, 20, 30, 40, 50, 60 |
| CHART RANGE | FE27 | word | **AUTO** = 0, 100, 200, 500, 1k = 1000, 2k = 2000, 5k = 5000, 10k = 10000, 20k = 20000, 50k = 50000 |
| AUDIO METER | FE29 | byte | **ON** = 1, 50, 100, 150, 200, 250, OFF = 0 |
| ALARM LEVEL | FE2B | word | **OFF** = 0, 100, 200, 250, 300, 350, 400, 450, 500, 600, 700, 1000, 2000, 5000, 9000 |
| **ANALYSIS** | | | |
| DISP MODE ch | FE07 | byte | **256** = 0, 128 = 1 |
| MEAS TIME s | FE01 | word | **30**, 40, 50, 60, 70, 80, 90, 100, 200, 300, 400, 500, 600, 1200, 1800, 3600, 5400, 10, 20 |
| MEAS MODE | FE03 | byte | **LIVE** = 0, CLOCK = 1 |
| RANGE MeV | FE04 | byte | **1.5** = 0, 3.0 = 1 |
| AUDIO | FE05 | byte | **OFF** = 0, ON = 1 |
| SAMPLING | FE06 | byte | **SINGLE** = 0, REP-MEM = 1, REP-PC = 2 |
| REP.TIME min | FE08 | word | **1**, 10, 20, 30, 40, 50, 60, 120 |
| **DOSE METER** | | | |
| OUTPUT TO | FE2F | byte | **OFF** = 0, PC = 1, MEM = 2 |
| MEAS UNIT | FE2E | byte | **Sv** = 2, R = 0, Gy = 1 |
| AVERAGE | FE30 | byte | **ON** = 1, OFF = 0 |
| SAMPLE TIME s | FE2D | byte | **1**, 2, 3, 4, 5, 6, 7, 8, 9, 10, 20, 30, 40, 50, 60 |
| AVER. TIME s | FE31 | byte | **5**, 10, 3 |
| CORRECTION % | FE38 | byte | **0** = 100, 5 = 105, 10 = 110, 15 = 115, 20 = 120, -20 = 80, -15 = 85, -10 = 90, -5 = 95 |
| ALARM LEVEL | FE32 | word | **OFF** = 0, 10 = 1, 20 = 2, 50 = 5, 100 = 10, 200 = 20, 500 = 50, 1000 = 100, 2000 = 200, 5000 = 500 |
| ALARM LEVEL | FE32 | word | **OFF** = 0, 0.10 = 1, 0.20 = 2, 0.50 = 5, 1.00 = 10, 2.00 = 20, 5.00 = 50, 10.0 = 100, 20.0 = 200, 50.0 = 500 |
| **BATTERY** | | | |
| BATTERY TYPE | FE49 | byte | **ALKALINE** = 0, NiCd = 1 |

The first ALARM LEVEL list, in µR/h, is shown for the unit R. The second, in µSv/h or µGy/h, is shown for Sv and Gy.

The CORRECTION list starts with 0 and jumps from 20 to −20. The last three analysis times, 5400, 10 and 20 s, also come after each other.

Each screen has a title and an item count at byte 6. An item takes 38 bytes: position, text, position and length of the value, pointer to the setting, number of values, pointer to the texts, pointer to the numbers, and a list that says which other items appear or vanish for each value.

## Pictures

First byte width in bytes, second byte height, then the rows.

![All pictures in the program](images/bitmaps.png)

## Dose weights

One word for each channel of the 3 MeV range (dose always measures there). Channels below 5 are not used, and channel 255 has weight 0.

| Channel | Energy of unit 1475, keV | R and Gy (D5EB) | Sv (D7E9) |
|---|---|---|---|
| 5 | 52 | 990 | 42 |
| 8 | 87 | 734 | 28 |
| 11 | 123 | 584 | 38 |
| 20 | 231 | 979 | 88 |
| 30 | 352 | 2052 | 202 |
| 55 | 662 | 5630 | 660 |
| 80 | 981 | 9450 | 1040 |
| 110 | 1376 | 14171 | 1358 |
| 150 | 1922 | 21596 | 1846 |
| 200 | 2638 | 35092 | 2144 |
| 254 | 3453 | 59937 | 2346 |

The weight rises with energy because one count of a high energy ray stands for more dose. The Sv table reaches much lower and flattens out, so Sv values are **not** simply Gy values times a constant. How the tables were made is not known.

## Peak search filters

The filter gets wider with energy. `tab_filter_no` at 1:190F gives the filter for each channel (channel ÷ 2 in the 3 MeV range):

| Filter | Channels | Smoothing, centre outward (÷ 10000) | First and second derivative | Width correction a, b, c |
|---|---|---|---|---|
| 0, 5 points | 0 to 42 | 5983, 1942, 67 | ÷ 10, ÷ 7 | -0.0060, 1.1161, -0.6862 |
| 1, 7 points | 43 to 76 | 3991, 2420, 540, 44 | ÷ 28, ÷ 42 | -0.0130, 1.2575, -1.5670 |
| 2, 9 points | 77 to 121 | 2994, 2260, 972, 238, 33 | ÷ 60, ÷ 462 | -0.0227, 1.4616, -2.8529 |
| 3, 11 points | 122 to 176 | 2396, 2001, 1166, 474, 135, 27 | ÷ 110, ÷ 429 | -0.0337, 1.7128, -4.5468 |
| 4, 13 points | 177 to 245 | 1997, 1762, 1211, 648, 270, 88, 22 | ÷ 182, ÷ 1001 | -0.0472, 2.0371, -6.7858 |

- The derivatives are Savitzky-Golay filters: straight weights −n to n for the first, a parabola for the second. Each row ends with its divisor. *F: 1:17B1, 1:183D*
- Smoothing makes peaks wider. The program takes that back out with FWHM = a·w² + b·w + c, w being the width measured on the smoothed peak. *F: 1:0010, 10FCC to 110C0*
- All these tables are the same in 5.15 and 5.16F.

## Other tables

| Address | Contents |
|---|---|
| 9B64 | Cursor step while a side button is held: 1, 1, 1, 1, 2, 2, 2, 2, 2, 4, 4, 4, 4, 4, 4, 8 |
| A35F | Battery converter pulse count (from 41h) to volts × 20: 61 down to 31 |
| A95A, A99E | Bit masks for drawing |
| CCC7 | Survey scales: auto, 100, 200, 500, 1000, 2000, 5000, 10000, 20000, 50000 |
| D310 | Clock fields: column, row, length, address, largest and smallest value, step |
| D340 | Region fields, the same way. Channels 2 to 254 |
| D376 | Vertical scale texts, 64 to 64k |
| D3C4 | nR/h, uR/h, mR/h, R/h, then the same for Sv and Gy, then without "/h" |
| D43C, D440 | First and last channel of each part of the spectrum: 0 to 254, 0 to 127, 64 to 191, 128 to 255 |

The voltage table means: low battery warning below 32 (1.6 V) for alkaline and below 40 (2.0 V) for NiCd, 2 cells in series each. *F: 9BDE*
