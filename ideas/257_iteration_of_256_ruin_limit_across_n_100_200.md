# 257 – Ruin limit across the N 100–200 group (iteration of 256)

- **Parent:** 256
- **Date:** 2026-11-28

## Idea

256 (ruin limit `clamp(lround(0.36 N), 40, 85)` for 100 ≤ N < 236) was measured at N 110–138 only. The hidden set has a whole
group of 20 points at N 100–200 (CONCEPT 2), so check it over that range: a new suite gen14 with the five types of tests 6–10
(as y06–y10) at N 150, 165, 180, 195 (20 instances), the range 256 has not seen (limits 54–70). Two questions: does 256 harm
there, and would a flat limit of 40 (variant B, `-DRUIN_MAX=40`, the stage-1 setting of 256) do better.

## Why

256 is adopted and is the last submission; its rule interpolates between the measured N 110 and the old setting at N 236 by
assumption only. A fifth of the hidden score sits in this group.

## Expected effect

256 neutral to −0.2% against the release on gen14; B unclear. Rule, fixed in advance:

- **Stage 1:** fixed work at judge level (calibration `CAL=y06` for the K = N types, `CAL=y07` for the K-limited type), seeds
  8301–8304, the release `6619564`, 256 `19058fe` and B on the 20 gen14 instances (80 pairs per comparison).
  - **Harm:** if 256 − release pools to ≥ +0.05% with t ≥ 1.5, 256 is narrowed to N < 150 (limit 85 from N 150) and that
    narrowed rule is checked on fresh seeds 8311–8314 before it is submitted.
  - **B:** if B − 256 pools to ≤ −0.10% with t ≤ −2.0 and no type worse than +0.2%, B (flat 40 for 100 ≤ N < 236) goes to a
    stage 2 on fresh seeds 8311–8318 on gen14 plus the 23 instances of 256; adopted if B − 256 there is ≤ −0.05% with t ≤ −2.0.
  - Otherwise 256 stays as it is.
- **Judge:** only for a change of the code: head to head with the last submission, at least 20 + 20 alternating (totals only).

## Implementation notes

`tools/gen_suite14.sh` (new): the y06–y10 generator settings (gen_suite10.sh) with new seeds and N 150 / 165 / 180 / 195.
Builds: `build/x256/rel` (release), `build/x256/code` (256), `build/x256/rm40` (B).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (no code change; suite `tools/gen_suite14.sh`).
- **Results:** stage 1, fixed work at judge level, seeds 8301–8304, 20 gen14 instances (N 150–195), 80 pairs each, no invalid output:
  - 256 − release **−0.009%** (se 0.046, t −0.20); types v06 +0.19 (v06c +0.77), v07 −0.18 (K-limited), v08 −0.12, v09 −0.00,
    v10 +0.06. Most K = N instances are converged (|Δ| < 0.03% in 13 of 16).
  - B (flat 40) − 256 **−0.002%** (se 0.054, t −0.04); v06 −0.25, v09 +0.11, v10 +0.16.
- **Verdict:** no harm (the harm rule needs ≥ +0.05% with t ≥ 1.5), B not better: 256 stays as it is.
- **Lessons:** at N 150–200 the ruin limit hardly matters for K = N (converged); the K-limited type gains as at N 110.
