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

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `c6c4997` (results/log.csv, idea 004, 2026-11-20). Not submitted (no clear cost gain).
- **Results:** logged run (part of it ran in parallel with other tests, so with less CPU):

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 8.57 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 8.52 |
| t06 | 34,320,913.47 | 0.9790 | 0.938299 | 8.52 |
| t12 | 25,950,745.00 | 0.9402 | 0.831228 | 8.52 |
| t18 | 75,791,845.31 | 0.9275 | 0.797992 | 8.52 |
| t24 | 233,208,939.52 | 0.9005 | 0.730167 | 8.52 |

  Sum of the 5 local scores: 4.2668 (003: 4.1192, but single runs are noisy).

  Seeds 1–3 (`tools/compare.sh`, 4 runs in parallel), mean cost and iterations, 003 → 004:
  t12 26.29M → 26.36M (17k → 55k iterations), t18 79.76M → 77.20M (21k → 49k), t24 229.44M → 235.43M
  (5.8k → 8.3k). Extra t24 seeds 4–7: 003 233.6M, 004 235.8M (7-seed means: 231.8M vs 235.7M, per-seed
  spread ±5M). t06 seeds 1–4: 34.86M.

- **Verdict:** partial. Exact (construction costs identical), iterations ×3.3 on t12 and ×2.4 on t18, but only
  ×1.4 on t24 (prediction ×3 ✗); costs unchanged within noise (t24 G/X ≥ 0.93 ✗).
- **Lessons:**
  - Profile on t24 after 004: dayCost 35%, dayPass1 24%, building temporary sequences 25% → per-slot full
    simulation still dominates → idea 005.
  - Same seed ≠ same run: the search is time-bounded, so iteration counts and results depend on the CPU
    load. Compare means over seeds, run at most 4 in parallel.
  - On t12/t18 doubling the iterations did not lower the cost → the search, not speed, limits these tests.
