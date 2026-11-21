# 096 – Fee-share gate for the fleet cap

- **Parent:** 093
- **Date:** 2026-11-21

## Idea

093's cap helps where fees dominate the cost and hurts where distance does:

| | fee share | effect of the cap |
|---|---|---|
| helps | g19 85%, g14 87%, r19 75%, r17 63%, g17 58% | — |
| hurts | t24 47% | +0.1 to +0.27% |
| hurts | g22 50% | +0.28% |
| hurts | g11 40% | +0.5% |

The cap is now set only when the fee share of the current solution (Σ S of the run car-days / total) is at least
`FM_CAP_FEE`. The rule is general: it uses an instance quantity, not the test.

## Why

To keep the cap's gains while avoiding its losses.

## Expected effect

About −0.05% on top of 093.

## Implementation notes

`feeShare(cur)` is evaluated right after a successful fleet minimisation. The cap's default is 0, so the gate is
off by default and decision-identical.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Results:** vs `rc093` (cap everywhere), with `rc087` (no cap) for reference.

  | build | realistic, seeds 16–25 | old suite, seeds 24–31 |
  |---|---|---|
  | `FM_CAP_FEE` 0.5 | +0.03% | +0.03% |
  | `FM_CAP_FEE` 0.55 | +0.05% | +0.06% |
  | `FM_CAP_FEE` 0.6 | +0.16% | +0.15% |
  | `rc087` | +0.17% | +0.20% |

  - The gate takes the cap off t24, g22 and g11 as intended.
  - It also takes it off r17 and g17: their fee share at fleet-minimisation time is below 0.55, and they lose
    the 093 gain (+0.2 to +0.8%).
- **Verdict:** failed (cap everywhere stays).
- **Lessons:** the fee share at 40% of the search does not separate the types well enough; the urban types sit
  between the grouped and the rural-frequent ones.
