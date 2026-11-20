# 045 – Gapped per-day layout: insertions stop moving the other days

- **Parent:** 042 (code of `d683f91`)
- **Date:** 2026-11-21

## Idea

A route keeps its per-day data (day sequences `dseq`, per-stop `st`, `dep`, `loadAfter`, per-slot `preMax`,
`sufMax`, `preA`, `preB`, `sufA`, `sufB`) in flat arrays with the days packed back to back. Every insertion
makes each of c's days one stop longer, so `insertCustomer` shifts every later day's segment of all 10
arrays (`moveDays`). Give each day segment spare capacity instead: day q owns `[offV[q], offV[q + 1])` but
uses only its first `lenV[q]` entries. An insertion then touches only c's own days (shift `dseq` inside the
day, re-simulate the day, as today); nothing else moves. Only if a day of c is full, the route is rebuilt
(fresh layout with new spare capacity). `rebuild` (after every ruin) lays the route out anew anyway.

Spare capacity per day: `2 + len / 8` stops.

## Why

- Profile of the real build (042): `moveDays` + its memmove ≈ 7% of the t24 run time (a t24 route has ~800
  day-stops × 10 arrays × 8 bytes = 64 KB moved per insertion, ~20 insertions per iteration).
- Exact (same values, same decisions), so every percent is free compute: 2× compute ≈ +3 points (030).

## Expected effect

−5 to −7% time per iteration on t24/g22, less on the rare-visit tests (shorter days); identical decisions.

## Implementation notes

- `GRoute` gets `vector<int> lenV` (stops per day); `dayLen(r, q) = r.lenV[q]`; `day(r, q)` unchanged
  (`dseq.data() + offV[q]`); `offS[q] = offV[q] + q` unchanged (a day's slot capacity = its stop capacity + 1).
- `rebuild`: count `lenV`, `offV[q + 1] = offV[q] + lenV[q] + 2 + lenV[q] / 8`, fill `dseq`, rest as today
  (`simulateDays` sizes the arrays by `offV[Q]`, `offS[Q]`).
- `insertCustomer`: slots and new Eq / τ as today (from the old arrays); insert into `seq`; if any day of c
  has `lenV[q] == capacity`: `rebuild(r)` and return. Else per day of c: shift its `dseq` tail by one inside
  the segment, put c, `lenV[q]++`; τ changed → `simulateDays`, else `simulateDay` for c's days and the total in
  day order (as today). `moveDays` is removed.
- `checkRebuild` (`CHECK_REBUILD`): compare `lenV` and, per day, the used entries of every array (the layouts
  differ legitimately), plus the per-day scalars, τ, Eq, total.
- Verification: `CHECK_REBUILD` + `CHECK_FAST` builds on t24, t18, g22, t12 (`FIXED_ITERS=1500`), `same.sh`
  18/18, `tm.sh` 5 reps vs `d683f91`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `67cb2bb`.
- **Results:** `CHECK_REBUILD` + `CHECK_FAST` (`FIXED_ITERS=1500`) clean on t24, t18, g22, t12, t04;
  `same.sh` 18/18 identical. User time of `FIXED_ITERS=15000` runs (mean of 5, alternating, vs `cfd3ce2`):
  t24 3.64 → 3.36 s (**−7.7%**), t18 1.22 → 1.01 s (**−17%**), g22 6.10 → 5.64 s (**−7.5%**).
  Logged run `045` (044 + 045, seed 12345): t04 2,536,421.96 / t06 34,383,639 / t12 25,298,765 / t18
  70,660,683 / t24 212,550,876, sum **4.7486** (best logged sum so far). Judge (2026-11-21, `67cb2bb`): **91.72**
  (single draw; 23 0.832, 24 0.897 low, 15 0.973, 19 0.867, 20 0.844 high).
- **Verdict:** worked (exact, −8 to −17% time).
- **Lessons:** the memmove of the packed layout cost more than the profile's 7% suggested on t18 (long route
  sequences with short days: every insertion moved almost the whole route). Memory traffic per insertion,
  not arithmetic, was the cost; spare capacity per day removes it with one rebuild on overflow.
