# 037 – Independent restarts, best of R (variance reduction)

- **Parent:** 031 (code of `e006b12`)
- **Date:** 2026-11-20

## Idea

Split the search time after the construction into R equal segments. Each segment runs the full R&R schedule
(hot → cold) from the same best start, with the RNG continuing (so each segment takes a different path). The
cheapest of the R results is output. R depends only on instance quantities (to be chosen from this
experiment, e.g. by N).

## Why

- The grouped type (g14, judge 14 and 19) is bimodal: ~30% of the runs end 6–13% worse (036), decided in the
  first ~3 s. With R independent tries, the chance that all are bad is ~0.3^R (R = 3: 3%).
- The judge results of the same algorithm swing by up to 13 score points on a test (19: 0.869 / 0.738,
  21: 0.773 / 0.863): the expected score suffers from the bad tail.
- 025: a *warm* restart from the best is worth only its compute. Here the restarts are independent (from the
  start, not from the best), which is a portfolio, not more annealing.
- Cost: each segment has 1/R of the compute. For compute-bound big tests that loses (025: half the compute
  ≈ +2–4% cost), hence R must shrink with N.

## Expected effect

Mid-size types (g14, t06, t12, g11, g07): mean −1% or better at R = 2–3 and smaller sd; big types (g19, t18,
t24, g20–g23): worse with R > 1 (to find the N threshold).

## Implementation notes

- Non-EVAL experiment knob: environment `RESTARTS` (default 1 = decision-identical). In `solve()` (and the
  `INIT` path untouched): `for r in 0..R-1: end = elapsed() + (searchEnd − elapsed()) / (R − r);
  ruinAndRecreate(best, end, out_r)`; keep the `out_r` with the lowest `solutionCost`.
- Smoke test: one g14 run with R = 3 (three R&R lines on stderr, sane cost). Then 10 seeds, R ∈ {1, 2, 3} on
  g14, t06, t12, g11, g19, t18; then decide the rule (R by N) and confirm on the big ones.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `c01f0e3` (environment `RESTARTS`, non-EVAL, default 1), reverted in `b95b8ac`.
- **Results:** smoke test g14 seed 1, R = 3: segments 19.52M (8 routes), 16.71M (7), 19.64M (8) → 16.71M.
  10 seeds, full speed, paired vs R = 1 (change of the mean cost ± se, t):

| Test | R = 2 | R = 3 |
|------|------:|------:|
| g14 | +0.46 ± 1.66% (t +0.3) | +2.46 ± 2.14% (t +1.2) |
| g19 | +0.16 ± 0.48% (+0.3) | +0.34 ± 0.46% (+0.7) |
| g11 | −0.10 ± 0.37% (−0.3) | +0.04 ± 0.17% (+0.3) |
| t06 | −0.06 ± 0.07% (−0.9) | −0.01 ± 0.09% (−0.1) |
| t12 | +0.03 ± 0.05% (+0.6) | −0.06 ± 0.08% (−0.7) |
| t18 | −0.25 ± 0.26% (−1.0) | −0.29 ± 0.29% (−1.0) |

- **Verdict:** failed (no test improves significantly; g14, the target, gets worse with R = 3).
- **Lessons:** the bad-basin probability is not fixed: it rises when a run is shorter (2 of 3 short segments
  ended with 8 routes), which cancels the best-of-R effect. t06/t12/t18 lose nothing with 1/3 of the time,
  so they are basin-bound, not compute-bound, but independent restarts do not reach a better basin either.
