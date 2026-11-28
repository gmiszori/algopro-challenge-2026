# 249 – `TEMP_FACTOR` 12: a second unselected t24 sample

- **Parent:** 248
- **Date:** 2026-11-28

## Idea

The same change as 248 (`TEMP_FACTOR` 12 instead of 18, everywhere), measured once more.

## Why

On t24, 246's screen (best-of-nine selection) gave −0.32% and 248's fresh sample −0.28% (t −1.64); the other instances were neutral
(+0.010%, 136 pairs). Only samples that were not used to select the variant count for the decision: 248's and this one.

## Expected effect

t24 about −0.25%. Rule, fixed in advance: t24 seeds 6701–6764 (64 pairs) plus the K < N real tests t12 and t18 (16 seeds each,
6701–6716) and t06 (8 seeds). Adopt if 248's and this sample of t24 pooled (128 pairs) are ≤ −0.2% with t ≤ −2.0, and t06 / t12 / t18
pooled are ≤ +0.05%. Then the judge head to head (20 + 20 alternating with the release, totals only); the change stays only if its mean
in that series is at least the release's, otherwise the release is resubmitted last.

## Implementation notes

`-D TEMP_FACTOR=12` (`build/x240/p24_tf12`); for the judge, the `#define` in `src/utvonal.cpp`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`build/x240/p24_tf12`).
- **Results:** fixed work at judge level, no invalid output: t24 seeds 6701–6764 **+0.081%** (se 0.169); pooled with 248's sample
  (128 unselected pairs) **−0.099%** (se 0.120, t −0.82); t06 / t12 / t18 −0.03 / −0.05 / 0.00% (40 pairs, −0.022%).
- **Verdict:** failed (pooled t24 −0.10% against ≤ −0.2% with t ≤ −2.0).
- **Lessons:** as `RUIN_MAX` 40 in 247: the screen's −0.32% was mostly selection and noise. On t24, any knob effect below about 0.3%
  needs well over 100 unselected seeds to see, and none of the knobs has one.
