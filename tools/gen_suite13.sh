#!/usr/bin/env bash
# Idea 209: 20 instances of the judge types 16-20 (N 720-1000, new generator seeds).
cd "$(dirname "$0")/.."
mkdir -p gen13
g() { # name seed n q k urban spread windows visits daily villages
    python3 tools/gen.py --model real --daily ${10} --urban-r ${12} --seed $2 --n $3 --q $4 --k $5 --urban $6 --spread $7 \
        --windows $8 --visits $9 --villages ${11} -o gen13/$1.in 2>/dev/null && echo "$1 generated"
}
g p16a 33161 760 32 N 0.5 scattered standard frequent 0.12 0 normal &
g p16b 33162 820 33 N 0.5 scattered standard frequent 0.12 0 real &
g p16c 33163 880 34 N 0.5 scattered standard frequent 0.12 0 normal &
g p16d 33164 940 32 N 0.5 scattered standard frequent 0.12 0 real &
wait
g p17a 33171 740 36 N 0.9 normal standard frequent 0.12 0 normal &
g p17b 33172 790 37 N 0.9 normal standard frequent 0.12 0 real &
g p17c 33173 850 36 N 0.9 normal standard frequent 0.12 0 normal &
g p17d 33174 900 35 N 0.9 normal standard frequent 0.12 0 real &
wait
g p18a 33181 820 30 20 0.2 normal standard rare 0.12 0 normal &
g p18b 33182 860 31 21 0.2 normal standard rare 0.12 0 normal &
g p18c 33183 910 32 22 0.2 normal standard rare 0.12 0 normal &
g p18d 33184 960 30 24 0.2 normal standard rare 0.12 0 normal &
wait
g p19a 33191 730 34 N 0.5 grouped standard frequent 0.12 0 normal &
g p19b 33192 780 33 N 0.5 grouped standard frequent 0.12 0 real &
g p19c 33193 830 34 N 0.5 grouped standard frequent 0.12 0 normal &
g p19d 33194 900 32 N 0.5 grouped standard frequent 0.12 0 real &
wait
g p20a 33201 800 33 N 0.9 normal many frequent 0.12 0 normal &
g p20b 33202 880 34 N 0.9 normal many frequent 0.12 0 real &
g p20c 33203 950 33 N 0.9 normal many frequent 0.12 0 normal &
g p20d 33204 1000 32 N 0.9 normal many frequent 0.12 0 real &
wait
