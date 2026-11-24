# 191 – The knobs on the types our suites lack (13, 15, 24, 11)

- **Parent:** 189 (the remaining knobs after 179), 089 / 185 (suites)
- **Date:** 2026-11-24

## Idea

The organisers lower G on some tests from 2026-11-24 22:00 (probably where the field was at the cap; in our last draw 13, 14, 15, 17, 24). Three of these types (13: rural normal, 15 and 24: rural with
frequent visits) are missing from gen2 / gen7 / gen8; 24 was only represented by the official t24, which is not used for tuning. New suite gen9/ (3 instances each of 13, 15, 24 and 11, same
generator as gen2, `tools/gen_suite9.sh`); the search knobs are measured on it.

## Why

The types at the cap were never worth anything in points before; the knobs may be off there without us seeing it.

## Expected effect

About 0 (plateau on every other type), perhaps −0.1% on one type.

## Implementation notes

Fixed work at judge level; gen9 rates taken from similar instances (g11 for 13 and 11, r14 for 15, t24 for 24), not calibrated per instance. Nothing is fitted to the official tests.
Stage 1: seeds 901–906 (72 runs per variant): TEMP_FACTOR 12 / 26, RUIN_MAX 40 / 80, ROUTE_REMOVE_MAX 60, EXTRA_R 2, SLACK_F 0.5 / 1.5, RUIN_CW 0.6, R_STR 0.85, FM_AT 0.25.
Rule, fixed before the run: at most the 2 best variants with mean ≤ −0.10% and t ≤ −1.5 go to stage 2 (gen9 seeds 911–930, 240 pairs). Adopted if there t ≤ −2 and on gen2 + gen7 + gen8
(seeds 691–700, 230 pairs) the mean is ≤ +0.05%. No per-type switch in the code.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (variants by `-D` macros on `4a079ad`; plan and suite `0ab3132`). 12 builds, 864 runs, all feasible.
- **Stage 1** (gen9, seeds 901–906, 72 runs each, se about 0.14%): RUIN_CW 0.6 −0.019, TEMP_FACTOR 12 +0.010, FM_AT 0.25 +0.024, R_STR 0.85 +0.040, SLACK_F 0.5 +0.041, SLACK_F 1.5 +0.069, ROUTE_REMOVE_MAX 60
  +0.085, RUIN_MAX 80 +0.117, EXTRA_R 2 +0.122, RUIN_MAX 40 +0.222 (t 1.4), TEMP_FACTOR 26 +0.230 (t 1.8). Nothing met the rule, no stage 2.
- **Observation:** some of these types spread far more over the seeds than the others (base sd over 6 seeds: s13b 2.2%, s15a 1.4%, s13a 0.9%, the others 0.2–0.9%).
- **Verdict:** failed: the knobs are at the plateau on the uncovered types too.
- **Lessons:** the suites must contain every type of the judge's table; a type at the cap is invisible in points but not in the hidden test set.
