# 212 – Profile-guided code layout (potential)

- **Parent:** 082 (compiler pragmas)
- **Date:** 2026-11-25

## Idea

Measure what `-fprofile-use` gives locally; if it is worth 3% or more, imitate it in the source with branch hints and hot / cold attributes.

## Why

Never measured before; an exact speed-up is decided in minutes (2× compute ≈ −0.45% cost).

## Expected effect

Probability about 10% of a speed-up above 3%.

## Implementation notes

Fixed-work runs, profile from gen2/r16 and r22, timing on r17, r21, s24b (user time, two repeats, outputs compared). Rule: stop if the gain is below 3%.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`build/x189/pgo.sh`).
- **Result:** outputs identical; profile-guided build slower on all three: 3.86 → 4.00, 4.74 → 4.89, 4.49 → 4.55 s (repeat: 3.88 → 4.01, 4.78 → 4.91, 4.51 → 4.56).
- **Verdict:** failed. ARM only (the judge is x86), but there is no reason to expect the opposite there.
- **Lessons:** 75 s of CPU, decided at once. The plan of this file was written together with the result.
