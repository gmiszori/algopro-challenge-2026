# 236 – Reproduce the compute slope of test 22 locally (diagnostic)

- **Parent:** 235
- **Date:** 2026-11-26

## Idea

235 showed that the real test 22 loses 3.4% at a quarter of the search time, against 1.5% on test 20 and 1.3% on our analogs of the
type. Find a local instance that behaves like test 22, as the test bed for the speed and work-allocation work that follows.

- **Stage A (validation of the local measure):** the same quarter / full pair (`build/x235/q`, `build/x235/base`, fixed work at judge
  level) on the four real local tests with judge slopes from 235: t24 +2.50%, t18 +0.23%, t12 +0.15%, t06 +0.26%; seeds 2361–2363.
- **Stage B (which feature makes 22 hungry):** new instances of the k22 parameters (gen12 line of k22a: N 1330, Q 40, urban 0.9,
  many windows, real visit model, daily 0.12), generator seeds 32361 and 32362, one feature changed at a time:
  `v0` none (reference), `vG` Budapest geometry (`--urban-r real`: the real Budapest tests have depot legs of 42–96 min, our k22a
  27 min), `vV` the visit load of t24 (`--daily 0.28`: about 40% of the customers active per day instead of 25%), `vGV` both.
  Seeds 2364 and 2365, 4 pairs per variant.

## Why

Test 20 and 22 have the same type in the statement; what differs is N (984 vs 1350), Q (33 vs 40) and the city (Miskolc vs Budapest).
Our analogs already have 22's N and Q and do not show the slope, so the city (geometry) is the first candidate; the visit load is the
other unknown, and t24, the steepest local test, has the highest one.

## Expected effect

Stage A: the local slopes in the order of the judge's (t24 well above the others), t24 at least +1.5%. Stage B: `vG` or `vGV` at least
+2.5%. Rule, fixed in advance: a variant reproduces test 22 if its mean slope is at least +2.5% and at least 1.6× that of `v0`; the
steepest such variant becomes the test bed (`gen236/`). If stage A fails (t24 under +1.5% or not the steepest), the local measure does
not carry the judge's slope and stage B is read as inconclusive.

## Implementation notes

`tools/gen.py` as in `tools/gen_suite12.sh` with the changed options; `tools/fw_run.sh` with the calibration line `k22a` for all stage-B
instances. No change to the solver.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**
- **Verdict:**
- **Lessons:**
