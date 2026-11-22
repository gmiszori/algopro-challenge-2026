# 141 – Threshold distribution

- **Parent:** 139 (threshold accepting)
- **Date:** 2026-11-22

## Idea

Between SA (exponential threshold) and threshold accepting (constant threshold): draw the threshold uniformly,
either wide (`2·c·T·u`, `ACC` 3) or narrow (`c·T·(0.5 + u)`, `ACC` 4).

## Why

139 showed the threshold distribution matters; the constant may not be the optimum.

## Expected effect

−0.05 to −0.15%.

## Implementation notes

`ACC` 3 and 4 in the threshold expression of the main loop.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the code commit of idea 141 (evaluated, reverted next).
- **Stage 1** (seeds 60–67, against `4447ab2`):

  | Variant | Suite | gen7 |
  |---|---:|---:|
  | Uniform wide, c = 2 | +0.04% | −0.03% |
  | Uniform wide, c = 3 | +0.07% | −0.03% |
  | Narrow, c = 2 | +0.01% | +0.07% |
  | Narrow, c = 1.5 | −0.10% | −0.15% |

  All within se 0.10–0.16%.
- **Verdict:** failed (no signal).
- **Lessons:** the constant threshold c = 2 is a flat optimum; the shape near it does not matter.
