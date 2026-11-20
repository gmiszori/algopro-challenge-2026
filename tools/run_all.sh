#!/usr/bin/env bash
# Compile src/utvonal.cpp, run it on every local test, check each output and log the results.
# Usage: tools/run_all.sh [IDEA] [TEST_GLOB]
#   IDEA       idea number written to results/log.csv (default: "-")
#   TEST_GLOB  which tests to run (default: "t*"; e.g. "t12*")
# Outputs go to out/<test>.out. One line per test is appended to results/log.csv:
#   timestamp,commit,idea,test,feasible,X,GX,score,time_s
# The commit gets a "-dirty" suffix if the working tree has uncommitted changes.
set -u
cd "$(dirname "$0")/.."
IDEA="${1:--}"
GLOB="${2:-t*}"
mkdir -p build out results

# Judge flags: g++ -DEVAL -std=c++20 -xc++ -O2 -pipe -static -s -o utvonal utvonal.cpp -lm
# -static and -s do not work on macOS, everything else is identical.
CXX="${CXX:-g++-16}"
command -v "$CXX" >/dev/null || CXX=g++
"$CXX" -DEVAL -std=c++20 -xc++ -O2 -pipe -o build/utvonal src/utvonal.cpp -lm || exit 1
"$CXX" -std=c++20 -O2 -o build/checker tools/checker.cpp || exit 1

COMMIT="$(git rev-parse --short HEAD 2>/dev/null || echo none)"
[ -n "$(git status --porcelain -- src tools 2>/dev/null)" ] && COMMIT="$COMMIT-dirty"
LOG=results/log.csv
[ -f "$LOG" ] || echo "timestamp,commit,idea,test,feasible,X,GX,score,time_s" > "$LOG"
now() { perl -MTime::HiRes=time -e 'printf "%.3f", time'; }

printf "%-22s %4s %16s %9s %9s %7s\n" test ok X G/X score time
SUM=0
for IN in task/$GLOB.in; do
    NAME="$(basename "$IN" .in)"
    OUT="out/$NAME.out"
    T0="$(now)"
    timeout 10 build/utvonal < "$IN" > "$OUT"
    RC=$?
    T1="$(now)"
    TIME="$(echo "$T1 - $T0" | bc -l | xargs printf "%.2f")"
    RES="$(build/checker "$IN" "$OUT" | grep '^RESULT')"
    read -r _ FEAS X GX SCORE _ <<< "$RES"
    [ "$RC" -ne 0 ] && FEAS=0 && SCORE=0   # crash or timeout
    echo "$(date '+%Y-%m-%dT%H:%M:%S'),$COMMIT,$IDEA,$NAME,$FEAS,$X,$GX,$SCORE,$TIME" >> "$LOG"
    printf "%-22s %4s %16s %9s %9s %7s\n" "$NAME" "$FEAS" "$X" "$GX" "$SCORE" "$TIME"
    [ "$NAME" != "t00_pelda" ] && SUM="$(echo "$SUM + $SCORE" | bc -l)"
done
printf "sum of scores (without the example): %.4f\n" "$SUM"
