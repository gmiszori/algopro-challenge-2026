# 250 – Faster squeeze for very tight K (robustness diagnostic)

- **Parent:** 156 (squeeze), 180 (tightness)
- **Date:** 2026-11-28

## Idea

A fresh fuzz of the release (`tools/fuzz.sh 40 25100 4`, judge build, wall clock) gave 3 invalid outputs of 40: f25114, f25118,
f25124, all K-limited, mostly rural, afternoon windows, frequent visits. Check whether they are solvable and whether a faster squeeze
(`SQ_STEP` 0.01 instead of 0.02, and / or `SQ_FM_T` 0.25 s instead of 0.1) finds valid solutions. The squeeze only runs when no start
fits K, which never happens on the real tests, so the change would be insurance only.

## Why

An invalid output is 0 points for a test (about 3.6 points).

## Expected effect

Valid outputs on f25114 (tightness 0.78); f25118 (1.09) and f25124 (0.93) may be infeasible.

## Implementation notes

`-D` builds (`build/x240/sqs1`, `sqt25`, `sqs1t25`), fixed work at judge level (calibration line k21a), seeds 1–4.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Results:** tightness (idea 180's per-day Clarke-Wright / K): f25114 0.78, f25118 1.09, f25124 0.93. f25114 is solvable: 16×
  compute finds 32 routes (273.9M), 1× and 4× do not (seed 1); over seeds 1–4 the release is valid 1 / 4 on f25114 and 0 / 4 on the
  others; `SQ_STEP` 0.01, `SQ_FM_T` 0.25 and both: 0 / 4 everywhere. The squeeze reaches 33 routes at 95% of the search (one short).
- **Verdict:** failed (no variant finds more valid solutions).
- **Lessons:** at tightness ≥ 0.78 the squeeze needs much more search than 10 s, not a different pace. The real K-limited tests are at
  0.3–0.4 (180), and these fuzz cases are generator artefacts in the same sense as b50017–b50021 (open point 8); no change.
