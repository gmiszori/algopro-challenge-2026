# 186 – Carry the day minima of the call bound into the scan

- **Parent:** 179 (bound of the whole call), 183 (compute still pays)
- **Date:** 2026-11-24

## Idea

`callExcluded` computes per day of c the cheapest slot without the delay propagation. If the call is not excluded, these minima are thrown away and the position scan starts
again from the weak day bound `lbAbs`. Keep them: replace `lbAbs[k]` and the running sum by the tighter values (they are valid lower bounds), except in the `ownLate` check, where the
minimum already contains c's own lateness and would count it twice. Smaller `BOUND_STOP` (the early stop of a day's slot loop) leaves fewer days with the weak bound.

## Why

183: compute still pays (2× = −0.395%). The day minima are free. The scans that find nothing are 10–29% of the search time.

## Expected effect

Exact; −2 to −5% local time, i.e. about +0.02 points.

## Implementation notes

Prototype `build/x186/mk.py` (about 10 lines), not committed.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype only).
- **Identity:** outputs equal to `4a079ad` (md5) at `FIXED_ITERS` 25000 on 8 of 8 instances × 3 seeds.
- **Time** (user time, `FIXED_ITERS` 25000, 3 seeds per instance, 8 instances, 3 runs at a time, ratio of the means to the base, `BOUND_STOP` 0.1):

  | Variant | Mean ratio | Per instance |
  |---|---:|---|
  | `BOUND_STOP` 0.05, no carry | 0.987 | 0.97–1.00 |
  | `BOUND_STOP` 0.02, no carry | 0.990 | 0.98–1.01 |
  | carry, `BOUND_STOP` 0.05 | 0.978 | 0.96–1.00 |
  | carry, `BOUND_STOP` 0.02 | 0.971 | 0.95–1.00 |

  (3 runs at a time and 4 variants, so the smallest ratio is the best of 4; a shorter test at 8000 iterations gave 0.982 for carry with 0.05.)
- **Judge:** probed together with 187: no gain (see 187).
- **Verdict:** partial: exact, about −2 to −3% time, worth about +0.02 points by the scale of 183; not adopted (no measurable gain, a code change needs a fuzz run).
- **Lessons:** the day bounds are not the lever: carrying all of them into the scan saves about 3%. The big part (40–52%) is the scans that find a better place, where
  the bound must be computed in full.
