# 177 – Lazy rest of the route, distance first in fastSlot

- **Parent:** 168 (what is left in the scan), 165 (insertion scan rewrite)
- **Date:** 2026-11-24

## Idea

Two exact (decision-identical) changes in the insertion scan:
- **Lazy rest:** `tauRest` and `restCur` (a loop over the days on which c is inactive) are computed at the first position that
  survives every pruning, not at the start of every call; the loop runs over the set bits instead of testing every day.
- **Distance first:** `fastSlot` computes the distance cost and compares it with the limit before it loads the capacity,
  duration and schedule arrays.

## Why

Measured (6000 iterations, seed 1): only 25% (t24), 23% (u22a), 28% (r16), 37% (t18), 47% (g23) of the calls reach a position
where the rest is needed. The distance and lateness bounds alone prune 58–88% of the positions (145), but `fastSlot` first loads
three capacity arrays and the schedule. The judge is memory-bound on big tests (066), so skipped loads may count more there.

## Expected effect

Local time −2 to −6%; the judge decides (probe).

## Implementation notes

Patched copy build/x178/fs.cpp, macros `LAZY_REST`, `DIST_FIRST` (default 1). A slot that the distance rules out returns
`FAST_LB` before the capacity checks, so an infeasible slot may be cached as a lower bound: the position is skipped
either way. Checked by identical outputs (md5) at `FIXED_ITERS` 12000.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the git log of `src/utvonal.cpp` (feat: idea 177); the distance-first part was not adopted.
- **Identity:** outputs (md5) equal to `99fe782` at `FIXED_ITERS` 12000: 12 runs of the four builds, then 18 runs (6 instances × 3 seeds)
  of the source; `CHECK_FAST`, `CHECK_REBUILD` and `_GLIBCXX_ASSERTIONS` builds clean on 6 instances.
- **Time, first screen** (6 instances × 3 seeds, user time, relative to the base): lazy rest 0.964, distance first 0.992, both 0.972.
  All relative to `99fe782`; the bit loop alone is 0.980.
- **Time, fresh seeds 11–18** (8 instances, alternating, against `99fe782`): lazy rest 0.974 (per instance 0.968–0.986, all below 1), the
  bit loop alone 0.989. Distance first was not repeated: it is slower than the lazy rest alone.
- **Judge:** five submissions of `59c6ccb` on 2026-11-24: 94.91, 94.80, 95.07, 94.69, 95.23, mean 94.94 (sd 0.21, se 0.10), max time
  9.906 s. The 14 draws since 167 before them had mean 94.79; the difference is within the noise and no fixed-work speed probe was run,
  so the judge neither confirms nor refutes the local speed gain.
- **Verdict:** partial, lazy rest kept (exact, locally −2.6%). Expected value from the notes (2× compute ≈ +0.5 points): about +0.02 points.
- **Lessons:** a loop that runs on every call must be checked against the share of calls that use its result.
