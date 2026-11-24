#!/usr/bin/env bash
# Idea 193: new instances of the judge types 11-15 (4 each) and 10 small ones (types 1-10) for the confirmation of the restarts.
cd "$(dirname "$0")/.."
mkdir -p gen10
g() { # name seed n q k urban spread windows visits daily villages
    python3 tools/gen.py --model real --seed $2 --n $3 --q $4 --k $5 --urban $6 --spread $7 --windows $8 --visits $9 --daily ${10} --villages ${11} -o gen10/$1.in 2>/dev/null && echo "$1 generated"
}
n=0; for x in a b c d; do
    n=$((n + 1))
    v=0; [ $x = b ] && v=4; [ $x = d ] && v=4
    g z11$x 1100$n $((526 + 12 * n)) 33 N 0.5 scattered standard frequent 0.12 0 &
    g z12$x 1200$n $((440 + 15 * n)) 27 11 0.9 normal standard rare 0.12 0 &
    g z13$x 1300$n $((560 + 18 * n)) 33 N 0.1 normal standard frequent 0.12 $v &
    g z14$x 1400$n $((430 + 14 * n)) 32 N 0.5 grouped standard frequent 0.12 0 &
    g z15$x 1500$n $((420 + 14 * n)) 30 N 0.1 normal standard frequent 0.25 $v &
    wait
done
g y01 21001 38 20 N 0.5 normal many frequent 0.12 0 & g y02 21002 36 21 N 0.9 normal standard frequent 0.12 0 &
g y03 21003 36 23 N 0.1 normal afternoon frequent 0.12 0 & g y04 21004 25 21 N 0.5 normal standard rare 0.12 0 &
g y05 21005 37 22 N 0.5 normal standard frequent 0.25 0 & wait
g y06 21006 138 26 N 0.5 normal standard frequent 0.25 0 & g y07 21007 110 29 10 0.9 normal afternoon frequent 0.12 0 &
g y08 21008 130 23 N 0.1 scattered standard frequent 0.12 0 & g y09 21009 130 29 N 0.1 normal many frequent 0.12 0 &
g y10 21010 123 28 N 0.9 normal standard frequent 0.12 0 & wait
