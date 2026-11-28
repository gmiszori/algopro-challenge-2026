# 261 – Smaller ruins on K-limited big instances

- **Parent:** 256 (smaller ruins on K-limited N 110), 246 / 247 (`RUIN_MAX` 40 on big K = N instances), 255 (larger ruins)
- **Date:** 2026-11-28

## Idea

256 gained only on the K-limited instances (−0.21% at N 110, K = N −0.04%). The ruin limit on the big K-limited types 12 (N 450–500,
K 11) and 18 (N 820–960, K 20–24) has never been screened downwards: 246 / 247 ran `RUIN_MAX` 40 on K = N instances (t24 better, the
rural type 23 worse), 255 ran 170 on types 12 / 18 / 23 (no gain). Try `RUIN_MAX` 40 and 60 on K-limited instances with N ≥ 236.

## Why

With K-limited fleets the routes are long (t12 about 42 customers a route, t18 about 41) and run almost every day; what the
reinsertion can repair after a ruin is bounded by the few routes. 256 suggests that on such instances a shorter move with more
iterations wins. Types 12 and 18 are a K-limited share of the 400–600 and 800–1000 groups of the hidden set.

## Expected effect

−0.1 to −0.3% on the K-limited big instances, K = N unchanged. Rule, fixed in advance:

- **Stage 1:** `-DRUIN_MAX=40` and `-DRUIN_MAX=60` against 256 (`19058fe`), fixed work at judge level (own calibration lines),
  seeds 8701–8704 on t12, q12a–c, z12a–d, w12a–d (type 12) and t18, k18a/b, p18a–d, q18a–c (type 18): 22 instances, 88 pairs per
  variant. A variant goes on if it pools to ≤ −0.10% with t ≤ −2.0 and neither type is worse than +0.1%; if both pass, the better
  one.
- **Stage 2:** the rule as code (`K < N && N >= 236`: limit = the variant's value; everything else unchanged), fresh seeds
  8711–8718 on the same 22 instances; guard: two K = N instances (k23a, t24) and two K-limited N < 236 (y7q1, y07) with 2 seeds
  must keep their cost exactly. Adopt if ≤ −0.08% with t ≤ −2.0 and neither type worse than +0.1%.
- **Judge:** head to head with 256, at least 20 + 20 alternating (totals only); 256 stays last unless the new mean is at least
  256's in that series.

## Implementation notes

`ruinLimit()` (idea 256) gets one more case: `K < N && N >= 236 ? min(N, value)`. The random stream of every other instance is
unchanged.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`-D` builds `build/x261/rm40`, `build/x261/rm60` against `build/x261/base` = `19058fe`).
- **Results:** stage 1, fixed work at judge level, seeds 8701–8704, 22 instances, 88 pairs per variant, no invalid output:
  - `RUIN_MAX` 40 − 256 **+0.147%** (se 0.091, t +1.62); type 12 +0.010% (t +0.07, 48 pairs), type 18 **+0.312%** (se 0.123,
    t +2.54, 40 pairs; p18b +0.92, q18c +0.89, p18d +0.89).
  - `RUIN_MAX` 60 − 256 +0.060% (se 0.070, t +0.86); type 12 +0.049%, type 18 +0.073%.
- **Verdict:** failed at stage 1 (both worse; the rule needed ≤ −0.10% with t ≤ −2.0).
- **Lessons:** the gain of 256 does not carry over to the big K-limited types: with about 40 customers a route a ruin of 85 is about
  two routes, at N 110 it was most of the instance. With 255 (170: no gain) the ruin limit 85 is at the optimum for types 12 and 18
  from both sides; what mattered at N 110 was the ruin's share of the instance, not the K limit.
