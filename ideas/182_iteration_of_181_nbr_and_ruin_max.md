# 182 – Neighbour count and ruin size after 179, more seeds

- **Parent:** 181 (parameter re-check, low power), 133 (ruin size)
- **Date:** 2026-11-24

## Idea

181 found that `CAND_ROUTES` never binds: the number of candidate routes is set by `NBR`, which 181 did not measure. `RUIN_MAX` 85 was the
best of the 7 variants of 181 (−0.107%, t −0.93) and unconfirmed.

| Variant | Change (current) |
|---|---|
| `nb30`, `nb50`, `nb60` | `NBR` 30 / 50 / 60 (40) |
| `rm85` | `RUIN_MAX` 85 (55) |

## Why

After 179 an excluded call is cheaper, so more candidate routes may pay. Larger ruins may pay with more iterations.

## Expected effect

About 20% chance of a gain of at least 0.1%.

## Implementation notes

`NBR` becomes a `#define` in build copies only (no code change). Fixed work, rates of `tools/fw_calib_179.txt`, gen2 + gen7 (14 instances), fresh
seeds 301–310, paired. A variant is a candidate if pooled t ≤ −2 and no instance is worse with t ≥ 2; a candidate needs a confirmation on
fresh seeds with the guards t18 and t24 before it is adopted. The seeds of 181 are not pooled in (there `rm85` was picked as the best of 7).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
