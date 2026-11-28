# 248 – `TEMP_FACTOR` 12 (cooler start), confirmed on fresh seeds

- **Parent:** 246
- **Date:** 2026-11-28

## Idea

`TEMP_FACTOR` 12 instead of 18 (the start temperature of the threshold accepting, × cost / N), everywhere.

## Why

246's t24 screen: −0.320% (t −2.21, 64 seeds), the second best of nine variants; 065 / 189–191 found the factor on a plateau on the
suites, but with few seeds per instance. The winner's curse of a nine-variant screen was about 0.3% (247), so this is a long shot.

## Expected effect

Probably none. Rule, fixed in advance, fresh seeds: t24 6601–6664, k21–k25 a/b 6601–6604, nestedH_1–4 6601–6604, gen13 p16a–p20d
6601–6602, gen10 z11a–z15d 6601–6602. Adopt if t24 ≤ −0.2% with t ≤ −2.0 and everything else pooled ≤ +0.05% with t ≤ +1.0; then the
judge head to head (20 + 20, totals only, release last unless the new mean is at least the release's).

## Implementation notes

`-D TEMP_FACTOR=12` (`build/x240/p24_tf12`).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`build/x240/p24_tf12`).
- **Results:** fixed work at judge level, fresh seeds, no invalid output: t24 (6601–6664) **−0.280%** (se 0.170, t −1.64); all other
  instances (k21–k25 a/b, nestedH_1–4, gen13, gen10 z11–z15; 136 pairs) **+0.010%** (se 0.073).
- **Verdict:** failed (t24's t −1.64 against ≤ −2.0).
- **Lessons:** close to 246's −0.32% on t24 and neutral elsewhere; 249 pools this sample with one more fresh one (neither was chosen as
  the best of a screen).
