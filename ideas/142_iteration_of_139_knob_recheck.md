# 142 – Knob re-check under threshold accepting

- **Parent:** 139 (threshold accepting)
- **Date:** 2026-11-22

## Idea

Re-tune the knobs most coupled to the acceptance rule under 139: `RUIN_MAX` (45 / 70), `STALL_F` (0 = off),
`FM_AT` (0.3 / 0.5).

## Why

A new acceptance rule can shift the optimum of the ruin size and of the stall reset.

## Expected effect

−0.05 to −0.1%.

## Implementation notes

Compile-time flags only, no code change.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (flags on `4447ab2`).
- **Stage 1** (seeds 60–67):

  | Variant | Suite | gen7 |
  |---|---:|---:|
  | `RUIN_MAX` 45 | +0.13% | +0.09% |
  | `RUIN_MAX` 70 | −0.07% | −0.14% |
  | `STALL_F` 0 | +0.00% | +0.00% |
  | `FM_AT` 0.3 | −0.12% | −0.08% |
  | `FM_AT` 0.5 | −0.05% | −0.10% |

  `STALL_F` 0 gives identical results: the stall reset never fires under threshold accepting.
- **Stage 2** (seeds 70–81):

  | Variant | Suite | gen7 |
  |---|---:|---:|
  | `FM_AT` 0.3 | +0.07% | −0.04% |
  | `RUIN_MAX` 70 | +0.09% | +0.04% |
  | Both | +0.17% | +0.08% |

- **Verdict:** failed. The knobs stay where they are.
- **Lessons:** the stall reset (132) is now dead code under 139 (it never triggers); keep it, it is harmless.
