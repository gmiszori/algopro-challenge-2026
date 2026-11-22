#!/usr/bin/env bash
# Idea 132: realistic instances with the real urban radius (--urban-r real) into gen7/ (or $1).
cd "$(dirname "$0")/.."
O=${1:-gen7}; mkdir -p $O
g() { python3 tools/gen.py --model real --daily 0.12 --urban-r real --seed $2 --n $3 --q $4 --k $5 --urban $6 \
        --spread $7 --windows $8 --visits frequent -o $O/$1.in 2>/dev/null && echo "$1"; }
g u17a 217 825 37 N 0.9 normal standard & g u17b 317 825 37 N 0.9 normal standard &
g u20a 220 984 33 N 0.9 normal many & g u22a 222 1350 40 N 0.9 normal many &
g m16a 216 856 32 N 0.5 scattered standard & g m21a 221 1423 38 small 0.5 scattered standard & wait
