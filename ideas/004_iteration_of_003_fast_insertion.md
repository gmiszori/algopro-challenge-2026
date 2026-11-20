# 004 – Faster insertion evaluation (slot cache, duplicate positions)

- **Parent:** 003
- **Date:** 2026-11-20

## Idea

Make `bestInsertInRoute` (the hot spot of construction and recreate) much cheaper without changing its result:

1. **Slot cache.** Inserting c at position p of the full sequence means, on each active day q of c, inserting
   c at slot `k_q` of that day's subsequence. Many positions p share the same `k_q`. Evaluate each (q, slot)
   only once: pass 1 (feasibility, `E_q`) is cached per slot; pass 2 (cost at τ) is cached per slot together
   with the τ it was computed for and recomputed only if τ differs.
2. **Duplicate positions.** If the customer before position p shares no active day with c, positions p − 1
   and p give identical day sequences, so p is skipped.

The search itself (003) is unchanged. In addition, the seed of the random generator can be set with the `SEED`
environment variable in non-judge builds, so that ideas can be compared over several runs.

## Why

003 is iteration-bound on the big tests: t24 did only 4.8k iterations in 7.5 s and was still improving about
every 4th iteration. The scan currently costs O(positions × active days of c × day length) per route; with the
cache it becomes about O(positions × active days of c + Σ slot simulations), i.e. roughly the day length (≈ 10
on t24) times fewer simulations.

## Expected effect

- Same solutions for the same number of iterations (the evaluation is exact either way).
- Iterations per second: t24 ×3 or more, t18/t12 ×2 or more.
- Lower cost on t18 and t24 (averaged over 3 seeds), G/X t24 0.90 → ≥ 0.93.

## Implementation notes

- Per call: offsets `off[k]` for the k-th active day of c, slots `0 .. len(dayseq[q])`; arrays for slot state
  (unknown / feasible / infeasible), `E`, τ of the cached cost and the cost.
- `cnt[q]` (customers of day q before position p) is maintained as before.
- Skip rule: `p > 0 && (activeMask[seq[p−1]] & activeMask[c]) == 0` → same configuration as p − 1.
- Pruning by the bound stays as in 003.
- Comparison protocol: 3 seeds per test, 4 runs in parallel at most.
