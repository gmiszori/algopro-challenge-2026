#!/usr/bin/env bash
# Generate the suite instances of idea 017 (+ g14, g19 grouped, 2026-11-20) into gen/ (reproducible; seed = judge test number).
cd "$(dirname "$0")/.."
mkdir -p gen
g() { # name seed n q k urban spread windows visits
    local s=$(date +%s)
    python3 tools/gen.py --seed $2 --n $3 --q $4 --k $5 --urban $6 --spread $7 --windows $8 --visits $9 -o gen/$1.in
    echo "$1 generated in $(( $(date +%s) - s )) s"
}
g g01_mixed_many          1  40   20 N     0.5 normal    many     rare
g g07_urban_afternoon_k   7  110  29 small 0.9 normal    afternoon frequent
g g11_mixed_scattered     11 520  33 N     0.5 scattered standard frequent
g g14_mixed_grouped       14 458  32 N     0.5 grouped   standard frequent
g g17_urban               17 830  37 N     0.9 normal    standard frequent
g g19_mixed_grouped       19 808  34 N     0.5 grouped   standard frequent
g g20_urban_many          20 980  33 N     0.9 normal    many     frequent
g g21_mixed_scattered_k   21 1420 38 small 0.5 scattered standard frequent
g g22_urban_many          22 1350 40 N     0.9 normal    many     frequent
g g23_rural_rare          23 1430 37 N     0.1 normal    standard rare
g g25_rural_afternoon     25 1236 38 N     0.1 normal    afternoon frequent
