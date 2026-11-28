#!/usr/bin/env bash
# Idea 257: the five types of tests 6-10 (settings of y06-y10 in gen_suite10.sh) at N 150 / 165 / 180 / 195, new seeds.
cd "$(dirname "$0")/.."
mkdir -p gen14
g() { # name seed n q k urban spread windows visits daily villages
    python3 tools/gen.py --model real --seed $2 --n $3 --q $4 --k $5 --urban $6 --spread $7 --windows $8 --visits $9 --daily ${10} --villages ${11} -o gen14/$1.in 2>/dev/null && echo "$1 generated"
}
n=0; for x in a b c d; do
    n=$((n + 1)); N=$((135 + 15 * n))
    g v06$x 2600$n $N 26 N 0.5 normal standard frequent 0.25 0 &
    g v07$x 2700$n $N 29 10 0.9 normal afternoon frequent 0.12 0 &
    g v08$x 2800$n $N 23 N 0.1 scattered standard frequent 0.12 0 &
    g v09$x 2900$n $N 29 N 0.1 normal many frequent 0.12 0 &
    g v10$x 3000$n $N 28 N 0.9 normal standard frequent 0.12 0 &
    wait
done
