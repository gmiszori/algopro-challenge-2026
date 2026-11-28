# 255 – Ruin size by visit frequency

- **Parent:** 133 / 225 (`RUIN_MAX`), 246 / 247 (smaller ruins on t24)
- **Date:** 2026-11-28

## Idea

The ruin removes 1 .. `RUIN_MAX` 85 customers, the same for every instance. What a ruin frees on one day is the removed customers
that are active on that day: about `act` × the ruin size, with `act` = mean visits per day / N. On rare-visit instances (act 0.10–0.12:
types 12, 18, 23) a ruin of 43 customers frees about 5 stops per day, on t24 (act 0.40) about 17. Scale the ruin limit up where the
visits are rare: `RUIN_MAX` × clamp(0.25 / act, 1, 2). Instances with act ≥ 0.25 are unchanged.

## Why

246 / 247 (`RUIN_MAX` 40 against 85): the rare-visit rural type 23 lost every time (k23a +1.48 / +1.18%, k23b +2.00%), the hungry
urban bed (act 0.40) gained; the size of a ruin seems to matter per day, not per customer. Test 23 is one of the tests where the rivals'
means lead (about +0.08 points); types 12 and 18 (K-limited, act 0.11–0.12) are in the hidden set too. Larger ruins have never been
screened on the rare-visit types (246 ran 120 on t24 only).

## Expected effect

Rare-visit instances −0.1 to −0.4%; all others identical. Rule, fixed in advance:

- **Stage 1:** `-DRUIN_MAX=170` (the clamp's upper end, all instances here have act < 0.13) against the release, fixed work at judge
  level, seeds 8101–8104 on k23a/b, q23a–c, k18a/b, p18a–d, q18a–c, t18, t12, q12a–c, z12a–d, w12a–d (27 instances, 108 pairs).
  Goes on if pooled ≤ −0.1% with t ≤ −1.5 and no type (12 / 18 / 23) worse than +0.3%.
- **Stage 2:** the scaled rule as code; fresh seeds 8111–8116 on the same instances, plus seeds 8111–8112 on every gen10–gen13
  instance with act < 0.25 (changed by less than ×1.25) as a guard; instances with act ≥ 0.25 must be identical (checked on a few).
  Adopt if the stage-2 rare-visit pairs are ≤ −0.1% with t ≤ −2.0 and no type worse than +0.3% with t ≥ 2.
- **Judge:** head to head with the release, at least 20 + 20 alternating submissions (totals only); the release is the last
  submission unless the new mean is at least the release's in that series.

## Implementation notes

`act` is computed once after reading the input (Σ over days of the day's customer count / (Q N)). `ruin()` uses
`ruinMax = min(N, (int)lround(RUIN_MAX * clamp(0.25 / act, 1.0, 2.0)))` instead of `min(N, RUIN_MAX)`. The random stream is
unchanged where the factor is 1.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`-D` build `build/x255/rm170`; the stage-2 code was written but not committed).
- **Results:** stage 1, fixed work at judge level, seeds 8101–8104, 108 pairs, no invalid output: `RUIN_MAX` 170 **+0.055%** (se 0.077,
  t +0.71). Type 23 (k23a/b, q23a–c) −0.08% (k23a +0.73, k23b −1.74, q23b +0.61), type 18 (k18, p18, q18, t18) +0.02%, type 12 (t12,
  q12, z12, w12) +0.14% (w12a +0.80, z12b +0.75, t12 +0.69).
- **Verdict:** failed at stage 1 (pooled +0.055% against ≤ −0.1% with t ≤ −1.5).
- **Lessons:** larger ruins do not help the rare-visit types: that the type-23 instances lost with *smaller* ruins (246 / 247) does
  not mean they gain with larger ones; the ruin size is on a plateau upwards from 85 there too. The size per day is no better
  measure than the size per customer.
