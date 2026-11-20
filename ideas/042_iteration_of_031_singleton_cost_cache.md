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

- **Commit:** `d41bba9` (only candidate 1, the singleton cost cache; 2–4 were measured and dropped uncommitted).
- **Results:** all decision-identical (`same.sh` 18/18; 3 also `CHECK_REBUILD` clean on t24, t18, g22, t12).
  User time of `FIXED_ITERS=15000` runs (mean of 3–5, alternating):

| Candidate | t24 | t18 | g22 |
|------|------:|------:|------:|
| base `9125c35` | 3.75 s | 1.35 s | 6.00 s |
| 1 singleton cache | **3.57 s (−4.8%)** | **1.22 s (−9.6%)** | **5.89 s (−1.8%)** |
| 2 backup pool (vs base) | 3.73 | 1.33 | 5.93 |
| 3 retime on τ change (vs 1) | 3.58 vs 3.56 | 1.21 vs 1.20 | 5.90 vs 5.87 |
| 4 resets after the prune (vs 1) | 3.55 vs 3.52 | 1.20 vs 1.20 | 5.80 vs 5.77 |

  Logged run `042` (seed 12345): t04 2,536,421.96 / t06 34,441,872 / t12 25,730,792 / t18 70,265,573 / t24
  214,999,587, sum 4.6821. Judge (2026-11-21): **90.86** (`results/judge/d41bba9.txt`); the same decisions as
  `40e9b9b` (92.06): tests 22 0.708 vs 0.798, 18 0.910 vs 0.998, 17 0.857 vs 0.913, 15 0.938 vs 0.996.
- **Verdict:** partial (1 kept: −2 to −10% time, exact; 2–4 no measurable gain).
- **Lessons:** the `-fno-inline` profile overstates small functions (it showed 7% for the τ-change re-simulation,
  worth nothing in the real build); profile the real `-O2 -g` build. Real profile (t24): `bestInsertImpl` 62%,
  `simulateDay` 12% (half after insertions, a third in the rebuilds after the ruin), `moveDays` memmove ~7%,
  backup copies 2.5%. **One judge run of the same algorithm varies by about ±1 point in total** (92.06 vs
  90.86): single submissions say nothing about small changes, and the volatile tests (15, 17, 18, 19, 20, 22)
  decide the draw.
