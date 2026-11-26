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

- **Commit:** none (no solver change); binaries of 235 (`build/x235/base`, `q`), instances `gen236/` (gitignored, regenerate with the
  options above).
- **Results:** fixed work at judge level, quarter against full search, no invalid output.

  Stage A (seeds 2361–2363) against the judge slopes of 235:

  | Test | Local | se | Judge (235) |
  |---|--:|--:|--:|
  | t24 | +1.92% | 0.66 | +2.50% |
  | t18 | +0.31% | 0.23 | +0.23% |
  | t12 | +0.21% | 0.07 | +0.15% |
  | t06 | +0.17% | 0.15 | +0.26% |

  Stage B (seeds 2364/2365, 2 instances each, 4 pairs per variant):

  | Variant | Slope | se | Pairs |
  |---|--:|--:|---|
  | `v0` (k22 parameters) | +1.10% | 0.17 | +1.53 +1.07 +1.10 +0.71 |
  | `vG` (Budapest geometry) | +0.03% | 0.22 | +0.40 +0.23 −0.58 +0.08 |
  | `vV` (t24 visit load) | +1.47% | 0.34 | +0.52 +1.56 +2.13 +1.67 |
  | `vGV` (both) | +2.44% | 1.01 | +5.31 +1.12 +0.89 +2.46 |

  Base solutions (one seed each): t24 28 routes, 19.1 stops per car-day, waiting 19% of the route duration; k22a 17 routes,
  25.7 stops per urban car-day, waiting **50%**; k20a waiting 39%; t18 24%.
- **Verdict:** stage A passed (the local measure follows the judge: t24 steepest, the others 0.2–0.3%). Stage B: no variant reproduces
  test 22 by the rule (at least +2.5% and 1.6× `v0`): `vGV` +2.44% misses by a hair and is the noisiest (one pair +5.3%). Inconclusive.
- **Lessons:** the slope is a property of the instance that the local measure carries, so a test bed is possible; neither the geometry
  nor the visit load alone makes the k22 type hungry, together perhaps. Our "many windows" model leaves half of every urban route
  waiting: if the real test 22 has denser windows, its routes are fuller and harder, like t24. The window model is the next suspect.
