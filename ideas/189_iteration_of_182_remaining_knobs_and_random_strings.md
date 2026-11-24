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

- **Commit:** none (variants by `-D` macros on `4a079ad`; the plan is `9574876`). 15 variants in stage 1, 1 in stage 2, all runs feasible.
- **Stage 1** (92 runs each, pooled % against the base, se about 0.09): `STR_ROUTES` 2 −0.146 (t −1.55), `R_STR` 0.85 −0.104 (t −1.0), `ROUTE_REMOVE_MAX` 55 −0.082 (t −0.9), `STR_SKIP` 0.3 −0.042,
  `STR_RND` 4 −0.030, `FM_AT` 0.25 −0.012, `FM_AT` 0.5 −0.009, `R_REL` 0.30 −0.005, `REL_P` 0.5 +0.004, `REL_P` 0.85 +0.008, `STR_ROUTES` 4 +0.010, `R_REL` 0.10 +0.035, `R_STR` 0.65 +0.053, `RUIN_CW` 0.6 +0.055,
  `RUIN_CW` 0.9 +0.124 (t +1.4). Only `STR_ROUTES` 2 met the rule.
- **Stage 2** (seeds 631–640, 230 runs): `STR_ROUTES` 2 −0.068% (se 0.057, t −1.19); gen2 −0.117 (t −1.1), gen7 +0.014, gen8 −0.080 (t −0.9). Below the bar.
- **Verdict:** failed. The knobs are a plateau, the randomised strings do nothing. The sign of `STR_ROUTES` 2 held, the test was weak for an effect of 0.07%: one larger replication is planned as 190.
- **Lessons:** half of the best stage-1 value was the winner's curse again (−0.146 → −0.068).
