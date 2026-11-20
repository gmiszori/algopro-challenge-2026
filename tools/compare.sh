#!/usr/bin/env bash
# Compare solver binaries over several seeds (non-EVAL builds read the SEED environment variable).
# Usage: tools/compare.sh "BIN1 BIN2 ..." "TEST1 TEST2 ..." [SEEDS] [PARALLEL]
#   e.g. tools/compare.sh "build/base build/new" "t12_budapest t24_kecskemet" "1 2 3" 4
# Prints one line per (binary, test, seed): cost and iterations, then the mean cost per (binary, test).
cd "$(dirname "$0")/.."
BINS="$1"; TESTS="$2"; SEEDS="${3:-1 2 3}"; PAR="${4:-4}"
TMP="build/compare_$$"; mkdir -p "$TMP"
JOBS=()
# binaries innermost, so that their runs alternate and load drift during the comparison affects all alike
for t in $TESTS; do for s in $SEEDS; do for b in $BINS; do JOBS+=("$b $t $s"); done; done; done
run() {
    set -- $1
    local f="$TMP/$(echo "$1" | tr / _)__$2__$3"
    SEED=$3 "$1" < "task/$2.in" 2> "$f.err" > "$f.out"
    local cost iters
    cost="$(grep -o 'cost=[0-9]*' "$f.err" | tail -1 | cut -d= -f2)"
    iters="$(grep -o 'R&R: [0-9]* iterations' "$f.err" | grep -o '[0-9]*')"
    echo "$1 $2 seed=$3 cost=$cost iters=$iters"
}
export -f run; export TMP
printf '%s\n' "${JOBS[@]}" | xargs -P "$PAR" -I{} bash -c 'run "{}"' | sort | tee "$TMP/all.txt"
echo "--- mean cost"
awk '{split($4,c,"="); k=$1" "$2; s[k]+=c[2]; n[k]++} END{for(k in s) printf "%s %.0f\n", k, s[k]/n[k]}' "$TMP/all.txt" | sort -k2,2 -k1,1
rm -rf "$TMP"
