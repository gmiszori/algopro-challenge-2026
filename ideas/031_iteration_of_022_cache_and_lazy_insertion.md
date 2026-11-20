# 031 – Exact insertion speedups: shared-day counting, cache-local lookups, lazy delay propagation

- **Parent:** 022 (code of `8bec36d`)
- **Date:** 2026-11-20

## Idea

Three exact speedups of `bestInsertImpl` (same decisions, verified by `cmp` of the `FIXED_ITERS` stdout):

1. **Shared-day counting.** The position loop increments `cnt[q]` for every day of the previous customer
   (`for (int q : daysOf[prevC]) cnt[q]++`), but only c's days are ever read. Iterate the set bits of
   `activeMask[prevC] & activeMask[c]` instead (≈ ⅓ of the work on t24).
2. **Cache-local matrix lookups.** Per slot, `fastSlot` reads `d/t(prev, c)` (a column of c: strided, a cache
   miss per slot on a 13–18 MB matrix), `d/t(c, next)` (row c) and `d/t(prev, next)` (random). Add a transposed
   copy `matT[c][x] = mat[x][c]`, so both lookups of c hit the two rows of c, which stay in L1/L2 during c's
   whole insertion; store the leg `d/t(prev, next)` of every slot in the route (`legD`, `legT`, slot arrays
   filled by `simulateDay`, moved like `preMax`). The delay propagation reads the next leg from `legT` too.
3. **Lazy delay propagation.** `fastSlot`'s cost has a cheap part (capacity, no-wait duration, distance, c's own
   lateness) and an O(L) part (the lateness increase of the later stops). The increase is ≥ 0, so the cheap
   part is a lower bound. Phase 1 per position: cheap parts of all days, infeasible → skip, `run` (with the
   cheap costs) ≥ limit → skip. Phase 2 only for surviving positions: complete the exact cost of each day
   (cached) and the original loop. Decision-identical: every per-day increment of `run` is ≥ 0 (rounding is
   monotone), so "some prefix of the exact `run` reaches the limit" ⟺ "the full exact `run` reaches it", and
   both outcomes of the original loop (pruned, infeasible) are the same "skip this position".

## Why

The probe of 030 measured that half the compute costs 3.0 judge points (tests 11–25). `bestInsertImpl` is
63–72% of the run time on t24/g22 (sampling profile of `8bec36d`): line 675 (`fastSlot`) 43–57%, the
position loop (661–665) 17–20%.

## Expected effect

`FIXED_ITERS` identical stdout (t04–t24, seeds 1–3, plus g20/g22). Time per fixed iteration count −25% or more
on t24 and g22 (user time, alternating runs).

## Implementation notes

- Do the three steps one at a time, each with the `cmp` check and a timing check (fixed iterations,
  `FIXED_ITERS=3000`, t24, g22, t18, alternating base/new, 3 runs each).
- `CHECK_REBUILD` must also compare `legD`/`legT`; `CHECK_FAST` must still pass.
- Lazy part: `fastState` gets a fourth state "cheap part only" (cheap cost, cheap lateness, infeasible flag);
  completing it adds the propagation (and computes the OK / LATER_TAU status from the final return time,
  exactly as now).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `f4629f5` (step 1 only; steps 2 and 3 were measured on uncommitted code and dropped), logged run
  `031` in `a1e0190`.
- **Results:** decision-identical (18/18 `cmp`: t04–t24 seeds 1–3, g20/g21/g22 seed 1, `FIXED_ITERS=3000`;
  `CHECK_REBUILD` + `CHECK_FAST` pass on t24, g22, t12). User time of `FIXED_ITERS=15000` runs (mean of 3,
  alternating, single copy):

| Variant | t24 | g22 | t18 |
|---|---:|---:|---:|
| base `8bec36d` | 3.86 s | 6.77 s | 1.50 s |
| step 1 shared-day counting (kept) | 3.75 s (−3%) | 5.98 s (−12%) | 1.35 s (−10%) |
| step 1 + 2 (transposed matrix + leg arrays) | 4.01 s | 6.09 s | 1.44 s |
| step 1 + 2b (transposed matrix only) | 3.94 s | 6.13 s | 1.36 s |
| step 1 + 3 (lazy delay propagation) | 3.81 s | 5.85 s | 1.40 s |

  Logged run (seed 12345): t04 2,536,421.96 / t06 34,410,823 / t12 25,266,775 / t18 70,510,670 / t24
  209,448,840, sum 4.7917.
- **Verdict:** partial (step 1 kept: exact, −3 to −12%; steps 2 and 3 do not pay on the M5).
- **Lessons:**
  - The insertion loop is throughput-bound, not latency-bound: about 2·10⁹ (day, slot) evaluations per t24 run,
    ~4 ns each. The column misses of the matrix are hidden by the M5's caches (the judge's may differ, but we
    cannot measure it), and the delay propagation is short on average. No 2× is left in micro-optimisation of
    `bestInsertImpl`; a big speedup would need fewer evaluated slots (an algorithmic change).
