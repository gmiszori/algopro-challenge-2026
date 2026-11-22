# 135 – O(1) no-lateness test in the delay propagation (exact speedup attempt)

- **Parent:** 098 (closed form of the delay propagation)
- **Date:** 2026-11-22

## Idea

Store per stop the minimum of the lateness keys over this and the later stops of the day (the free `pad` field
of `PS`). A delay x that is at most this minimum adds no lateness anywhere; since the cumulative waiting cw is
non-decreasing, whether the delay reaches the depot is one comparison with the last stop's cw. Applied in
`fastSlot`, `lateIncrease` and `laterSlotCost`. Exact: same decisions.

## Why

The user chose a speed rewrite (2× compute ≈ +1 to +1.5 judge points) as the way to 95.9. Profile of a t24 run
with the helpers kept out of line (`sample`, ~5800 samples): `bestInsertImpl` (own loop) 36%, `fastSlot` 28%,
`simulateDay` 15%, `laterSlotCost` 5%, `lateIncrease` 2%, the rest < 2% each. The work counts say
~12 propagation steps per `fastSlot` call on t24, the largest weighted work type (34%).

## Expected effect

−10 to −20% time per iteration on the big tests.

## Implementation notes

`MINKEY` 1 / 0.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the code commit of idea 135 (evaluated, reverted next).
- **Identity:** `FIXED_ITERS=15000` outputs byte-identical to `3259f5d` on t04, t06, t12, t18 ×2, t24 ×2, g20,
  g21, g22, g23, u17a, r25. `CHECK_FAST` (4000 iterations) found no mismatch.
- **Timing** (user time, 3 alternating runs each, new / old): t24 0.985, g22 0.984, u17a 1.012, r25 0.998,
  r19 1.002, t18 0.998. No speedup.
- **Verdict:** failed (exact, but no measurable gain).
- **Lessons:**
  - The propagation walks are short in time even when the work counts look large; `fastSlot`'s cost is its
    fixed part (capacity checks, 6 matrix reads, the bookkeeping), not the loop.
  - With exact speedups 045/046/087/098/126/129/130, transposed matrix (031) and granular positions (012, 103)
    already done or tried, no single hot spot is left for a 2× gain; the time is spread over tight loops.
