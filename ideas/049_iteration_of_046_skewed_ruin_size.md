# 049 – Skewed ruin size: more small ruins, same maximum

- **Parent:** 046 (code of `184b939`)
- **Date:** 2026-11-21

## Idea

The ruin size is uniform in 1..40 (mean 20.5). Draw it as `1 + floor(40 · u^p)` with p = 2 instead (mean
≈ 14, median ≈ 11, still up to 40): most iterations become cheaper (time ∝ ruin size), the big ruins remain
for the large moves. SISR uses small ruins (mean ~10) with very many iterations.

## Why

- Compute is the lever on tests 11–25 (025, 030), and an iteration's time is proportional to its ruin size.
- 007/008/012 compared caps (10, 20, 40, 140): a smaller cap removes the big moves and loses; a skewed
  distribution keeps them. This is CONCEPT's open "next candidate 3" (ruin size distribution).

## Expected effect

×1.4 iterations; −0.3 to −1% on the big tests if the small ruins are as useful per customer as the big ones.

## Implementation notes

- Macro `RUIN_POW` (default 1.0 = uniform, decision-identical: the default keeps the old `irand` draw).
- Smoke test (g22 seed 1): 24.8k → 36.0k iterations, 74.81M → 73.40M.
- Screening per CONCEPT rule 7: 5 seeds (601–605) on g22, g20, t24, t18, g23, g19, paired vs default.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `71c924e` (macro, default decision-identical: `same.sh` 18/18), reverted afterwards.
- **Results:** screen seeds 601–605, full speed, paired vs the default (change of the cost, mean ± se, t,
  iteration ratio):

| Test | Change | t | Iterations |
|------|------:|------:|------:|
| g19_mixed_grouped | +0.80 ± 0.63% | +1.3 | ×1.50 |
| g20_urban_many | +0.59 ± 0.60% | +1.0 | ×1.34 |
| g22_urban_many | +1.80 ± 0.44% | +4.1 | ×1.36 |
| g23_rural_rare | +0.44 ± 1.03% | +0.4 | ×1.32 |
| t18_budapest | -0.17 ± 0.55% | -0.3 | ×1.43 |
| t24_kecskemet | +0.07 ± 0.83% | +0.1 | ×1.38 |
| pooled | +0.59 ± 0.29% | +2.0 |  |

- **Verdict:** failed (stopped for harm after the 5-seed screen: g22 +1.8%, t = +4.1, pooled +0.59%, t = +2.0).
- **Lessons:** the big ruins are worth more per customer than the small ones: ×1.36 iterations with smaller ruins lose.
  With 008 (bigger caps: plateau) and 012 (smaller caps lose) the ruin size is settled; do not retry.
