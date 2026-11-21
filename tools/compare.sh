#!/usr/bin/env bash
# Compare solver binaries over several seeds (non-EVAL builds read the SEED environment variable).
# Usage: tools/compare.sh "BIN1 BIN2 ..." "TEST1 TEST2 ..." [SEEDS] [PARALLEL]
#   e.g. tools/compare.sh "build/base build/new" "t12_budapest t24_kecskemet" "1 2 3" 4
# A test is a name in task/ or a path to an existing .in file (shown as its basename without .in).
# TESTS = "-" uses the default screening set tools/screen_tests.txt (converged tests left out, idea 057).
# Prints one line per (binary, test, seed): cost and iterations, then the mean cost per (binary, test).
#
# Fixed-work mode (idea 057): FW=tools/fw_calib.txt tools/compare.sh ...
#   Every run gets a virtual clock (WORK_T0, WORK_RATE, WORK_W from the calibration file), so its result depends
#   only on (binary, test, seed): runs are deterministic, load does not matter, PARALLEL defaults to all
#   logical cores, and results are cached in build/fw_cache (key: binary hash, test, seed, calibration hash),
#   so a base binary is computed once. Not for speed ideas (a faster binary gets the same virtual time).
#   A test missing from the calibration file is an error.
cd "$(dirname "$0")/.."
BINS="$1"; TESTS="$2"; SEEDS="${3:-1 2 3}"
if [ -n "$FW" ]; then PAR="${4:-$(getconf _NPROCESSORS_ONLN)}"; else PAR="${4:-4}"; fi
[ "$TESTS" = "-" ] && TESTS="$(grep -v '^#' tools/screen_tests.txt | tr '\n' ' ')"
[ "$TESTS" = "-2" ] && TESTS="$(grep -v '^#' tools/screen_tests2.txt | tr '\n' ' ')"  # idea 089: realistic suite
TMP="build/compare_$$"; mkdir -p "$TMP" build/fw_cache
JOBS=()
# binaries innermost, so that their runs alternate and load drift during the comparison affects all alike
for t in $TESTS; do for s in $SEEDS; do for b in $BINS; do JOBS+=("$b $t $s"); done; done; done
FWHASH=""
[ -n "$FW" ] && FWHASH="$(shasum "$FW" | cut -c1-8)"
run() {
    set -- $1
    local IN="task/$2.in"; [ -f "$2" ] && IN="$2"
    local tn="$(basename "$2" .in)"
    local f="$TMP/$(echo "$1" | tr / _)__${tn}__$3"
    local cost iters
    if [ -n "$FW" ]; then
        local key="build/fw_cache/$(shasum "$1" | cut -c1-16)_${tn}_$3_$FWHASH"
        if [ -s "$key" ]; then
            read cost iters < "$key"
            echo "$1 $tn seed=$3 cost=$cost iters=$iters"
            return
        fi
        local cal; cal="$(grep "^$tn " "$FW")"
        if [ -z "$cal" ]; then echo "$1 $tn seed=$3 cost= iters= (no calibration)"; return; fi
        set -- $1 $2 $3 $cal
        WORK_T0=$5 WORK_RATE=$6 WORK_W="$(head -1 "$FW" | sed 's/# weights //')" SEED=$3 "$1" < "$IN" 2> "$f.err" > "$f.out"
    else
        SEED=$3 "$1" < "$IN" 2> "$f.err" > "$f.out"
    fi
    cost="$(grep -o 'cost=[0-9]*' "$f.err" | tail -1 | cut -d= -f2)"
    iters="$(grep -o 'R&R: [0-9]* iterations' "$f.err" | grep -o '[0-9]*')"
    [ -n "$FW" ] && [ -n "$cost" ] && echo "$cost $iters" > "$key"
    echo "$1 $tn seed=$3 cost=$cost iters=$iters"
}
export -f run; export TMP FW FWHASH
printf '%s\n' "${JOBS[@]}" | xargs -P "$PAR" -I{} bash -c 'run "{}"' | sort | tee "$TMP/all.txt"
echo "--- mean cost"
awk '{split($4,c,"="); k=$1" "$2; s[k]+=c[2]; n[k]++} END{for(k in s) printf "%s %.0f\n", k, s[k]/n[k]}' "$TMP/all.txt" | sort -k2,2 -k1,1
rm -rf "$TMP"
