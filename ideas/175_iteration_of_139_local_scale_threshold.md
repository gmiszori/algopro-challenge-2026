# 175 – Local-scale threshold

- **Parent:** 139 (threshold accepting), 058 (cost-weighted ruin seeds)
- **Date:** 2026-11-23

## Idea

The threshold of a move is scaled by the local cost level of the ruined part: `thr = cur + ACC_C · temp · w / E[w]` with
w = (cost of the ruined customers' routes per customer)^α, or w = (saving of the removal per removed customer)^α. E[w] is a
running mean, so the average threshold is unchanged.

A second, independent variant: the share of cost-weighted ruin seeds `RUIN_CW` changes linearly during the search.

## Why

One temperature (18 · cost / N) serves the whole instance. On mixed instances a rural customer costs several times an
urban one, so moves in the rural part have larger deltas and freeze earlier in the cooling than the urban part. The worst tests
(12, 20, 22) are mixed. Size-scaled thresholds (143), per-type factors (084) and component-wise acceptance (166) were
tried; a threshold by local cost scale was not. `RUIN_CW` was only swept as a constant (058, 151).

## Expected effect

−0.1 to −0.4% on mixed types, neutral on pure rural ones.

## Implementation notes

Patched copy build/x175/lt.cpp: `LT_MODE` 1 = route cost per customer, 2 = removal saving per customer; `LT_A` = α;
`CW0`, `CW1` = `RUIN_CW` at the start and the end. Base: `99fe782`. Screens at judge-level fixed work. Rule fixed before
the first run: stage 1 (5 seeds) only selects; a variant is adopted only if fresh seeds give a pooled t ≤ −2.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none, nothing was adopted. Base `b0` of the copy: same cost as `99fe782` (t24, seed 3).
- **Stage 1** (13 instances × seeds 101–105, judge-level fixed work, pooled, positive = worse):

| Variant | Change | se | t |
|---|---:|---:|---:|
| route cost per customer, α 0.5 | +0.151% | 0.111 | +1.4 |
| route cost per customer, α 1 | +0.165% | 0.145 | +1.1 |
| removal saving, α 0.5 | +0.008% | 0.139 | +0.1 |
| removal saving, α 1 | +0.193% | 0.131 | +1.5 |
| `RUIN_CW` 0.95 → 0.6 | +0.258% | 0.134 | +1.9 |
| `RUIN_CW` 0.6 → 0.95 | +0.354% | 0.121 | +2.9 |

  All variants share one reference run per instance and seed, so part of the positive shift may be common to all.
- **Also measured:** profile of `99fe782` after 167/174 (macOS `sample`, 4 s, self time): `bestInsertImpl` (with `fastSlot`
  inlined) about 64% on t24 and 72% on u22a, `simulateDay` + `simulateDayPart` about 20% and 15%, the rest spread out. No new
  SIMD scan was written: by 145 the expensive work sits at the competitive positions.
- **Verdict:** failed (stage 1, no stage 2 needed).
- **Lessons:** freezing the two tariff parts together does not help; the threshold is on a plateau in this direction too.
