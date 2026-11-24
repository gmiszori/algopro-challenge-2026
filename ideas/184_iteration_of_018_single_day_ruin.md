# 184 – Single-day ruin of one-day customers (pre-test)

- **Parent:** 018 (day-aware relatedness), 137 (gated day-aware ruin), 136 (sparse car-day ruin)
- **Date:** 2026-11-24

## Idea

On t12 / t18 67–77% of the customers are active on one day only. With the other customers fixed, the days are independent: a ruin that removes only
one-day customers of the same day, close to each other, changes one day of the routes, so an iteration should be cheaper. 018 and 137 used days as a relatedness
among all customers; here the ruin is restricted to the one-day customers of a single day, which none of them did.

## Why

The frequent customers pin the car count (039, 041); the one-day customers are the free part of the assignment.

## Expected effect

About 15% chance of a pooled gain of at least 0.3%.

## Implementation notes

Build copy only (`DAY_P` = probability of the new ruin; seed by `seedCustomer` until a one-day customer is found, then the nearest one-day
customers of its day, each with `REL_P`, up to the usual k). Judge-level fixed work (rates of `tools/fw_calib_179.txt`), gen2 + gen7.

Pre-test, rules fixed in advance:
- (a) Continuation from a finished solution (seeds 501–502, 3× work, `TEMP_FACTOR` 0.5, fleet minimisation off): `DAY_P` 1 against the same
  continuation with the normal ruins.
- (b) In the main search: `DAY_P` 0.1 and 0.3 against base, seeds 501–504.
- Continue to a fresh-seed stage only if (a) is better by at least 0.3% pooled, or a variant of (b) has pooled t ≤ −1.5. Otherwise dead.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none. Not run: the smoke test showed that r14 has no one-day customer, and a count gave 0 one-day customers on every gen2 and gen7 instance
  (and on the y / z / w sets); t12 361 of 467, t18 610 of 911, t04 22 of 25, t06 and t24 0. With such instances the new ruin never fires.
- **Verdict:** not testable on these instances (design error); continued as 185 on rare-visit instances.
- **Lessons:** gen2/, gen7/ and the y / z / w sets contain no rare-visit instance (the older gen/ set has g23 and the screens had t18). Check that the operator can fire on the test
  set before running it.
