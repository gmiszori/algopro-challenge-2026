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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
