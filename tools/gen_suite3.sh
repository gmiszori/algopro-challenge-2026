#!/usr/bin/env bash
# Screening sets made after the realistic suite (gen2/, gen_suite2.sh). Not committed (76-130 MB each), reproducible:
#   gen3/x19a-f   test-19 shape (N 808, Q 34, grouped), no villages (idea 102)
#   gen4/v191-3   test-19 shape with rural villages (idea 108)
#   gen5/w*       village versions of the realistic suite types 14, 17, 19-22 (idea 114)
#   gen6/y19a-f   test-19 shape with villages, urban share 0.15-0.48, daily share 0.25-0.45 (idea 125)
#   gen6/z19g-l   grouped, villages, other N / Q / shares (idea 125, fresh validation set)
# Fixed-work rates: tools/fw_calib_grouped.txt (gen3, gen4, gen6), tools/fw_calib_village.txt (gen5).
# Usage: tools/gen_suite3.sh [OUTROOT]   (default: the repo root)
cd "$(dirname "$0")/.."
ROOT="${1:-.}"
G="python3 tools/gen.py"
mkdir -p "$ROOT"/gen3 "$ROOT"/gen4 "$ROOT"/gen5 "$ROOT"/gen6
x() { $G --model $3 --daily $4 --seed $2 --n 808 --q 34 --k N --urban 0.5 --spread grouped --windows standard \
        --visits frequent -o "$ROOT"/gen3/x19$1.in 2>/dev/null; }
x a 191 real 0.25 & x b 192 real 0.25 & x c 193 real 0.12 & x d 194 v1 0.25 & x e 195 v1 0.25 & x f 196 real 0.35 &
wait
for s in 1 2 3; do
    $G --model real --daily 0.12 --seed $((190 + s)) --n 808 --q 34 --urban 0.5 --spread grouped --windows standard \
        --visits frequent --villages 2.8 --city-sd 3500 -o "$ROOT"/gen4/v19$s.in 2>/dev/null &
done
wait
w() { # name seed n q k urban spread windows visits daily city-sd
    $G --model real --daily ${10} --seed $2 --n $3 --q $4 --k $5 --urban $6 --spread $7 --windows $8 --visits $9 \
        --villages 2.8 --city-sd ${11} -o "$ROOT"/gen5/$1.in 2>/dev/null; }
w w14_mixed_grouped       214 458  32 N     0.5 grouped   standard  frequent 0.12 3500 &
w w17_urban               217 825  37 N     0.9 normal    standard  frequent 0.12 8000 &
w w19_mixed_grouped       219 808  34 N     0.5 grouped   standard  frequent 0.12 3500 &
wait
w w20_urban_many          220 984  33 N     0.9 normal    many      frequent 0.12 3500 &
w w21_mixed_scattered_k   221 1423 38 small 0.5 scattered standard  frequent 0.12 8000 &
w w22_urban_many          222 1350 40 N     0.9 normal    many      frequent 0.12 8000 &
wait
y() { $G --n 808 --q 34 --urban $2 --spread grouped --windows standard --visits frequent --model real --daily $3 \
        --villages 2.8 --city-sd 3500 --seed 61 -o "$ROOT"/gen6/y19$1.in 2>/dev/null; }
y a 0.48 0.25 & y b 0.3 0.25 & y c 0.2 0.25 & y d 0.48 0.45 & y e 0.3 0.45 & y f 0.15 0.35 &
wait
z() { $G --n $4 --q $5 --urban $2 --spread grouped --windows standard --visits frequent --model real --daily $3 \
        --villages 2.8 --city-sd 3500 --seed $6 -o "$ROOT"/gen6/z19$1.in 2>/dev/null; }
z g 0.4 0.3 808 34 71 & z h 0.25 0.4 808 34 72 & z i 0.35 0.2 700 32 73 & z j 0.5 0.35 600 30 74 &
z k 0.2 0.3 900 34 75 & z l 0.3 0.25 458 32 76 &
wait
ls "$ROOT"/gen3 "$ROOT"/gen4 "$ROOT"/gen5 "$ROOT"/gen6 | grep -c '\.in$'
