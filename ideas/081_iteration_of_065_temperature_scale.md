# 081 – Temperature scale without fees, or anchored to the best cost

- **Parent:** 065 (and 043)
- **Date:** 2026-11-21

## Idea

Two other scales for the SA temperature, which now is TEMP_FACTOR × start cost / N:

1. `FEE_EXCL`: leave a share of the car-day fees out of the cost (they are mostly fixed by the fleet).
2. `TEMP_ANCHOR`: temperature = TEMP_ANCHOR × best cost / N × TEMP_END^frac (anchored to the best cost as
   the search goes).

## Why

- On g19, 89% of the final cost is fees. At 10× compute, g19 ends worse (29.9M, 12 routes) than at 1×
  (28.4M): more iterations at the hot start seem to drift the solution into a bad basin.
- The construction start is 1.6–3.3× the final cost, depending on the test: g19 3.3, g14 2.6, t24 2.5, g20 1.9,
  g22 1.8, g21 1.6, t18 1.6. So the same factor gives different relative temperatures.
- The best at 5% of the run is far more uniform: 1.05–1.19× the final cost.

## Expected effect

Colder relative starts on g19 / g14 / t24: g19 −0.5% or better; urban types unchanged (factor 28–32 ≈ today's
temperature there).

## Implementation notes

The fees are summed over the start's car-days. The anchor replaces the temperature line in the loop. Both are
off by default.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (screen binaries only; the code is in the scratchpad, not committed).
- **Results:**
  - `FEE_EXCL`: dropped before screening. The start's cost is dominated by lateness, not fees (g22: fees 30M,
    lateness 35M of 138M), so leaving the fees out makes the start temperature *hotter* on g19
    (2.10M → 3.15M).
  - `TEMP_ANCHOR` 24 / 32 / 44: judge level, seeds 16–25, all neutral or worse:
    - t24 +0.97 / +0.70 / +0.77%;
    - g19 −0.18 / −0.60 / −0.29% (t ≥ −1.1);
    - g23 −0.55 / −0.78 / −0.37%;
    - g21 +0.62 / +0.09 / −0.31%;
    - pooled about +0.1 to +0.2%.
- **Verdict:** failed.
- **Lessons:** like 043, anchoring to the best cost does not beat the start-anchored schedule tuned in 065.
  A bad start (a high start cost) seems to act as useful extra heat for the instances whose construction
  is weak.
