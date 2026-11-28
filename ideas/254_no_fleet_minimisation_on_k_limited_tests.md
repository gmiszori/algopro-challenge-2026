# 254 – No fleet minimisation on the K-limited real tests (quick check)

- **Parent:** 243, 050
- **Date:** 2026-11-28

## Idea

`FM_AT` 1.5 (the fleet-minimisation attempt never fires) on t12 and t18, against the release.

## Why

243: t12's bad runs end with 7 routes instead of 8 after a kept removal; a fair race did not help. Check whether no removal at all
removes the bad runs.

## Expected effect

If the removal causes them: t12 −0.1 to −0.3%. Rule: a quick check; it goes on to a full screen only if t12 is ≤ −0.15% with t ≤ −2.0.

## Implementation notes

`-D FM_AT=1.5` (`build/x240/nofm`), fixed work at judge level, t12 seeds 6301–6316, t18 6301–6308.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Results:** t12 −0.11% (16 pairs), t18 −0.00% (8 pairs), pooled −0.037% (se 0.040, t −0.93); without the removal t12 still ends at
  25.22–25.34M, 3 of 16 runs with 7 routes.
- **Verdict:** failed (quick check below its bar).
- **Lessons:** t12's spread is not made by the fleet minimisation; the 7-route runs come from the search itself.
