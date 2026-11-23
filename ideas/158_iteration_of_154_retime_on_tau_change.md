# 158 – Retime instead of re-simulating the days on a τ change

- **Parent:** 154
- **Date:** 2026-11-23

## Idea

When an insertion or removal changes a route's τ, `insertCustomer` and `removeMarked` re-simulated every day of
the route (`simulateDays`). New `retimeDays(r, tauNew, changed)`: the days whose stops changed are simulated
again as before; every other day whose first service start does not move keeps its schedule, distance,
lateness, return time and time maps, and only its cumulative waiting (`cw`, `key` of `PS`) shifts by −Δτ. The
first service start does not move if Δτ > 0 and the car waited at least Δτ at the first stop, or Δτ < 0 and the
first stop starts at its window opening. Other days are simulated again. Exact: same arrays, same decisions.

## Why

Part of the speed brainstorm of 2026-11-23 (profile of t24 at judge-level work):
- `bestInsertImpl` with the inlined `fastSlot` ~70%, the re-simulation after an insertion ~16%, the restore
  rebuilds ~3.5%;
- re-simulated days: 3.39M of 10.5M after insertions that change τ (23% of insertions), 1.14M after removals
  (61% of removals change τ);
- of the other days on a τ change, 66% (t24), 83% (u22a), 87% (t18), 99% (t06) are absorbed by the first stop.

Other items checked and dropped in the same brainstorm (counters on t24, u22a, t18, t06):
- the `sumLB` early return before the per-call setup: it fires on only 2–6% of the `bestInsertImpl` calls;
- an insertion-cost cache keyed by (customer, route state): only 5–6% of the calls repeat a pair on the big
  tests (21% on t06), mostly with a different bound;
- identical day sequences inside a route (dedupe): 68–100% of the day sequences are distinct;
- a day-level undo log instead of the restore rebuilds: at most the ~1.5% of the restore re-simulation.

No 2× design exists in the current architecture: the time is spread over the position loop.

## Expected effect

Decision-identical (`FIXED_ITERS` outputs byte-identical); 1.5–3% less time per iteration, possibly more on the
judge (fewer matrix reads, and the judge is memory-bound on the big tests); +0.01–0.03 points.

## Implementation notes

`retimeDays` replaces the two `simulateDays` calls on a τ change; the layout is unchanged there (a full day
already triggers `rebuild`). `total` is summed in day order exactly as in `simulateDays`. Checked with
`CHECK_REBUILD` and `FIXED_ITERS` identity; decided by a judge probe pair (`FIXED_ITERS` 8000, as in 154).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `693e922` (code), probes `0ed853c` (new) and `2d578ae` (old), both `FIXED_ITERS` 8000, submitted
  2 minutes apart; normal build `a1768b8` (same source as `693e922`).
- **Identity:** `FIXED_ITERS=15000` outputs byte-identical to `75bc418` on t04, t06, t12, t18 ×2, t24, u22a,
  u20a, u17a, m21a; `CHECK_REBUILD` (3000 iterations) found no mismatch on the same runs.
- **Local timing** (user time, 3 alternating runs, new / old): t24 0.986, u22a 0.980, t18 0.982, t06 0.996.
- **Judge probes:** identical cost on all 26 tests. Time new / old 1.009 (geometric mean of tests 6–25), faster on
  12 of 20, per-test ratios 0.92–1.15: this time the judge noise is larger than the effect.
- **Judge** (normal build `a1768b8`): **94.66** (the 6-draw mean of `75bc418` is 94.66).
- **Verdict: partial (kept).** Exact and strictly less work, but no measurable gain on the judge.
- **Lessons:**
  - The speed brainstorm found no 2× and no 1.1×: re-simulation on a τ change was smaller in time than in day
    counts; the cache and early-return ideas fire too rarely. Speed is exhausted in this architecture.
  - Side result (idea-1 diagnosis): on u22a, compute scaling is 1× 110.0M (6-seed mean), 10× 108.2M (−1.6%),
    100× 107.6 / 107.7M (−2.1%, 2 seeds); u20a 1× 82.6M, 10× 82.3M, 100× 82.4M. The urban many-window type is
    flat in compute: tests 20/22 need a different method, not speed. Correct long runs multiply `WORK_RATE`.
