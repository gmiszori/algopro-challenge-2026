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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
