# 047 – Lateness slack: O(1) slot evaluation when the delay causes no new lateness

- **Parent:** 046 (code of `184b939`)
- **Date:** 2026-11-21

## Idea

`fastSlot` (cost of one day with c inserted at one slot) walks forward from the slot through the day until
waiting absorbs the delay, to get (a) the lateness change of the later stops and (b) the new return time. On
duration-bound routes (t24: little waiting) that walk often runs to the end of the day.

(b) is available in O(1) from the stored time maps: `ret = max(arr + sufA[slot], sufB[slot])`.
(a) is exactly zero if the delay δ at the next stop is within a **lateness slack** (forward time slack in the
spirit of Savelsbergh), precomputed per stop in `simulateDay`'s backward pass:

- old arrival at stop j: `arr_j = dep_{j−1} + t(prev, s_j)` (j = 0: τ + t(0, s_0)); waiting `wait_j = st_j − arr_j`;
- a delay δ at arrival raises the start above max(st_j, B_j) (= new lateness at j) only if
  δ > `H_j = max(st_j, B_j) − arr_j`; it reaches the next stop reduced to max(0, δ − wait_j);
- `LS_j = min(H_j, wait_j + LS_{j+1})`, `LS_L = ∞`.

In `fastSlot`: if `δ = arr_new − arr_k ≤ LS_k`, the later stops' lateness is unchanged and the return time comes
from the time maps; else the exact loop as today. Results are bit-identical (integer times, same formulas).

## Why

- Counters (`FIXED_ITERS=15000`, t24): 1.04M `bestInsertImpl` calls, 57M `fastSlot` evaluations, ~3 µs per
  call although only 55 slots and 3.7 day steps per position are evaluated: the per-slot delay walk is the
  suspect. `bestInsertImpl` is ~71% of the time after 046.

## Expected effect

−5 to −20% time on t24/g22 (duration-bound days), less on tests with much waiting; identical decisions.

## Implementation notes

- New per-stop array `lslack` (size `offV[Q]`, sized in `simulateDays`, filled in `simulateDay`'s backward
  loop after st/dep are known); compared in `checkRebuild`.
- `fastSlot`: after `arr` (new arrival at stop k) and only if `k < L`: `arrOld = (k == 0 ? τ : dep[v + k − 1])
  + TT(prev, next)`; if `arr − arrOld ≤ lslack[v + k]`: `ret = max(arr + sufA[b + k], sufB[b + k])`, no loop.
  k == L: as today (no later stop; `ret = arr`).
- Also measured on the side (not part of the idea): retiming the other days on a τ change instead of
  re-simulating them (−1% to +1%, dropped).
- Verification: `CHECK_FAST` + `CHECK_REBUILD` on t24, t18, g22, t12, g21; `same.sh` 18/18; `tm.sh` 5 reps.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (measured and discarded uncommitted; the notes above are complete).
- **Results:** `CHECK_FAST` + `CHECK_REBUILD` clean on t24, t18, g22, t12, g21, t04; `same.sh` 18/18. User time
  (`FIXED_ITERS=15000`, 5 reps, vs `184b939`): t24 3.18 → 3.15 s (−1%), t18 0.92 → 0.93, g22 5.25 → 5.22.
  Side measurement, retime on a τ change: t24 3.16 → 3.20, t18 0.93 → 0.92, g22 5.31 → 5.24 (dropped).
  Counters (t24, 15000 iterations): 1.04M `bestInsertImpl` calls; 257 cached slots per call, 55 evaluated
  (21%), 3.7 day steps per position. `fastSlot`: 50.8M calls, delay loop 9.7 steps per call, runs to the end
  of the day in 92%, changes later lateness in 52%. The slack shortcut fires in 45% of the calls (t24), 31%
  (g22), 40% (t18), covering 35% / 25% / 33% of the loop length; a "pure late shift" O(1) case (no waiting
  after the slot, δ below every non-late margin) would cover another 0–2%.
  Line profile of a `noinline` `fastSlot`: 67% of its samples on the loop lines.
- **Verdict:** failed (exact but no measurable gain).
- **Lessons:** skipping a third of the delay-loop steps saves ~1%: the loop's own work is cheap, and the line
  profile charges the stalls of the random matrix and array loads (TT/D of prev, c, next; A, B, W; route
  arrays) to the instructions after them. `fastSlot` is bound by memory latency, not instructions (as 031
  found for the slot loop). Further exact speedups need fewer slot evaluations, not cheaper ones.
