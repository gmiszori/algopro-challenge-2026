#!/usr/bin/env bash
# Rare-visit suite (idea 185): the types of the preliminary tests 12, 18 and 23 ("ritkább": most customers are active on one
# day only). gen2/ and gen7/ contain no such customer. Seed = 8000 + running number.
cd "$(dirname "$0")/.."
mkdir -p gen8
g() { # name seed n q k urban spread
    python3 tools/gen.py --model real --visits rare --seed $2 --n $3 --q $4 --k $5 --urban $6 --spread $7 -o gen8/$1.in 2>/dev/null && echo "$1 generated"
}
g q12a 8001 467 27 11 0.9 normal
g q12b 8002 480 28 11 0.9 normal
g q12c 8003 450 26 11 0.9 normal
g q18a 8004 911 31 22 0.2 normal
g q18b 8005 880 30 22 0.2 normal
g q18c 8006 940 32 22 0.2 normal
g q23a 8007 1433 37 N 0.1 normal
g q23b 8008 1380 36 N 0.1 normal
g q23c 8009 1300 38 N 0.1 normal
