# 057 – Fixed-work benchmark mode and better screening statistics

- **Parent:** 054 (benchmark protocol, CONCEPT 5.7 "To build")
- **Date:** 2026-11-21

## Idea

Tooling, no change to the judge build:

1. **Fixed-work mode** (non-EVAL builds): with `WORK_RATE` set, `elapsed()` is a virtual clock,
   `WORK_T0 + Σ w_i · count_i / WORK_RATE`, over six work counters in the hot paths (bestInsertImpl calls,
   (position, day) visits, fastSlot calls, delay-propagation steps, simulated stops, copied stop entries). A run
   with a given seed is then deterministic and independent of machine load, so screening can use all 10 cores
   (4 P + 6 E) and results can be cached.
2. **Calibration** `tools/fw_calib.txt`: per test the read time and the work rate (weighted work per second)
   of timed runs (4 parallel on the P-cores, the usual timed regime), so that a fixed-work run gets the
   compute of a 10 s timed run. `tools/fw_fit.py DIR --weights ...` writes it from the stderr of timed runs.
3. **compare.sh**: `FW=tools/fw_calib.txt` turns the mode on, defaults to all cores, caches results in
   `build/fw_cache` (key: binary hash, test, seed, calibration hash). `-` as the test list = the default
   screening set `tools/screen_tests.txt` (t04, t06, t12, g01 left out: converged or insensitive).
4. **score.py**: worst seed per row, a pooled row per binary (mean of the per-test changes, se from the
   per-test se, best / worst per-test t), `--ref BIN` and `--pairs` (every variant against every other one).

## Why

CPU is the bottleneck of the ideas workflow (25–45 min of timed runs per idea): timed runs can only use the
4 P-cores, and every screen re-runs the base binary.

## Expected effect

Same decisions as timed screening at about 2–3× the throughput (1.4× from the E-cores, plus the cached base).
Cannot judge speed ideas (a faster binary gets the same virtual time): those stay timed.

## Implementation notes

- Weights: the least-squares fit over 15 tests × 2 seeds is degenerate (collinear counters: it zeroes fastSlot
  and simulation), so a-priori costs in ns are used: call 150, position-day 3, fastSlot 6, propagation 1.5,
  simulated stop 3, copied entry 5. They predict t24's 9.9 s within 1%; the per-test rate absorbs the rest
  (spread 1.8× over the tests).
- macOS links write a fresh UUID into every binary, so the cache only hits for the very same binary file:
  keep reference binaries (e.g. `build/fw_ref/`) instead of rebuilding them.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**
  - Determinism: two runs of the same binary/seed (g17), one under extra CPU load: identical output.
  - Fixed-work vs timed, base binary, seeds 11–15 (mean cost): g07 −0.16%, g11 +0.77%, g14 +0.61%,
    g17 +0.17%, g19 −0.59%, g20 +0.20%, g21 +0.11%, g22 −0.18%, t18 +0.60%, t24 −1.24%; every difference
    is inside the timed seed range of that test (0.5–3.7%).
  - Throughput: 55 runs (11 tests × 5 seeds) in 98 s wall on 10 cores (874% CPU) vs ~137 s timed on 4 cores;
    the cached base removes another third to half of the runs of a screen.
- **Verdict:** worked (tooling).
- **Lessons:** the E-cores give only ~1.4× on top of the P-cores; the cache is the bigger win.
