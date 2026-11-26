#!/usr/bin/env bash
# One fixed-work run (idea 057) of a non-EVAL binary at judge-level compute; prints "BIN INSTANCE SEED COST ROUTES".
# Usage: tools/fw_run.sh BIN INSTANCE.in SEED [CALIB_NAME]
#   CALIB_NAME = the line of tools/fw_calib_179.txt whose work rate is used (default: the instance's basename);
#   use the base type's name for edited instances (e.g. a K-capped copy of r21 runs with r21_mixed_scattered_k).
# Screens: feed "BIN INSTANCE SEED CALIB" lines to `xargs -P 4 -L 1 tools/fw_run.sh` (bash script, not a zsh
# function: zsh does not word-split and indexes arrays from 1). The output is kept in build/fw_run/.
cd "$(dirname "$0")/.."
BIN="$1"; IN="$2"; SEED="$3"; NAME="${4:-$(basename "$IN" .in)}"
c=($(grep -h "^$NAME " tools/fw_calib_179.txt | head -1))
[ ${#c[@]} -eq 3 ] || { echo "no calibration line for $NAME" >&2; exit 1; }
mkdir -p build/fw_run
OUT="build/fw_run/$(echo "$BIN" | tr / _).$(basename "$IN" .in).$SEED.out"
WORK_T0=${c[1]} WORK_RATE=${c[2]} WORK_W="150,3,6,1.5,3,5" SEED=$SEED "$BIN" < "$IN" > "$OUT" 2>/dev/null
CXX="${CXX:-g++-16}"; command -v "$CXX" >/dev/null || CXX=g++  # as run_all.sh (Apple g++ lacks bits/stdc++.h)
[ -x build/checker ] || "$CXX" -std=c++20 -O2 -o build/checker tools/checker.cpp
R=$(head -1 "$OUT")
build/checker "$IN" "$OUT" 2>/dev/null | tail -1 | awk -v b="$BIN" -v i="$(basename "$IN" .in)" -v s="$SEED" -v r="$R" \
    '{print b, i, s, ($2 == 1 ? $3 : "INFEASIBLE"), r}'
