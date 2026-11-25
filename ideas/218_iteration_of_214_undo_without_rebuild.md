# 218 – Undo without rebuilding the routes

- **Parent:** 214 (sequence-only backups: 059)
- **Date:** 2026-11-25

## Idea

`undoMove` rebuilds every touched route from its sequence. Skip the rebuild if the sequence did not change, or restore a full copy
of the leaner state of 214.

## Why

Exact speed-ups are the part that still pays.

## Expected effect

Byte-identical; at most the share of the undo in the time.

## Implementation notes

Profile only (`build/x189/prof5.py`, cycle counter, `FIXED_ITERS` 8000), 7 instances. The profile was made before this file was written.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Results:** share of the time: undo 1.4–2.8%, remove 4.0–8.2%, recreate 88.5–94.3% (of which `insertCustomer` 7.2–13.8% of the total).
  Only 0.9–3.2% of the undone routes end with their old sequence. The profile covers the first 8000 iterations (rejected 13–34%).
- **Verdict:** failed (diagnosis): the ceiling of a perfect undo is 1.4–2.8% in this phase.
- **Lessons:** what is left is the scan (about 80%).
