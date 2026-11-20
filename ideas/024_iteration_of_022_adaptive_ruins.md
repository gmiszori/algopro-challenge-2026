# 024 – Adaptive ruin weights (ALNS) with worst removal and day-related removal

- **Parent:** 022
- **Date:** 2026-11-20

## Idea

Choose the ruin operator by adaptive weights (Ropke & Pisinger's ALNS) instead of the fixed probabilities
(related 40%, string 25%, random 15%, route 20%), and add two operators:

1. **worst removal**: remove the customers whose removal saves the most (largest detour on their active days);
2. **day-related removal** (the ruin of idea 018): the seed and its nearest neighbours that share an active day.

## Why

- 018: the day-related ruin helped the rural rare-visit type steadily (g23 −1.2% at both speeds) but hurt
  elsewhere through lost iterations. With adaptive weights an operator is used where it pays and fades where it
  does not — per instance, without per-test tuning (robustness rule).
- Worst removal is the standard ALNS operator we lack. It targets misplaced customers directly (a customer
  with a large detour on its days sits in the wrong route or position), which is the assignment gap.
- The fixed 40/25/15/20 split was set in 003/007 on the old code; the instance types differ (017), so the best
  mix probably differs per type.

## Expected effect

Screening at `SLOW=4`: no test worse with t ≥ 2; g23 −1% (like 018); t18/t24/g22 −0.3–1%.

## Implementation notes

- Operators 0..5: related, string, random, route (as now), worst, day-related.
- **Worst removal**: sample `3k` random customers (k = the ruin size drawn as now); for each, the removal
  gain = Σ over its active days q of `D(prev, c) + D(c, next) − D(prev, next)` in route `routeOf[c]`'s day
  sequence q (prev/next = neighbours in that day's sequence, depot 0 at the ends; find c's index by a linear
  scan of the day sequence, or keep a position index if cheap). Sort by gain descending and take the first k
  with randomisation: repeatedly pick index `floor(u^p · size)` from the remaining sorted list, p = 3
  (Ropke & Pisinger's determinism parameter).
- **Day-related removal**: build `nbrDay` exactly as in 018 (`c83fab5`: the NBR nearest j with a common active
  day); seed s, `take(s)`, then each j of `nbrDay[s]` with probability 0.7 until k (fallback `nbr[s]` if
  `nbrDay[s]` is empty).
- **Adaptive weights**: weights `w[o]` start at the current probabilities scaled (related 0.40, string 0.25,
  random 0.15, route 0.20) and 0.15 each for the two new operators. Per segment of 100 iterations, score each
  operator: +33 if the iteration found a new best, +9 if it was accepted and improved the current cost, +13 if
  it was accepted although worse (Ropke & Pisinger's σ values); at the end of the segment
  `w[o] = (1 − r) · w[o] + r · score[o] / max(1, uses[o])` with r = 0.1; floor every weight at 5% of the
  sum so that no operator dies. Choose the operator by roulette wheel over `w`.
- Macro `ALNS` (default 0 = the current fixed probabilities, decision-identical — the `FIXED_ITERS=3000` `cmp`
  check of 016, 15 runs; 1 = adaptive with all six operators). Debug output at the end: final weights and the
  use count per operator.
- Screening (protocol): `ALNS` 0 vs 1, `SLOW=4`, seeds 186–200, tests t12, t18, t24, gen/g22_urban_many.in,
  gen/g23_rural_rare.in, gen/g21_mixed_scattered_k.in. Hold the benchmark lock.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `e6ca0cf` (macro `ALNS`, default off), reverted afterwards. No logged run.
- **Results:** default decision-identical (15/15 `cmp`); `ALNS=1` outputs feasible (t12, t24). Screening
  (`SLOW=4`, seeds 186–200), paired change vs `ALNS=0` ± se (t), iteration ratio: g21 +0.15 ± 0.23 (+0.6) ×0.90,
  g22 +1.28 ± 0.73 (+1.8) ×0.89, g23 −1.17 ± 0.86 (−1.4) ×0.78, t12 +0.49 ± 0.53 (+0.9) ×0.86, t18 −0.44 ± 0.59
  (−0.7) ×0.83, **t24 +0.97 ± 0.46 (+2.1)** ×0.85. Final weights (seed 186; related, string, random, route, worst,
  day-related): e.g. t24 6.7 / 6.0 / 12.0 / 7.9 / 10.8 / 6.2, t18 5.6 / 5.4 / 10.5 / 12.5 / 8.9 / 4.5; the
  day-related ruin ends lowest or near lowest everywhere, random / route / worst gain.
- **Verdict:** failed (t24 worse with t = 2.1, nothing clearly better; dropped after the screening).
- **Lessons:**
  - With 75–80% of the iterations accepted, the "accepted although worse" reward (+13) dominates the scores,
    so ALNS shifts weight to the most disruptive operators (random, route) — the wrong signal for an SA that
    is already hot. The hand-set mix of 003/007 is better.
  - The initial weights (0.15–0.40) are forgotten after the first segment (scores up to ~33): a spec flaw, but
    not the reason for the result.
  - Worst removal and the day-related ruin cost 10–22% of the iterations; g23 again profits from day-related
    removal (−1.2%, t = −1.4) but nothing else does.
