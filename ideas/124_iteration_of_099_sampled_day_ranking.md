# 124 – Sampled-day ranking of insertion positions

- **Parent:** 099
- **Date:** 2026-11-22

## Idea

A customer active on more than `SAMP` days ranks all positions of a route by its cost change on `SAMP` sampled
days only; only the best `SAMP_TOP` (4) positions are evaluated exactly. A full scan follows if all of them
turn out infeasible.

## Why

10× compute is worth −1.0 to −2.4% on most big realistic proxies (r16, r17, r20, r22, r25, t24), about
1.2–1.5 points in total. The leading team is ahead on exactly those tests. Earlier exact speedups are
exhausted, so this trades exactness for speed.

## Expected effect

×2 or more evaluations per second on instances with many daily customers.

## Implementation notes

In `bestInsertImpl`, before the exact scan; `SAMP` 0 = off. Measured in real time (not fixed-work, see 103),
with `FIXED_ITERS` 3000, seed 3.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patch not kept).
- **Results:**
  - Value of compute (fixed-work, 10× the work, seeds 16–19, against 1×):

    | Proxy | Change |
    |---|---:|
    | r22 | −2.42% |
    | r20 | −1.83% |
    | r25 | −1.53% |
    | r17 | −1.51% |
    | r16 | −1.40% |
    | t24 | −1.07% |
    | r21 | −0.98% |
    | r19 | −0.63% |
    | t18 | −0.61% |
    | r14 | +0.07% |

  - Real time for 3000 iterations, exact / `SAMP` 8 / `SAMP` 4:

    | Instance | Exact | `SAMP` 8 | `SAMP` 4 |
    |---|---:|---:|---:|
    | t24 | 1.24 s | 0.97 s | 0.90 s |
    | r22 | 1.12 s | 1.15 s | 1.04 s |
    | r20 | 0.89 s | 0.90 s | 1.01 s |
    | r16 | 0.43 s | 0.47 s | 0.45 s |
    | v191 | 0.47 s | 0.46 s | 0.47 s |

    The cost after 3000 iterations is mostly worse (t24 +0.4 / +2.1%).
- **Verdict:** failed.
- **Lessons:** the lower-bound pruning already stops most positions after a few days, so sampling saves little
  except on t24. Speed is worth points, but not through skipping evaluations.
