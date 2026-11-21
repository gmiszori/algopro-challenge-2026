#!/usr/bin/env bash
# Realistic suite (idea 089): instances of the judge's big "normal" types with the visit, demand and priority model
# of the real tests (--model real) into gen2/. "Normal" visits (no frequency in the judge's table) are modelled as
# 12% daily customers, between the rare tests (none) and the frequent ones (20-28%). Seed = 100 + judge test.
cd "$(dirname "$0")/.."
mkdir -p gen2
g() { # name seed n q k urban spread windows visits daily
    python3 tools/gen.py --model real --daily ${10} --seed $2 --n $3 --q $4 --k $5 --urban $6 --spread $7 \
        --windows $8 --visits $9 -o gen2/$1.in 2>/dev/null && echo "$1 generated"
}
g r14_mixed_grouped       114 458  32 N     0.5 grouped   standard  frequent 0.12
g r16_mixed_scattered     116 856  32 N     0.5 scattered standard  frequent 0.12
g r17_urban               117 825  37 N     0.9 normal    standard  frequent 0.12
g r19_mixed_grouped       119 808  34 N     0.5 grouped   standard  frequent 0.12
g r20_urban_many          120 984  33 N     0.9 normal    many      frequent 0.12
g r21_mixed_scattered_k   121 1423 38 small 0.5 scattered standard  frequent 0.12
g r22_urban_many          122 1350 40 N     0.9 normal    many      frequent 0.12
g r25_rural_afternoon     125 1236 38 N     0.1 normal    afternoon frequent 0.12
