# 168 – What is left in the insertion scan

- **Parent:** 167 (old route and old position first)
- **Date:** 2026-11-23

## Idea

Measure where the insertion work after 165 and 167 sits, and cut what can be cut exactly:
- **A** cache the result per (customer, exact route content);
- **B** use the acceptance threshold as the starting bound of `reinsert`;
- **C** reject the other routes day by day with a better choice of the day;
- **D** start the old route's scan right after the old predecessor (167 starts at the gap before it); variant 2 also
  starts after the neighbour in the other routes.

## Why

`bestInsertImpl` is still 64–75% of the time (sampling profile: t24, u22a, m21a).

## Expected effect

Same decisions up to ties, 10–20% less time, about +0.1 points.

## Implementation notes

Diagnostics only (patched copies in build/x168, not committed); D is a negative `hint` in `bestInsertImpl`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none, nothing was adopted.
- **A:** the same (customer, route content) pair comes back in 4.3–11.2% of the other-route calls and 0.2–1.5% of the
  first-route calls (t24, u22a, m21a, g19, g23; seed 1, 12000 iterations): not worth a cache.
- **B:** only 1.1–1.7% of the insertions end a move early (the search accepts most moves). Not implemented.
- **C:** oracle on every 7th other-route call: independent day minima reject 86–93% of the calls, but the ideal choice
  of days needs 16.0–32.8 slots, against 14.5–22.9 slot evaluations in the calls that it rejects now. The current
  scan is already below that oracle.
- **Known answer for the first route** (bound = its result): slot evaluations 0.79–0.94, propagation steps 0.61–0.84.
  An upper limit, for a part of the time only.
- **D:** time at `FIXED_ITERS` 12000 (9 instances × 8 seeds, user time, against 167): after the old predecessor 0.995,
  also after the neighbour 0.992 (per instance 0.979–1.004). Quality not screened.
- **Verdict:** failed (no cut above 1% found).
- **Lessons:** after 165 and 167 the number of slot evaluations is near what the bounds allow; the rest of the scan's
  cost is the evaluation itself, which was micro-optimised many times (031 … 145).
