#!/usr/bin/env bash
# Idea 194: 16 further instances of the judge types 11-15 (new generator seeds) for the confirmation of the small-N knobs.
cd "$(dirname "$0")/.."
mkdir -p gen11
g() { # name seed n q k urban spread visits daily villages
    python3 tools/gen.py --model real --seed $2 --n $3 --q $4 --k $5 --urban $6 --spread $7 --visits $8 --daily $9 --villages ${10} -o gen11/$1.in 2>/dev/null && echo "$1 generated"
}
g w11a 31101 500 32 N 0.5 scattered frequent 0.12 0 & g w11b 31102 545 33 N 0.5 scattered frequent 0.12 0 & g w11c 31103 580 34 N 0.5 scattered frequent 0.12 0 & wait
g w12a 31201 455 27 11 0.9 normal rare 0.12 0 & g w12b 31202 470 28 11 0.9 normal rare 0.12 0 & g w12c 31203 490 26 12 0.9 normal rare 0.12 0 & g w12d 31204 435 27 10 0.9 normal rare 0.12 0 & wait
g w13a 31301 590 33 N 0.1 normal frequent 0.12 0 & g w13b 31302 605 32 N 0.1 normal frequent 0.12 4 & g w13c 31303 630 34 N 0.1 normal frequent 0.12 4 & wait
g w14a 31401 450 32 N 0.5 grouped frequent 0.12 0 & g w14b 31402 465 31 N 0.5 grouped frequent 0.12 0 & g w14c 31403 480 33 N 0.5 grouped frequent 0.12 0 & wait
g w15a 31501 435 30 N 0.1 normal frequent 0.25 0 & g w15b 31502 450 31 N 0.1 normal frequent 0.25 4 & g w15c 31503 460 29 N 0.1 normal frequent 0.25 4 & wait
