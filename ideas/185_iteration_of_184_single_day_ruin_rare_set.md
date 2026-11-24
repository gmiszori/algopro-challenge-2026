# 185 – Single-day ruin on rare-visit instances

- **Parent:** 184 (single-day ruin; its instances have no one-day customer)
- **Date:** 2026-11-24

## Idea

Same ruin as 184, measured where it can act. gen2/, gen7/ and the y / z / w sets contain no one-day customer; t12 has 361 of 467, t18 610 of 911, t04 22 of 25,
t06 and t24 none. The statement's table calls 4 of the 25 tests "ritkább" (4, 12, 18, 23).

## Why

See 184. The ceiling is small: of these tests 4 and 12 are converged and 18 is at or above G, so only a type like 23 has room. A 0.3% cost gain on the rare types is worth at most
about 0.1 points in total.

## Expected effect

About 10% chance of a pooled gain of at least 0.3% on these types.

## Implementation notes

New set gen8/ (`tools/gen_suite8.sh`): 9 rare instances, 3 each of the types 12, 18 and 23 (66–73% one-day customers). Fixed-work rates of t12 / t18 / g23 × 1.29, not
calibrated per instance (only equal work matters). Build copy only.

Rules fixed in advance:
- (a) Continuation from a finished solution (seeds 501–502, 3× work, `TEMP_FACTOR` 0.5, fleet minimisation off): `DAY_P` 1 against normal ruins.
- (b) In the main search: `DAY_P` 0.1 and 0.3 against base, seeds 501–504.
- Continue to fresh seeds only if (a) is better by at least 0.3% pooled, or a variant of (b) has pooled t ≤ −1.5; otherwise dead.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
