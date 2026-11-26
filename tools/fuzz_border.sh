#!/usr/bin/env bash
# Robustness fuzz at the borders of the hidden set's N groups (CONCEPT open point 7): N in {25, 50, 100, 200, 400, 600, 800,
# 1000, 1200, 1500}, both K regimes, Q up to 40, random types; judge build, wall clock, PAR at once (load = the judge's worst case).
# Usage: tools/fuzz_border.sh PER_N [SEED0] [PAR]   (PER_N instances per border value; outputs in build/fuzz/)
cd "$(dirname "$0")/.."
PER=${1:-4}; SEED0=${2:-50000}; PAR=${3:-4}
mkdir -p build/fuzz
CXX="${CXX:-g++-16}"; command -v "$CXX" >/dev/null || CXX=g++
$CXX -DEVAL -std=c++20 -xc++ -O2 -pipe -o build/fuzz/utvonal src/utvonal.cpp -lm || exit 1
$CXX -std=c++20 -O2 -o build/checker tools/checker.cpp || exit 1
python3 - "$PER" "$SEED0" > build/fuzz/list.txt <<'PY'
import random, sys
per, seed0 = int(sys.argv[1]), int(sys.argv[2])
i = 0
for n in (25, 50, 100, 200, 400, 600, 800, 1000, 1200, 1500):
    for j in range(per):
        s = seed0 + i; i += 1
        r = random.Random(s)
        a = ['--n', n, '--q', 40 if j == 0 else r.randint(20, 40), '--k', 'N' if j % 2 == 0 else 'small',
             '--urban', r.choice([0.05, 0.15, 0.5, 0.85, 0.95]),
             '--spread', r.choice(['normal', 'scattered', 'grouped']),
             '--windows', r.choice(['standard', 'many', 'afternoon']),
             '--visits', r.choice(['rare', 'frequent']), '--model', r.choice(['v1', 'real', 'real']),
             '--urban-r', r.choice(['normal', 'real']), '--seed', s]
        if r.random() < 0.25:
            a += ['--villages', r.choice([4, 8, 15])]
        print(f"b{s}", " ".join(map(str, a)))
PY
one() {
    set -- $1
    local name=$1; shift
    local IN=build/fuzz/$name.in OUT=build/fuzz/$name.out
    python3 tools/gen.py "$@" -o $IN 2>/dev/null || { echo "$name GENFAIL $*"; return; }
    local t0=$(date +%s.%N)  # no /usr/bin/time in every environment
    timeout 12 build/fuzz/utvonal < $IN > $OUT; local rc=$?
    local dt=$(awk -v a=$t0 -v b=$(date +%s.%N) 'BEGIN{printf "%.2f", b - a}')
    local res=$(build/checker $IN $OUT 2>&1 | tail -1)
    local K=$(head -1 $IN | awk '{print $3}') N=$(head -1 $IN | awk '{print $1}')
    local ok=OK
    [ $rc -ne 0 ] && ok="RC$rc"
    echo "$res" | grep -q "^RESULT 1 " || ok="INFEASIBLE"
    awk -v d=$dt 'BEGIN{exit !(d > 10.0)}' && ok="SLOW"
    echo "$name $ok N=$N K=$K time=$dt $(echo $res | awk '{print "X=" $3}') | $*"
}
export -f one
xargs -P $PAR -I{} bash -c 'one "{}"' < build/fuzz/list.txt
