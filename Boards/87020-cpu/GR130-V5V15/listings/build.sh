#!/bin/sh
# Rebuild program.asm and program.pseudo.c from the dump.
cd "$(dirname "$0")" || exit 1
T=../../../../Tools; R=../../../../Firmware/GR130-87020-U3-5V15-1502.bin
O="--names names.txt --entry 0 B 13 1B 23 2B 33 3B 43 4B 53 5B 63 80 B1 10004 100D5 1110F 10000 1FE00 1FE03 3D9 A86 1959 1B66 2690 2D5A 35E2 3859 3A83 3BDC 5103 5F61 71C5 7A70 7D27 7D45 8040 8171 8E9D 90FB 91AE 3383 3165 990E 9A4C 9E5A 9E83 E405 --inline E2E2=4 11F5A=4 11F8B=4 --ccase E3EB"
python3 $T/m8051dis.py $R program.asm $O
python3 $T/m8051lift.py $R program.pseudo.c --rt runtime.txt $O --skip D916-F107 1199E-1219D
