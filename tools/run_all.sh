#!/usr/bin/env bash
# Compile src/utvonal.cpp, run it on every local test, check each output and log the results.
# Usage: tools/run_all.sh [IDEA] [TEST_GLOB]
#   IDEA       idea number written to results/log.csv (default: "-")
#   TEST_GLOB  which tests to run (default: "t*"; e.g. "t12*")
# Environment: PAR = number of tests run at the same time (default 4 = the performance cores of the M5;
#   more would put runs on efficiency cores, where the time-bounded search does fewer iterations).
# Outputs go to out/<test>.out. One line per test is appended to results/log.csv (in test order):
#   timestamp,commit,idea,test,feasible,X,GX,score,time_s
# The commit gets a "-dirty" suffix if the working tree has uncommitted changes.
set -u
cd "$(dirname "$0")/.."
IDEA="${1:--}"
GLOB="${2:-t*}"
PAR="${PAR:-4}"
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
TMP="build/run_all_$$"; mkdir -p "$TMP"

# Runs one test and writes its log line to $TMP/<test>.csv.
run_one() {
    local IN="$1" NAME OUT T0 T1 RC TIME RES FEAS X GX SCORE
    NAME="$(basename "$IN" .in)"
    OUT="out/$NAME.out"
    T0="$(perl -MTime::HiRes=time -e 'printf "%.3f", time')"
    # The solver stops itself at 9.95 s; macOS adds 0.1-0.2 s of launch overhead under parallel load (more on
    # the first run of a new binary), so the local guard is 11 s. Check the time column against 10 s.
    timeout 11 build/utvonal < "$IN" > "$OUT"
    RC=$?
    T1="$(perl -MTime::HiRes=time -e 'printf "%.3f", time')"
    TIME="$(echo "$T1 - $T0" | bc -l | xargs printf "%.2f")"
    RES="$(build/checker "$IN" "$OUT" | grep '^RESULT')"
    read -r _ FEAS X GX SCORE _ <<< "$RES"
    [ "$RC" -ne 0 ] && FEAS=0 && SCORE=0   # crash or timeout
    echo "$(date '+%Y-%m-%dT%H:%M:%S'),$COMMIT,$IDEA,$NAME,$FEAS,$X,$GX,$SCORE,$TIME" > "$TMP/$NAME.csv"
}
export -f run_one; export TMP COMMIT IDEA

# largest inputs first, so that the long tail is short
ls -S task/$GLOB.in | xargs -P "$PAR" -I{} bash -c 'run_one "{}"'

printf "%-22s %4s %16s %9s %9s %7s\n" test ok X G/X score time
SUM=0
for IN in task/$GLOB.in; do
    NAME="$(basename "$IN" .in)"
    LINE="$(cat "$TMP/$NAME.csv")"
    echo "$LINE" >> "$LOG"
    IFS=, read -r _ _ _ _ FEAS X GX SCORE TIME <<< "$LINE"
    printf "%-22s %4s %16s %9s %9s %7s\n" "$NAME" "$FEAS" "$X" "$GX" "$SCORE" "$TIME"
    [ "$NAME" != "t00_pelda" ] && SUM="$(echo "$SUM + $SCORE" | bc -l)"
done
rm -rf "$TMP"
printf "sum of scores (without the example): %.4f\n" "$SUM"
