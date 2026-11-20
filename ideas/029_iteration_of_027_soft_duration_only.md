# 029 – Soft duration only, with feasibility escalation

- **Parent:** 027
- **Date:** 2026-11-20

## Idea

Two changes to 027:
1. **Capacity stays hard** (macro `PENALTY_CAP`, default 0 in this iteration): only the route duration M is soft.
2. **Escalation:** if the current solution has had a duration excess for more than `ESC_ITERS = 200`
   consecutive iterations, every 100-iteration window doubles λM (instead of the 15–25% share rule) and the
   upper clamp of λM is lifted to λM0 · 10⁶. This guarantees a return to feasibility.

## Why

027 screening (`SLOW=4`, seeds 206–220): t18 −0.72% (t = −2.4), but on t24 five of 15 seeds never became
feasible again (100% of accepted states had a **capacity** excess; λC grew only ×1.2 per 100 iterations and the
output stayed the 547M start). t18's gain came from duration alone (capacity excess 0% of accepted states on
t18). On the 10 t24 seeds that stayed healthy, t24 was neutral (−2.0 … +3.0%).

## Expected effect

t18 −0.5% or better (t ≤ −2) as in 027; t24 no stuck seed (all costs < 240M) and not worse with t ≥ 2;
g20/g21/g22/t12 neutral.

## Implementation notes

- `PENALTY_CAP` (default 0): in `dayPass1<SOFT>` the capacity tests stay active when `PENALTY_CAP == 0`; in
  `fastSlot` a capacity excess returns `FAST_INFEASIBLE` in every mode; λC is unused.
- Escalation: count `infStreak` = iterations since the current solution last had zero duration excess
  (reset on every accepted feasible state and on rejection when the current state is feasible). In the
  100-iteration adaptation: if `infStreak > 200`, `lamM *= 2` with clamp `[λM0/100, λM0·1e6]`, else the 027 rule.
- Same screening as 027 (`SLOW=4`, seeds 206–220, g20/g21/g22/t18/t24/t12), paired vs `PENALTY=0`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `a1dba6b` (`PENALTY=1`, `PENALTY_CAP=0` default), reverted in `a51c138`. The 027 code plus `PENALTY_CAP`
  and the escalation. Default decision-identical (`cmp` t06, t24 seed 1,
  `FIXED_ITERS=3000`). CHECK builds as in 027: no abort, all feasible; escalation fired on t24 (6×) and g22 (4×).
- **Results:** screening `SLOW=4`, seeds 206–220, `PENALTY=1 PENALTY_CAP=0` vs `PENALTY=0`:

| Test | Mean `PENALTY=0` | Mean 029 | Change | t | Iters |
|------|------:|------:|------:|---:|---:|
| g20 | 53.93M | 53.97M | +0.08 ± 0.24% | +0.3 | ×0.94 |
| g21 | 162.91M | 163.69M | +0.49 ± 0.34% | +1.4 | ×0.92 |
| g22 | 78.24M | 77.99M | −0.28 ± 0.58% | −0.5 | ×0.95 |
| t12 | 25.56M | 25.56M | −0.01 ± 0.31% | −0.0 | ×0.95 |
| t18 | 72.41M | 72.29M | −0.15 ± 0.50% | −0.3 | ×0.92 |
| t24 | 221.72M | 222.82M | +0.53 ± 0.77% | +0.7 | ×0.77 |

  No stuck seed any more (t24 215.5–229.4M).
- **Verdict:** failed (neutral everywhere at 5–23% fewer iterations; the t18 −0.72% of 027 was not
  reproduced with duration alone).
- **Lessons:** the escalation works (no stuck runs), but soft duration does not open better basins: the
  t18/t12 basin problem is not caused by the hard M limit. With 027 and 029 the soft-constraint direction
  is closed.
