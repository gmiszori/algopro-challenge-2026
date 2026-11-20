# 042 – Exact speedups outside the insertion search (singleton cost cache)

- **Parent:** 031 (code of `9125c35`)
- **Date:** 2026-11-21

## Idea

Profile the real `-O2` build again and remove work outside `bestInsertImpl` that does not change any decision.
Candidates found in the profile (t24, `FIXED_ITERS`, `sample`):

1. **Singleton cost cache.** On K = N tests every `reinsert` builds the route `{c}` (a `GRoute` with ~20
   vectors, `rebuild`, `simulateDays` over all Q days) only to compare its cost with the best insertion. The
   cost of `{c}` depends on c alone: compute it once per customer, build the route only when it is opened.
2. **Backup pool.** `touch()` copy-constructs the touched route (~20 allocations) every iteration; a persistent
   pool with copy-assignment (capacity reused) and `swap` on undo.
3. **Retime on a τ change.** When an insertion moves τ, `insertCustomer` simulates every day again; only the
   start times, lateness, return time and cost depend on τ, and the shift is absorbed by the first waiting
   stop: update only those until a start time is unchanged.
4. **Cache resets after the prune.** `bestInsertImpl` resets its slot caches before the route-level lower-bound
   prune; move them after it.

## Why

Compute is the lever on tests 11–25 (025, 030: 2× compute ≈ +3 judge points); the insertion search itself is
throughput-bound (031), but ~35% of the time is elsewhere (`insertCustomer` updates, rebuilds after the ruin,
copies). Every exact percent is free.

## Expected effect

A few percent less time per iteration each; same decisions (`FIXED_ITERS` identity).

## Implementation notes

- Each candidate separately: `build/x031/same.sh` (18 cases identical) and, where it touches the incremental
  arrays, a `CHECK_REBUILD` build on t24, t18, g22, t12; then `build/x031/tm.sh` (`FIXED_ITERS=15000`, user
  time) against the previous version. Keep only what is measurably faster.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
