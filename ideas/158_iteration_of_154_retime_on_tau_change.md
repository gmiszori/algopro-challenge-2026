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

- **Commit:**
- **Results:**
- **Verdict:**
- **Lessons:**
