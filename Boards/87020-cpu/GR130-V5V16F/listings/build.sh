#!/bin/sh
# Rebuild program.asm and program.pseudo.c from the dump.
cd "$(dirname "$0")" || exit 1
T=../../../../Tools; R=../../../../Firmware/GR130-87020-U3-5V16F-1475.bin
O="--names names.txt --entry 0 B 13 1B 23 2B 33 3B 43 4B 53 5B 63 80 B1 10004 100D5 1110F 10000 1FE00 1FE03 03D9 0A86 1959 1B67 2686 2D50 35D7 384E 3A78 3BD1 50F8 5F56 71D3 7A7E 7D35 7D53 804E 817F 8EAB 9109 91BC 3378 315A 991C 9A5A 9E68 9E91 E4EF --inline E3CC=4 11FBC=4 11FED=4 --ccase E4D5"
python3 $T/m8051dis.py $R program.asm $O
python3 $T/m8051lift.py $R program.pseudo.c --rt runtime.txt $O --skip DA00-F1FF 11A00-121FF
