# 143 – Threshold scaled by the ruin size

- **Parent:** 139 (threshold accepting)
- **Date:** 2026-11-22

## Idea

Scale the threshold-accepting threshold by `(k / k̄)^KEXP`, where k is the number of removed customers and
k̄ = (1 + min(N, `RUIN_MAX`)) / 2 its mean.

## Why

A large ruin perturbs more and its recreate result is noisier; a constant threshold may bias the walk toward
small moves (KEXP > 0), or let large ruins wander too far (KEXP < 0).

Pre-check (debug trace, one run each on the suite): the acceptance rate falls from 0.96–1.00 to 0.37–0.56 on
every type, so an acceptance-rate-controlled temperature (considered first) would only cool the early phase of
the grouped type (0.99 until frac 0.3), which 120 already found neutral. That variant was dropped untested.

## Expected effect

−0.05 to −0.15%.

## Implementation notes

`KEXP` (0 = off) in the threshold expression; the threshold is still known before the recreate (130).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the code commit of idea 143 (evaluated, reverted next).
- **Stage 1** (seeds 60–67):

  | `KEXP` | Suite | gen7 |
  |---:|---:|---:|
  | 0.5 | −0.03% | −0.08% |
  | 1 | −0.00% | −0.16% |
  | −0.5 | −0.12% | −0.23% |

- **Stage 2** (seeds 70–81):

  | `KEXP` | Suite | gen7 |
  |---:|---:|---:|
  | −0.5 | +0.08% | +0.07% |
  | −1 | +0.17% | +0.01% |

- **Verdict:** failed (noise).
- **Lessons:** the acceptance side is saturated after 139, like the ruin side.
