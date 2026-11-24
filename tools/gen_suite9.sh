#!/usr/bin/env bash
# Idea 191: the types of the preliminary tests 13, 15, 24 (rural; 15 and 24 with frequent visits) and 11, which the other
# suites lack. Seed = 9000 + running number; b and c of each type with rural villages.
cd "$(dirname "$0")/.."
mkdir -p gen9
g() { # name seed n q urban spread daily villages
    python3 tools/gen.py --model real --visits frequent --seed $2 --n $3 --q $4 --k N --urban $5 --spread $6 --daily $7 --villages $8 -o gen9/$1.in 2>/dev/null && echo "$1 generated"
}
g s13a 9001 599 33 0.1 normal    0.12 0 & g s13b 9002 580 32 0.1 normal    0.12 4 & g s13c 9003 620 34 0.1 normal    0.12 4 & wait
g s15a 9004 443 30 0.1 normal    0.25 0 & g s15b 9005 430 29 0.1 normal    0.25 4 & g s15c 9006 460 31 0.1 normal    0.25 4 & wait
g s24a 9007 1263 39 0.06 normal  0.25 0 & g s24b 9008 1230 38 0.06 normal  0.25 4 & g s24c 9009 1300 40 0.06 normal  0.25 4 & wait
g s11a 9010 526 33 0.5 scattered 0.12 0 & g s11b 9011 510 32 0.5 scattered 0.12 0 & g s11c 9012 540 34 0.5 scattered 0.12 0 & wait
