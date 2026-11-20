# 010 – Effective lower-bound pruning in the insertion search

- **Parent:** 007 (current code: 009's commit `b1c5ea3`, same behaviour)
- **Date:** 2026-11-20

## Idea

Make the existing pruning in `bestInsertInRoute` actually prune, without changing any decision.

Today, for a position, the running sum starts at `restCur` (cost of the days on which c is inactive) and adds
the **full new cost** of each of c's days; it prunes when `total − r.total ≥ lim`. But `r.total = restCur +
Σ_{all days of c} dcost[q]`, so `total − r.total` is strongly negative until (almost) all days of c have been
added: the bound only bites at the very end. On t24 a customer is active on ~15 of 39 days, so nearly every
position evaluates all ~15 day slots.

Fix: run the sum over **deltas** with a valid lower bound for the days not yet evaluated:

- For each day q of c (k-th day), a lower bound `LB_k` of `newcost_q − dcost[q]`, computed once per call:
  - day empty in r (c alone on that day): `LB_k = S_t + P_t · max(0, D(0,c) + D(c,0) − Dfree_t)` with t the
    tariff of c (urban if `rcat[c] == 1`); lateness ≥ 0 is dropped;
  - day non-empty, no tariff switch possible (`rcat[c] == 0` or `r.urban[q]`): `LB_k = 0` (distance and
    lateness never decrease on an insertion, τ never decreases);
  - day non-empty, rural day and urban c: `LB_k = (S_1 + P_1 · max(0, ddist[q] − Dfree_1) + dpen[q]) −
    dcost[q]` (may be negative: the urban tariff can be cheaper on a short day).
- `sumLB = Σ_k LB_k`. If `sumLB ≥ min(bound, best)` before the position loop → return INF at once (no position
  can win).
- Per position: `running = sumLB`; for each day k: `running += (newcost_k − dcost[q_k]) − LB_k`; prune when
  `running ≥ lim`. Since every term `newcost_k − dcost − LB_k ≥ 0`, `running` is a lower bound of the final
  delta at every step, so the pruned positions are exactly ones that could not have been chosen.
- Fast path: `newcost_k = fastCost[idx]` (also for FAST_LATER_TAU, where it is the cost at the current τ, a
  lower bound). Slow path: start `running = sumLB + (rest − restCur)` (`rest ≥ restCur`), and use `slotCost`.
- Final delta when not pruned: `running` equals `total − r.total` of today's code (up to floating rounding);
  keep computing the exact `total − r.total` as today for the comparison with `best`, so the decisions are
  bit-identical.

## Why

- Profile of 006 on t24: `bestInsertInRoute` 56% of the time (self), most of it the per-position loop over
  c's days. The judge diagnosis after 007 says the big tests are iteration-bound and the judge machine is
  slower (judge t24 225.0M vs 213.9–221.9M locally). Large tests (judge 11–24) score 0.71–0.87: speed on large
  N is the biggest lever left.
- Doubling the time gave −2% on t18/t24 locally (006); on the slower judge it should matter more.

## Expected effect

- Bit-identical decisions: in a fixed-iteration mode (below) the final costs equal the baseline's exactly.
- Iterations: t24 ×1.5 or more, t18 ×1.3 or more.
- Mean cost (fresh seeds 6–10): t24 −1% or better, the other tests not worse than 1%.

## Implementation notes

1. **First commit (refactor), deterministic mode for the exactness test:** macro `FIXED_ITERS` (non-EVAL use
   only, default undefined). When defined: the multi-start construction runs exactly 5 attempts (the 3 fixed
   orders + 2 noisy ones) regardless of time, and ruin and recreate runs exactly `FIXED_ITERS` iterations with
   the temperature fraction `frac = iter / FIXED_ITERS` instead of the time fraction. Nothing changes when it
   is undefined. Commit this alone (`refactor: fixed-iteration mode for exactness tests`) and build the
   baseline from it: `build/base010` (non-EVAL, `-DFIXED_ITERS=3000`) and `build/v009` (non-EVAL, normal).
2. Implement the pruning as described. Also a `CHECK_PRUNE` build (behind the macro, non-EVAL): in every call
   additionally run today's unpruned logic and `abort()` with a message if the best delta (relative 1e-9) or
   `bestP` differ.
3. Exactness:
   - `CHECK_PRUNE` build on all 6 tests (normal time mode): no abort.
   - `-DFIXED_ITERS=3000` builds of the baseline and the new code, seeds 1–3, on t06, t12, t18, t24 (and t04):
     the final `cost=` must be **identical** per seed and test. Report them.
4. Speed: mean iterations per test, baseline vs new (normal builds, seeds 1–5). If you profile (`sample` on
   macOS needs the sandbox disabled), report the new top functions.
5. Commit (`perf: effective lower-bound pruning in the insertion search (idea 010)`), `tools/run_all.sh 010`
   (all feasible; if only the first test fails on time, rerun that test), commit results/log.csv, push.
6. **Deciding run:** `tools/compare.sh "build/v009 build/v010" "t06_budapest t12_budapest t18_budapest
   t24_kecskemet" "6 7 8 9 10" 4`, scored with `python3 build/score.py`. Keep if no test's mean cost is more
   than 1% worse (it is exact, so more iterations should not hurt); report the sum anyway.
- Risk: floating-point: compute the decision exactly as today (`total − r.total < best`), use `running` only
  for pruning, and prune with a tiny safety margin (`running ≥ lim + 1e-9 · max(1, |lim|)`) so that rounding
  can never prune a position that would have won.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
