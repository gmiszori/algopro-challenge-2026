# 193 – Three short runs for N ≤ 700

- **Parent:** 192 (restarts by type)
- **Date:** 2026-11-24

## Idea

If N ≤ `RESTART_N` 700, the search time is split into `RESTARTS` 3 equal independent annealings from the same start, the best result is written; otherwise nothing changes. The fleet minimisation budgets
(`FM_BUDGET`, `FM_TRIAL`) are scaled by 1 / R.

## Why

Step 1 of 192 (seeds 1201+, 23 instances): expected best of 3 against one full run: types 12 −0.50% (dominated by one instance, −1.3%), 11 −0.30%, 13 −0.24%, 15 −0.05%, r14 +0.04%, 18 −0.09%, 23 −0.13%,
24 (N 1250) +0.30%. The small N types gain, the big ones do not. N separates them without looking at anything else. Correction of 192: 037 did test t12 and t18, with no visible effect (t12 +0.03 / −0.06%).

## Expected effect

About −0.1 to −0.2% on the tests 11–15, none on the others: +0.05–0.1 points.

## Implementation notes

Few lines in `solve()`; fewer than 400 bytes. R and N limit are fixed now. Confirmation on **new instances** (`gen10/`, `tools/gen_suite10.sh`: 4 of each type 11, 12, 13, 14, 15 with new generator seeds, and 10 small ones of types 1–10)
and new run seeds 1701–1716, implementation against base, fixed work at judge level.
Rule, fixed before the run: adopt if the pooled pair difference on the 20 mid-size instances has t ≤ −2, no type (11–15) is worse with t ≥ 2, and the mean on the 10 small ones is ≤ +0.05%.
The instance-level t (20 instance means) is reported too. Then fuzz, local 10 s run, code size, submission.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
