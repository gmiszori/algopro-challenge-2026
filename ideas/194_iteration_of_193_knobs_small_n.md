# 194 – The knobs of the small-N runs after 193

- **Parent:** 193 (three runs for N ≤ 700)
- **Date:** 2026-11-24

## Idea

With a third of the time per run, the optimum of the number of runs, the temperature, the ruin size and the fleet trial may differ for N ≤ 700.

## Why

Until 193 the knobs were measured with one long run; 133 and 182 show a plateau only there.

## Expected effect

Unknown; −0.05 to −0.2% on the tests with N ≤ 700.

## Implementation notes

On top of 193, knobs applied globally in the builds but measured only on N ≤ 700 instances: RESTARTS 2 / 4 / 5 / 6, TEMP_FACTOR 12 / 26, RUIN_MAX 40 / 75, FM_AT 0.3 / 0.5.
Development set: q12a–c, s11a–c, s13a–c, s15a–c, r14 (13 instances), seeds 1801–1810 (130 pairs each). Rule, fixed before the run: at most 2 variants with mean ≤ −0.10% and t ≤ −2 go on; confirmation on new instances (generator
seeds different from gen8–gen10, 16 of types 11–15) and new run seeds with t ≤ −2 and no type worse with t ≥ 2. A type-dependent knob would be applied only for N ≤ 700.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (variants by `-D` macros on `0e990ee`; plan `95eb9b9`, suite gen11 `e1cc576`).
- **Stage 1** (13 instances, seeds 1801–1810, 130 pairs each): TEMP_FACTOR 12 −0.155 (t −2.28), RESTARTS 5 −0.121 (t −1.8), RUIN_MAX 75 −0.121 (t −1.6), RESTARTS 4 −0.103 (t −1.5), RESTARTS 6 −0.059, FM_AT 0.3 −0.053, FM_AT 0.5 −0.028,
  RESTARTS 2 +0.009, TEMP_FACTOR 26 +0.101, RUIN_MAX 40 +0.182 (t +2.1). Only TEMP_FACTOR 12 met the rule.
- **Confirmation** (gen11, 16 new instances, seeds 1901–1920, 320 pairs): TEMP_FACTOR 12 **+0.037%** (se 0.053, t +0.70); no type with |t| above 0.9.
- **Verdict:** failed. RESTARTS 3 to 5 is a plateau; the knobs of 193 stay.
- **Lessons:** the best of 10 variants was the winner's curse once more (−0.155 → +0.037).
