# 151 – Ruin and temperature knobs re-checked under threshold accepting

- **Parent:** 142 (knob re-check under 139), 072 (ruin mix), 058 (cost-weighted seeds)
- **Date:** 2026-11-22

## Idea

142 re-tuned only `RUIN_MAX`, `STALL_F` and `FM_AT` after the switch to threshold accepting (139). The ruin
operator mix (072), the cost-weighted seeds (058), the whole-route ruin size (007), the string routes, the
neighbour probability of the related ruin, the temperature and the fleet trial length were all tuned under SA.
Screen one step in each direction:

| Variant | Change |
|---|---|
| `rcw6` / `rcw95` | `RUIN_CW` 0.6 / 0.95 (0.8) |
| `rrm25` / `rrm60` | `ROUTE_REMOVE_MAX` 25 / 60 (40) |
| `str2` / `str4` | `STR_ROUTES` 2 / 4 (3) |
| `relp5` / `relp9` | `REL_P` 0.5 / 0.9 (0.7) |
| `mixA` | related 0.10, strings 0.55, route 0.35 |
| `mixB` | related 0.20, strings 0.65, route 0.15 |
| `mixC` | related 0.20, strings 0.45, route 0.35 |
| `tf12` / `tf27` | `TEMP_FACTOR` 12 / 27 (18) |
| `te3` | `TEMP_END` 3e-3 (1e-3) |
| `fmt3` | `FM_TRIAL` 3.0 s (1.5) |

## Why

Threshold accepting accepts a different set of moves than SA (no rare large uphill steps), so the best mix of
disruptive and local ruins, and the temperature level, may have moved.

## Expected effect

−0.1 to −0.3% where a knob has moved.

## Implementation notes

Compile flags only. Stage 1: suite and gen7 at seeds 60–67, grouped set at seeds 60–63; stage 2 on fresh
seeds for anything at t ≤ −1.5 without harm elsewhere.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (flags on `5a70826`).
- **Stage 1** (suite and gen7 seeds 60–67, grouped set seeds 60–63; change against base, t in brackets):

  | Variant | Suite | gen7 | Grouped |
  |---|---:|---:|---:|
  | `RUIN_CW` 0.6 | +0.11% | −0.29% (−2.2) | −0.03% |
  | `RUIN_CW` 0.95 | +0.03% | −0.07% | +0.16% |
  | `ROUTE_REMOVE_MAX` 25 | +0.03% | +0.04% | +0.19% |
  | `ROUTE_REMOVE_MAX` 60 | +0.08% | −0.25% (−1.6) | −0.21% (−1.2) |
  | `STR_ROUTES` 2 | +0.04% | −0.17% | +0.03% |
  | `STR_ROUTES` 4 | +0.11% | −0.10% | +0.21% |
  | `REL_P` 0.5 | −0.02% | −0.19% (−1.5) | +0.09% |
  | `REL_P` 0.9 | +0.06% | −0.15% | +0.14% |
  | `mixA` | +0.04% | +0.07% | −0.00% |
  | `mixB` | −0.07% | −0.18% | +0.16% |
  | `mixC` | +0.02% | −0.04% | −0.14% |
  | `TEMP_FACTOR` 12 | +0.06% | −0.24% (−1.7) | −0.17% |
  | `TEMP_FACTOR` 27 | +0.09% | −0.15% | +0.05% |
  | `TEMP_END` 3e-3 | +0.14% | −0.09% | +0.29% (+1.8) |
  | `FM_TRIAL` 3.0 | −0.00% | −0.12% (−1.8) | +0.09% |

- **Verdict:** failed. No variant improves all three sets; the gen7 leanings come with suite harm.
- **Lessons:** the knobs tuned under SA are still at their optimum under threshold accepting; the switch did not
  move them. `ROUTE_REMOVE_MAX` 60 is the only weak two-set signal (gen7 and grouped) and is carried into the
  combined confirmation of 152 / 153 instead of a stage 2 of its own.
