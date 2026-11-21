# 104 – Packed per-slot record for the fast slot evaluation

- **Parent:** 099
- **Date:** 2026-11-21

## Idea

Pack everything `fastSlot` reads about slot j of a day into one 64-byte record per slot (prev/next stop,
departure from prev, service start of next, the three load values, the wait sums and key/priority of the next
stop, `TT`/`D` of the leg prev→next). `simulateDay` fills it; `fastSlot` reads only the record, the per-day
values and the two matrix entries with c. Decision-identical.

## Why

The judge is memory bound (066). One `fastSlot` call reads about eight separate arrays at the slot index, that is
about eight cache lines, plus a matrix line for the leg prev→next.

## Expected effect

Judge time per iteration −10% or more; locally neutral.

## Implementation notes

All values fit in `int`; sufMax at the end of a day is `FS_NEG` (the capacity test stays false). The
propagation loop takes stop k from the record and the rest from `ps`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `37c7ad1` (reverted), probe `e39c07b`, `results/judge/e39c07b.txt`.
- **Results:** bit-identical outputs (4 tests, FIXED_ITERS 3000), checks build clean. Local time +4% (r17, t24).
  Judge probe: tests 6–25 24.56 s vs 23.06 s (`30adb93`, same decisions), ×1.065; slower on 19 of 20 tests
  (only t22 ×0.95).
- **Verdict:** failed.
- **Lessons:** the slot arrays are not the judge's bottleneck (they stay in cache across the position loop); the
  extra 64 bytes written per slot in every simulation cost more than the saved reads.
