# 214 – Lean route state and dead code

- **Parent:** 178 (code cleanup), with 045/046/158/165 (route state)
- **Date:** 2026-11-25

## Idea

Review of the whole program (user's order): question the structure, remove what is not needed, and win time from it.
Profile of one iteration (8 instances, fixed work): scans of the old route 29–46%, scans of the other routes 21–46%
(with the call bound 9–22%), **state maintenance 22–31%** (`insertCustomer` 11–20%, `removeMarked` 6–9%, undo 2–4%),
bookkeeping (`compact`, `switchBound`, totals) 1.5–3.5%.

The route state holds data that an evaluation does not need:

1. **Time maps** (`preA/preB/sufA/sufB`, `slotEq` and its cache). They give the return-time constant of a day with c
   inserted. An insertion never lowers tau, and for x >= tau the map max(x + alpha, beta) equals
   max(x + alpha, value at tau): so the smallest feasible tau after the insertion is max(tau, ret_new(tau) − M), with
   `ret_new` the return time that `fastSlot` computes already.
2. **`Eq`** of every day: only a removal can lower tau. If tau = T it stays; if a day that the removal does not touch has
   ret = tau + M with waiting, tau stays too. Only otherwise are the return-time constants computed (`dayPass1`).
3. **`dep`** = `st` + V; `st` fits into the unused field of the per-stop record `PS`.
4. **Branches for a negative delay** in `fastSlot` / `laterSlotCost`: impossible, the triangle inequality is guaranteed.
5. `compact` moves every route on every accepted move, also when no route is empty; `switchBound` walks over all routes and
   days also if no urban customer was removed.
6. Dead or doubled data: `E`/`F` next to `efm`, `A/B/W/rcat` next to `cust`, the test code of `CHECK_SPLIT`, `ROUTE_CAP`.

## Why

State maintenance was reduced twice (046, 158, 165) but the set of arrays was never questioned. 10% less time is worth
about −0.06% cost on the compute-bound tests (2x = −0.40 to −0.47%), about +0.05 to +0.1 points in total.

## Expected effect

Identical decisions, 5–10% less time, 2–4 KB less code.

## Implementation notes

Steps 1–4 in one go, then 5, then 6; after each step the outputs are compared with the release. `WORK` counters are kept as
before, so that the fixed-work outputs are comparable.

**Rule (fixed in advance).** Adopted if (a) the outputs are byte-identical at fixed work on all dev instances (small, large,
gen11, y01–y10), seed 5 and 6, (b) `CHECK_REBUILD`, `CHECK_FAST`, `CHECK_PRUNE` pass on 6 instances, ASan on 10, fuzz 40 of 40,
(c) the time at `FIXED_ITERS` 8000 is at most 0.97 of the release (8 instances, 3 alternating runs, one process), and no instance is
slower than 1.01. Parts that do not save time but shorten the code are kept if they cost no time. If it passes: five
submissions (mean, sd). Cost: about 15 minutes of machine time.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Status:** in progress
