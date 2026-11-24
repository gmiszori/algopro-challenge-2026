# 197 – Different settings in the three runs (N ≤ 700)

- **Parent:** 193 (three runs), 194 (the same knobs for all runs)
- **Date:** 2026-11-24

## Idea

The three runs of 193 differ only by the random stream. Give them different settings: run 1 as now (temperature factor 18, ruin size 55), runs 2 and 3 with another start temperature and / or ruin size.

## Why

Only the best of the three counts, so variance between the runs is worth something; a setting that is worse on average can be better on some instances. 194 changed a knob for all three runs at once (nothing confirmed).
After the target change no test type is at the cap, so gains on every type count.

## Expected effect

−0.1% on N ≤ 700, nothing on larger N.

## Implementation notes

Variants (run 1 / 2 / 3): m1 temperature 18 / 12 / 26; m2 ruin 55 / 40 / 75; m3 both, crossed (18, 55) / (12, 75) / (26, 40); m4 temperature 18 / 12 / 12. Development set: the 33 instances of 195, seeds 2301–2306 (198 pairs per
variant), fixed work, against 193. Rule, fixed before the run: the best variant goes on if mean ≤ −0.08% and t ≤ −2; confirmation on gen11 (16 instances), seeds 2401–2420: t ≤ −2 and no type (11–15) worse with t ≥ 2. Then ASan, fuzz and code size.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x189/mx.cpp`, `-DMX=1…4`; `MX` 0 gives the cost and iteration count of 193 on the smoke run; plan `33c8ab7`).
- **Development set** (33 instances, seeds 2301–2306, 198 pairs, against 193): m4 +0.026% (se 0.043, t +0.6), m3 +0.046% (t +1.2), m2 +0.055% (t +1.3), m1 +0.069% (t +1.5). No type gains significantly except z13 m3 −0.23 (t −2.1), not used.
- **Verdict:** failed, no confirmation run.
- **Lessons:** the three runs are already diverse; other settings per run cost a little, as 194 found for all runs at once.
