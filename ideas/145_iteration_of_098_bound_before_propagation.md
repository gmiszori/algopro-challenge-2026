# 145 – Bound pass before the delay propagation (design check)

- **Parent:** 098 (closed-form delay propagation), 144 (compute scaling)
- **Date:** 2026-11-22

## Idea

Speed-rewrite design check. In `bestInsertImpl` every evaluated (position, day) slot runs `fastSlot`
including the delay propagation over the later stops (`W_PROP`, ≈ 48% of the weighted work, ≈ 19 steps per
`fastSlot`) before the position can be pruned. A cheap bound pass over all of c's days first (fee, distance,
c's own lateness, capacity and duration checks, the idea-055 extra; the propagation only adds lateness when
the triangle inequality holds) could prune most positions without any propagation, with the same result.

## Why

144: a 2× faster core loop is worth about −0.5%. This was the only structural redundancy found in the hot
loop.

## Expected effect

Speedup, if most propagation happens at positions that the bound prunes.

## Implementation notes

Measurement only (debug `MEAS` build, not committed): `lbSlot` = `fastSlot` without the propagation; per
position the bound sum over c's days against the pruning limit; propagation steps counted per position.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (measurement on `0fbe281`).
- **Measurement** (fixed work, seed 1; t24, t12, u22a, y19a):
  - Positions the bound alone prunes: 58–88%.
  - Share of all propagation steps that fall in those positions: 22%, 22%, 23%, 54%.
- **Verdict:** failed (design check). The saving is about 22% of the propagation (≈ 10% of the work) minus
  the extra bound pass: about 1.1×, not the 2× that would be worth the rewrite.
- **Lessons:**
  - The expensive propagation is concentrated at the competitive positions, which need the exact cost anyway.
  - The rest of the work is spread out (`simulateDay` 23%, position visits 10%, `fastSlot` 10%, copies 6%).
  - With no credible 2× design, the speed rewrite (direction A of 144) is stopped.
