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

- **Commit:** `a334b94` (`FIXED_ITERS` mode), `742b76f` (pruning; `bestInsertInRoute` wraps
  `bestInsertImpl<REF>`, `REF = true` is the unpruned reference used by `CHECK_PRUNE`), log `8cf7688`.
- **Results:** logged run of `742b76f`:

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 8.68 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 8.52 |
| t06 | 34,382,917.18 | 0.9772 | 0.933232 | 8.52 |
| t12 | 25,725,155.05 | 0.9485 | 0.853288 | 8.52 |
| t18 | 71,105,546.63 | 0.9887 | 0.966397 | 8.52 |
| t24 | 213,776,308.11 | 0.9823 | 0.947936 | 8.52 |

  Sum 4.6699 (007: 4.6827).

  Exactness: `CHECK_PRUNE` (every call compared with the unpruned search) without abort on all 6 tests plus
  4 extra seeds; a deliberately wrong bound (+3000) aborts at once. `FIXED_ITERS=3000`, seeds 1–3: final
  costs identical to the baseline on t04, t06, t12, t18, t24 (e.g. t24 223,918,714 / 228,564,982 /
  220,551,785 for both).

  Iterations, seeds 1–5, 009 → 010: t04 500k → 458k (×0.92), t06 67.6k → 73.0k (×1.08), t12 63.4k → 74.8k
  (×1.18), t18 55.0k → 61.2k (×1.11), t24 12.7k → 19.9k (×1.56). Mean cost seeds 1–5: t06 34.39M → 34.34M,
  t12 25.57M → 25.45M, t18 73.10M → 72.63M, t24 218.59M → 216.95M.

  Deciding run, seeds 6–10: t06 34.38M → 34.40M (+0.05%), t12 25.46M → 25.53M (+0.28%), t18 72.92M → 73.32M
  (+0.56%), t24 217.71M → 216.12M (−0.73%); sum 3.609 → 3.606. In this run iterations rose only on t24 (×1.21);
  compare.sh ran all 009 jobs before all 010 jobs, so load drift biased the iteration counts (fixed after
  this idea: binaries now alternate).

  Profile of 010 (top of stack, t24 / t18): `bestInsertImpl` 1090 / 1094, `rebuild` 407 / 536, `dayPass1`
  311 / 204, `dayCost` 210 / 113, memmove 181 / 101 → insertion ≈ 45–50%, rebuild + day simulations ≈ 30%.

- **Verdict:** partial. Exact as required; t24 iterations ×1.2–1.56 (prediction ≥ ×1.5 met in one of two
  runs), t18 ×1.11 (prediction ×1.3 missed). No measurable cost change locally (seed means agree in sign only
  on t24). Kept: it is decision-identical and faster on the large, iteration-bound tests, which matters more
  on the slower judge.
- **Lessons:**
  - The per-day lower bound prunes well only where customers are active on many days (t24: 15 of 39);
    on t18/t12 most of the time is outside the pruned loop.
  - Rebuild + day simulations are now ~30% of the time: the next speed target.
  - `FIXED_ITERS` + `CHECK_*` make speed work verifiable: keep using them.
  - compare.sh ordering biased comparisons (all runs of one binary first); fixed to alternate.
