# 222 – Closed-form retime and one value per slot

- **Parent:** 214 (lean route state), with 158 (retime), 129 (evaluation order), 219 (time price)
- **Date:** 2026-11-25

## Idea

Second package of exact speed-ups (the decisions stay the same). PC profile of the present code (t24 / r20 / s13a): `fastSlot` 25 / 22 / 26%,
`bestInsertImpl` itself 21 / 27 / 29%, `callExcluded` 13 / 19 / 8%, `simulateDay` 9 / 5 / 10% (two thirds of it from `retimeDays`), `insertDay`
and `removeDay` 3–5% each, `candRoutes` 3–4%.

1. **One value per slot** in the scan: `slotAdd` = cost − lower bound + extra (1e300 if the slot is infeasible) replaces three loads and two
   branches per day; the evaluation order holds the offset and the day next to the index.
2. **Closed-form retime**: when tau changes, a day with a first stop that moves is not simulated again; the waiting absorbs a later departure
   (`key`, `cw`), an earlier one is limited by the windows. The days with a removed or inserted customer are first updated at the old tau
   (`removeDay` / `insertDay`) and then shifted as well.
3. **Removal**: the return-time constant (`dayPass1`) is computed only for the days whose present return is later than tau + M.
4. Flat arrays for the candidate routes; `liveRoutes()` only if a new route would be cheaper.
5. **Time price** of 219 with two constants (`LAM_F0`, `LAM_T`) instead of a division per slot. Only this one changes the rounding.

## Why

2x compute is worth about −0.4% cost on the compute-bound types, so 6% speed is about −0.035% or +0.05 points. Small, but certain and additive.

## Expected effect

Identical decisions, about 6% less time.

## Implementation notes

Prototypes `build/x189/scan.py`, `retime.py`, `retime2.py`, `step3.py ha`, `step5.py 1`. They were timed before this file was written (10
instances, user time at `FIXED_ITERS` 8000, best of 3, one process): 1 alone x0.982, 1–2 x0.960, 1–4 x0.951, 1–5 x0.940. Dropped, slower: the
slot bounds of `callExcluded` kept for the scan (x1.008), a distance pre-check in `callExcluded` (x1.030).

**Rule (fixed in advance).** Adopted if (a) steps 1–4 give byte-identical outputs to `1400807` and steps 1–5 to `1400807` with only the price
formula of step 5, on all dev instances, gen11–gen13 and the official samples (`FIXED_ITERS` 8000, seed 5); (b) 20 of 20 `CHECK_REBUILD` / `CHECK_FAST` /
`CHECK_PRUNE` runs and 10 of 10 ASan + UBSan runs are clean, fuzz 40 of 40 valid (or only failures that `1400807` has as well); (c) time at most x0.97
on the 10 instances, no instance slower than x1.01. Then five submissions.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `3eb3d7a` (code), `267e3e2` (local run in `results/log.csv`, sum of the five local scores 4.8168, all feasible).
- **Identity:** steps 1–4 against `1400807`: 121 of 121 instances byte-identical; steps 1–5 against `1400807` with only the new price formula: 121 of 121
  (seed 5), the final source 121 of 121 (seed 6). 121 instances = gen2, gen8–gen13 and the official samples, `FIXED_ITERS` 8000.
- **Checks:** `CHECK_REBUILD` / `CHECK_FAST` / `CHECK_PRUNE` 20 of 20 clean, ASan + UBSan 10 of 10 clean, fuzz (seeds 22200–22239) 39 of 40 valid, longest 9.98 s.
  The invalid one (f22232: N 418, K 10, afternoon windows, tight K as in 157 / 180) is also invalid with `1400807`, in 3 of 3 runs each. 96,361 bytes.
- **Time:** x0.937 of `1400807` (10 instances, 0.928–0.948). The rule is met.
- **Judge** (five submissions, 2026-11-25 23:46 – 2026-11-26 00:03, `results/judge/3eb3d7a.txt`): 91.15, 90.76, 91.44, 91.55, 91.71: mean 91.322, sd 0.375,
  se 0.168 (`1400807`: 91.266, se 0.113). Difference +0.06, not distinguishable from 0; 91.71 is the best draw so far.
- **Verdict:** worked (exact, −6% time).
- **Lessons:** what is stored decides the speed: one value per slot instead of three, and a closed form instead of a new simulation of the day. Values that
  are only looked up again later (slot bounds of `callExcluded`) cost more than they save.
