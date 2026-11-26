#!/usr/bin/env bash
# Robustness fuzz: random instances over the hidden set's N groups and types, solved by the judge build with the
# wall clock; reports every infeasible output, crash or run over 10.3 s locally (each one would be 0 points of a test).
# Usage: tools/fuzz.sh COUNT [SEED0] [PAR]      (instances and outputs in build/fuzz/, summary on stdout)
cd "$(dirname "$0")/.."
COUNT=${1:-20}; SEED0=${2:-1000}; PAR=${3:-4}
mkdir -p build/fuzz
CXX="${CXX:-g++-16}"; command -v "$CXX" >/dev/null || CXX=g++  # as run_all.sh
$CXX -DEVAL -std=c++20 -xc++ -O2 -pipe -o build/fuzz/utvonal src/utvonal.cpp -lm || exit 1
$CXX -std=c++20 -O2 -o build/checker tools/checker.cpp || exit 1
# one line per instance: name and generator arguments (N group, Q, K regime, urban share, spread, windows, ...)
python3 - "$COUNT" "$SEED0" > build/fuzz/list.txt <<'EOF'
import random, sys
count, seed0 = int(sys.argv[1]), int(sys.argv[2])
groups = [(25, 50), (100, 200), (400, 600), (800, 1000), (1200, 1500)]
for i in range(count):
    s = seed0 + i
    r = random.Random(s)
    lo, hi = groups[i % 5]
    n = r.randint(lo, hi)
    a = ['--n', n, '--q', r.randint(20, 40), '--k', r.choice(['N', 'small', 'small']),
         '--urban', round(r.choice([0.05, 0.15, 0.5, 0.85, 0.95]), 2),
         '--spread', r.choice(['normal', 'scattered', 'grouped']),
         '--windows', r.choice(['standard', 'many', 'afternoon']),
         '--visits', r.choice(['rare', 'frequent']), '--model', r.choice(['v1', 'real', 'real']),
         '--urban-r', r.choice(['normal', 'real']), '--seed', s]
    if r.random() < 0.25:
        a += ['--villages', r.choice([4, 8, 15])]
    print(f"f{s}", " ".join(map(str, a)))
EOF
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
    local R=$(head -1 $OUT 2>/dev/null)
    local ok=OK
    [ $rc -ne 0 ] && ok="RC$rc"
    echo "$res" | grep -q "^RESULT 1 " || ok="INFEASIBLE"
    awk -v d=$dt 'BEGIN{exit !(d > 10.3)}' && ok="SLOW"  # local launch overhead ~0.05-0.3 s (007)
    echo "$name $ok N=$N K=$K routes=$R time=$dt $(echo $res | awk '{print "X=" $3}') | $*"
}
export -f one
cut -d' ' -f1- build/fuzz/list.txt | xargs -P $PAR -I{} bash -c 'one "{}"'
