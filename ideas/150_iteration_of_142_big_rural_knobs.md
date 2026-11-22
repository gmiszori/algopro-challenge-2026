# 150 – Knobs for big rural instances

- **Parent:** 142 (knob re-check under 139)
- **Date:** 2026-11-22

## Idea

The knobs were tuned on the mixed suite. On the judge, test 24 (t24) is the biggest per-test gap (≈ 0.15
points below the best team's recent mean) and is strongly compute-bound (144). Screen `RUIN_MAX` 40 / 70,
`ACC_C` 1.5 / 3 and `FM_AT` 0.3 / 0.5 on the big rural instances (t24, g23, r25), for a feature rule (big
and rural).

## Why

A big rural instance has long routes and few iterations per customer; its optimum may differ.

## Expected effect

−0.3 to −1% on tests 23–25.

## Implementation notes

Compile flags only.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Stage 1** (seeds 60–67):

  | Variant | t24 | g23 | r25 |
  |---|---:|---:|---:|
  | `ACC_C` 1.5 | −1.13% (t −3.9) | −0.68% | +0.11% |
  | `FM_AT` 0.3 | −0.98% (t −4.0) | −0.52% | +0.16% |
  | `RUIN_MAX` 70 | −0.43% | −1.65% | +0.40% |
  | `RUIN_MAX` 40 | −0.69% | −0.46% | +0.46% |
  | `ACC_C` 3 | +0.38% | −0.32% | −0.08% |
  | `FM_AT` 0.5 | +0.09% | −0.18% | +0.35% |

- **Stage 2** (seeds 70–81; village set seeds 70–75):

  | Variant | t24 | g23 | r25 | Village |
  |---|---:|---:|---:|---:|
  | `ACC_C` 1.5 | +0.18% | +0.49% | −0.03% | +0.42% |
  | `FM_AT` 0.3 | +0.49% | +0.53% | −0.22% | +0.18% |
  | `RUIN_MAX` 70 | +1.07% | −0.37% | +0.03% | +0.06% |
  | `ACC_C` 1.5 + `FM_AT` 0.3 | −0.34% | +0.22% | −0.20% | +0.11% |
  | `ACC_C` 1.5 + `RUIN_MAX` 70 | +0.04% | −0.63% | +0.07% | −0.03% |

- **Verdict:** failed. The stage-1 t24 signals (t −4) reversed.
- **Lessons:** t24 has a per-seed sd of about 1.3%; 8 seeds can give |t| ≈ 4 by chance. Judge t24 values
  (0.97 vs 0.99) are mostly this noise.
