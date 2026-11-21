# 117 – Rural-tariff routes as candidates of urban customers

- **Parent:** 114
- **Date:** 2026-11-21

## Idea

When an urban customer is reinserted, also offer up to `EXTRA_T` random routes that pay the rural tariff on one
of its active days. One urban stop switches such a car-day to the urban tariff (S1 ≈ 50k instead of 100k).

## Why

Test 19 is our largest sure loss: averaged over submissions we score 3.41, every top team 3.74–3.83 with the
same spread (sd 0.08–0.13), so the gap is systematic (~4% cost). On short rural car-days (rural groups close
to the depot) the urban tariff is cheaper, but the nearest neighbours of an urban customer are urban, so
rural routes are never its candidates.

## Expected effect

A jump on judge tests 14 and 19; neutral elsewhere.

## Implementation notes

`GRoute::urban[q]` gives the tariff of each day. Up to `4 · EXTRA_T` random draws.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commits:** `21ea31a` (`EXTRA_T` 1), `945fdfd` (2); reverted in `e6944c1`.
- **Local:** our generated rural car-days are 150–300+ km, flip gain 0.00–0.03M. Fixed-work, seeds 16–23:
  test-19 set −0.53% (t −2.4, v191 −2.1%, x19e −2.0%), village set +0.32% (t24 +1.2%).
- **Judge:** 93.27 (19: 3.63, 14: 3.79) and 93.04 (19: 3.49, 14: 4.00).
- **Verdict:** failed.
- **Lessons:** the tariff flip is not the test-19 gap. Same-commit judge runs are nearly identical and
  decision-identical speedups changed test 19 from 2.93 to 3.67, so the basin is set early. Our best test-19
  result (3.71) is the leaders' low end.
