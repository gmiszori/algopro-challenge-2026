# 167 – Old route and old position first

- **Parent:** 165 (insertion scan rewrite)
- **Date:** 2026-11-23

## Idea

`reinsert` scans the route a customer was removed from first, starting at its old position (the last stop before it
that stayed), and then the other candidate routes as before.

## Why

Diagnosis (judge-level fixed work, seed 1, six instances): the removed customer returns to its old route in 78–94% of
the insertions, while the first candidate route wins only 57–85%. Work of the candidate scans relative to the current
order: old route first 0.86–0.96, an oracle that scans the winner first 0.84–0.96. A tight bound early is what made 165
work.

## Expected effect

Same decisions up to ties; 5–10% less time, more on the urban many-window type.

## Implementation notes

`oldRoute` / `oldPred` are filled from the sequences of the touched routes before `removeMarked`. `OLD_FIRST` 0 = off,
1 = route only, 2 = route and position. The candidate set does not change; stale entries in other callers of
`reinsert` only change the order.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `c25005e` (`OLD_FIRST` 2); probes `0bb8471` (old order) and `77c2e05` (new), both `FIXED_ITERS` 8000;
  normal build restored in `172d0f8` (same source as `c25005e`).
- **Checks:** `CHECK_REBUILD` + `CHECK_FAST`, `CHECK_PRUNE` and `_GLIBCXX_ASSERTIONS` builds (1500 iterations; t04, t12,
  t24, u22a, r19): no mismatch, all feasible.
- **Local time** (`FIXED_ITERS` 12000, user time, 6 seeds, new / old): t24 0.975, u22a 0.818, u20a 0.823, u17a 0.960,
  g19 0.895, m21a 0.972, r16 0.960, t18 0.955, g23 0.938; geometric mean **0.920** (`OLD_FIRST` 1: 0.948).
- **Cost at equal work** (13 instances × seeds 11–16): pooled +0.01% (se 0.13), no row beyond 2 se.
- **Judge probes** (time new / old): geometric mean **0.951** on tests 6–25 (faster on 20 of 20), 0.944 on tests 11–25,
  total 0.951. Probe scores 91.96 (new), 91.77 (old).
- **Judge, normal build:** 94.97 (one draw, max time 9.905 s; 165 drew 94.55 and 94.99). One draw cannot resolve a gain
  of this size.
- **Verdict:** worked (speed, confirmed on the judge; the judge gains less than the M5: 0.951 vs 0.920).
- **Lessons:** the order of the evaluations is worth more than their cost: the search mostly puts a customer back
  where it was, and the bound from there rules out the rest. The route-order oracle has little left (≤ 0.04 more).
