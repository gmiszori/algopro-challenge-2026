# 201 – All knobs at once: fractional factorial screen, then one joint step

- **Parent:** 189 (remaining knobs), 181 / 182 / 191 (one knob at a time)
- **Date:** 2026-11-25

## Idea

22 numeric knobs are varied at two levels around the present values in a 64-run two-level design (a folded 32 × 32 Hadamard matrix: main effects are free of two-factor interactions). Every run informs every knob. The small main effects are then
added up in one joint step, which is tested once on fresh seeds.

## Why

One-at-a-time screens had se 0.04 to 0.12% per knob, so they found only effects above 0.1 to 0.2%. The earlier results say that no such effect is left, but several effects of 0.02 to 0.05% with the right sign would add up to about 0.2%.

## Expected effect

−0.05 to −0.2% on both sets (probability about 30%).

## Implementation notes

Prototype with knobs from the environment (`build/x189/knob.cpp`, defaults identical to 193). Factors (low / high, centre): RUIN_MAX 48/62 (55), RUIN_CW .7/.9 (.8), R_REL .14/.26 (.20), R_STR .69/.81 (.75), REL_P .6/.8 (.7), STR_ROUTES 2/4 (3),
ROUTE_REMOVE_MAX 30/50 (40), EXTRA_R 0/2 (1), SLACK_F .8/1.2 (1), TEMP_FACTOR 14/23 (18), TEMP_END .7e-3/1.4e-3 (1e-3), ACC_C 1.7/2.35 (2), STALL_F .15/.27 (.2), STALL_GAP .007/.014 (.01), FM_AT .32/.48 (.4), FM_BUDGET .35/.7 (.5),
FM_TRIAL 1.1/2 (1.5), FM_MARGIN .03/.08 (.05), FM_CHOICE 2/4 (3), BOUND_STOP .05/.2 (.1), NBR 34/48 (40), random recreate order probability .35/.65 (.5).
Stage 1: 64 settings × 55 instances, one seed (3001), fixed work. Effects are estimated for the small set (33, N ≤ 700) and the large set (22) separately.
Rule, fixed before the run: per set, variants of the joint step move every knob with |t| ≥ 1.5 (s1), ≥ 2 (s2) or ≥ 1.5 but only half the way to the better level (s3). Stage 2: fresh seeds 3101–3106 on the same instances against 193 (or the single run):
the best variant goes on if mean ≤ −0.08% and t ≤ −2. Confirmation on new instances (gen11 for small, a new set gen12 for large) with seeds 3201+: t ≤ −2 pooled and no type worse with t ≥ 2. Then the exactness, ASan, fuzz and code size checks.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (prototype `build/x189/knob.cpp`, `KNOBS` from the environment; defaults bit-identical to 193 on two smoke runs; plan `8b96018`, gen12 and its rates `5690b98`).
- **Stage 1** (3520 runs, seed 3001, t clustered by instance): small set largest effects EXTRA_R 0 → 2 −0.228% (t −2.9), STALL_F .15 → .27 +0.071% (t +2.4), TEMP_END +0.041% (t +1.8); large set EXTRA_R −0.196% (t −2.3), BOUND_STOP .05 → .2 −0.068% (t −2.1),
  FM_AT +0.063% (t +1.6). All other |t| < 1.7. EXTRA_R 0 is worse than the present 1; the design does not resolve 1 against 2.
- **Stage 2** (seeds 3101–3106, against the defaults): small S1 (six knobs) −0.035% (t −0.8), S2 −0.010%, S3 −0.021%; large L2 (EXTRA_R 2, BOUND_STOP .2) **−0.151%** (se 0.078, t −1.9), L1 −0.130% (t −1.8), L3 (half steps, no EXTRA_R) −0.095% (t −1.6).
- **Verdict:** failed by the rule (t ≤ −2 needed). Nothing adopted.
- **Lessons:** the three large variants gain on the same instances (m16 −0.8, m21 −0.9 to −1.1, r21 −0.4 to −0.8) although they change different knobs: part of it is a common bad draw of the shared baseline. No knob of the 22 has an effect above about 0.1% on either set.
