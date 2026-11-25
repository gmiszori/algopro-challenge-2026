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

- **Commit:** `04d232f` (code, 95,075 bytes; before 99,662).
- **Time at `FIXED_ITERS` 8000** (user time, 8 instances, best of 3 alternating runs, one process, against `504368b`): geometric mean
  **x0.857**, per instance 0.831 (r22) to 0.884 (q23b), all outputs byte-identical. By step: steps 1–4 x0.876; day-level capacity
  test, `compact` only if a route is empty, `switchBound` with bit masks x0.991; the day data in one record (`Day`) with the route
  masks `run` / `urb` x0.989; the rest (doubled data) neutral. Integer arithmetic in `callExcluded` x1.013 (slower, dropped).
- **Identity:** fixed work (a quarter of the work, whole pipeline), all calibrated dev instances and the official samples, seeds 5
  and 6: 172 of 172 outputs identical. `CHECK_REBUILD` + `CHECK_FAST` (with the new tau check) and `CHECK_PRUNE`: 20 of 20
  clean. ASan + UBSan: 10 of 10 clean.
- **Fuzz** (seeds 21400–21439): 39 of 40 valid, longest 9.95 s. The invalid one (f21418, N 871, K 21, afternoon windows) is
  also invalid with the release `504368b` (3 of 3 runs each): the tight-K class of 157 / 180, not a change of this idea. The rule said
  40 of 40, so **by the letter it is missed**: the submissions are the user's decision.
- Process note: the code was committed and pushed in the same command that counted the fuzz results, so the commit came before
  the failing instance was examined.
- Found in the measurement: per reinsertion 3–4 candidate routes; first route 26–102 slot evaluations, other routes 9–32; 4 positions
  of the first route are evaluated in full. The number of evaluations is near its floor; the gain came from the
  state, not from the search.
- **Judge:** five submissions of `33728ac` (214 + 215): 91.45, 91.09, 91.52, 90.67, 91.28: mean 91.202, sd 0.341, se 0.152. Against 210 (91.024, se 0.076, the same search without the speed-up): +0.178 (t 1.0); against 193 (91.151, se 0.085): +0.051 (t 0.3). The sign is right, not distinguishable.
- **Verdict:** worked (exact, −14% time); expected about −0.09% cost on the compute-bound tests, 0.05 to 0.1 points, below what
  five submissions can show (se 0.08).
- **Lessons:** the set of stored arrays had never been questioned: the time maps were only needed for a number (the return
  time) that the evaluation computes anyway. A closed-form update replaces a re-simulation.
