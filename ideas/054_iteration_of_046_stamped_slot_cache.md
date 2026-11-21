# 054 – Stamped slot cache instead of per-call clearing

- **Parent:** 050 (code of `8f09f60`)
- **Date:** 2026-11-22

## Idea

`bestInsertImpl` clears its slot cache (`fastState`, `slotTau`, ~257 entries) on every call. Mark entries
valid by a per-call stamp instead (stamp << 2 | state in one unsigned; a stamp array for `slotTau`).

## Why

- Profile of `184b939`: `_M_fill_assign` from the R&R ≈ 2.7% of the time.

## Expected effect

−2% time, identical decisions.

## Implementation notes

- `CHECK_FAST` on t24, g22, t18; `same.sh`; `tm.sh` 5 reps vs `184b939`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (discarded).
- **Results:** `CHECK_FAST` clean, `same.sh` 18/18. User time (`FIXED_ITERS=15000`): g22 5.41 → 5.52 s, t18
  0.93 → 0.95 s, t24 3.19 → 3.23 s (+1–2%).
- **Verdict:** failed (slower).
- **Lessons:** clearing ~257 bytes is cheaper than the extra 4-byte state and stamp loads in the hot loop;
  the profile's fill share is mostly page-resident memset, not a real cost.
