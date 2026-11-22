# 149 – Small instances: temperature and best of two half runs

- **Parent:** 127 (best of two half runs), 065 (temperature)
- **Date:** 2026-11-22

## Idea

On the judge, test 7 (N 110, K 10) sits at G/X 0.975 in every version, about 0.4% below the best team. The
proxy g07 keeps the construction result as its best for the first 25% of the run (T0 = 18 · cost / N is a
third of the cost at N = 110). Try (a) a cooler start (`TEMP_FACTOR` 3 / 6 / 9) and (b) best of two half runs
on the small instances, where the search converges early.

## Why

Small instances may waste their hot phase or end in a narrow band where restarts take the low end.

## Expected effect

−0.2 to −0.4% on tests 6–10.

## Implementation notes

(a) compile flags; (b) emulated with fixed-work runs at half the work (as in 127), seeds 100–115, pairs
(s, s + 8).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **(a) Temperature** (12 seeds; g07, t06, g01): `TEMP_FACTOR` 3 / 6 / 9 pooled −0.00 / +0.01 / +0.01%; g01
  identical results.
- **(b) Best of two half runs:**

  | Instance | Full sd | Half run | Best of 2 half | Best of 2 full |
  |---|---:|---:|---:|---:|
  | g07 | 0.20% | +0.06% | −0.18% | −0.14% |
  | t06 | 0.07% | −0.00% | −0.02% | −0.03% |

- **Verdict:** failed. (b) would be worth about +0.02 points on test 7, not worth the code.
- **Lessons:** the test-7 gap is a different basin, not variance or a wasted hot phase.
