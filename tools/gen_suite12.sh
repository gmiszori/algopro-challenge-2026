#!/usr/bin/env bash
# Idea 201: 20 further large instances of the judge types 16-25 (new generator seeds) for the confirmation on N > 700.
cd "$(dirname "$0")/.."
mkdir -p gen12
g() { # name seed n q k urban spread windows visits daily villages
    python3 tools/gen.py --model real --daily ${10} --urban-r ${12} --seed $2 --n $3 --q $4 --k $5 --urban $6 --spread $7 \
        --windows $8 --visits $9 --villages ${11} -o gen12/$1.in 2>/dev/null && echo "$1 generated"
}
g k16a 32161 840 32 N 0.5 scattered standard frequent 0.12 0 normal & g k16b 32162 870 33 N 0.5 scattered standard frequent 0.12 0 real & wait
g k17a 32171 810 36 N 0.9 normal standard frequent 0.12 0 normal & g k17b 32172 840 37 N 0.9 normal standard frequent 0.12 0 real & wait
g k18a 32181 900 31 22 0.2 normal standard rare 0.12 0 normal & g k18b 32182 920 30 22 0.2 normal standard rare 0.12 0 normal & wait
g k19a 32191 790 34 N 0.5 grouped standard frequent 0.12 0 normal & g k19b 32192 820 33 N 0.5 grouped standard frequent 0.12 0 normal & wait
g k20a 32201 970 33 N 0.9 normal many frequent 0.12 0 normal & g k20b 32202 1000 34 N 0.9 normal many frequent 0.12 0 real & wait
g k21a 32211 1400 38 small 0.5 scattered standard frequent 0.12 0 normal & g k21b 32212 1440 37 small 0.5 scattered standard frequent 0.12 0 real & wait
g k22a 32221 1330 40 N 0.9 normal many frequent 0.12 0 normal & g k22b 32222 1370 39 N 0.9 normal many frequent 0.12 0 real & wait
g k23a 32231 1410 37 N 0.1 normal standard rare 0.12 0 normal & g k23b 32232 1380 36 N 0.1 normal standard rare 0.12 0 normal & wait
g k24a 32241 1250 39 N 0.06 normal standard frequent 0.25 0 normal & g k24b 32242 1280 38 N 0.06 normal standard frequent 0.25 4 normal & wait
g k25a 32251 1220 38 N 0.1 normal afternoon frequent 0.12 0 normal & g k25b 32252 1250 37 N 0.1 normal afternoon frequent 0.12 0 normal & wait
