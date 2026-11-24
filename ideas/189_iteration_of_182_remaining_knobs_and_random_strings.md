# 189 – The remaining knobs after 179, and randomised string routes

- **Parent:** 182 (parameter re-check after 179), 151 (ruin knobs under threshold accepting), 138 (split string)
- **Date:** 2026-11-24

## Idea

1. Re-measure the parameters of the user's list that 181 / 182 did not cover: `RUIN_CW`, `FM_AT` and the ruin mix (with `REL_P`, `STR_ROUTES`, `ROUTE_REMOVE_MAX`).
2. New: the string ruin always takes the first `STR_ROUTES` distinct routes in the neighbour order of the seed, so while the grouping stands a seed always ruins the same
   routes. Two randomised versions: skip each further route's neighbour with probability 0.3 (`STR_SKIP`), or draw the number of routes uniformly from 1 to 4 (`STR_RND`).

## Why

After 179 an iteration is cheaper, so the optimum may have moved; more diverse route groups in the string ruin may reach regroupings that the fixed groups do not.

## Expected effect

Knobs: about 0 to −0.1% (139, 142, 151 found a plateau). Random strings: unknown, −0.1% at best.

## Implementation notes

Fixed work at judge level (`tools/fw_calib_179.txt`), gen2 + gen7 + gen8 (23 instances), paired by instance and seed.
Stage 1: seeds 621–624 (92 runs per variant), 15 variants: RUIN_CW 0.6 / 0.9; FM_AT 0.25 / 0.5; mix R_REL/R_STR 0.10/0.75, 0.30/0.75, 0.20/0.65, 0.20/0.85; REL_P 0.5 / 0.85; STR_ROUTES 2 / 4;
ROUTE_REMOVE_MAX 55; STR_SKIP 0.3; STR_RND 4.
Rule, fixed before the first run: to stage 2 go at most the 3 best variants with pooled mean ≤ −0.08% and t ≤ −1.5. Stage 2: seeds 631–640 (230 runs); adopted if t ≤ −2 and none of the three sets is worse with t ≥ 2.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
