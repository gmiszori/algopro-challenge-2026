# 246 – Large-sample parameter screen on the real t24

- **Parent:** 181 / 182 / 189–191 (parameter plateaus), 242
- **Date:** 2026-11-28

## Idea

Screen nine one-parameter variants on the real `task/t24_kecskemet.in` with 64 seeds each (fixed work at judge level, seeds
6001–6064): `RUIN_MAX` 40 / 60 / 120 (85), `TEMP_FACTOR` 12 / 27 (18), `CAND_ROUTES` 14 / 30 (20), `FM_AT` 0.3 / 0.5 (0.4).

## Why

On t24 one run varies by about 1% (242), so the 2–8 seeds per instance of the earlier screens cannot see a 0.3% effect there (se
0.35% at 16 seeds, 242 and 245 found ±0.4% swings of the same build). t24 is the real test 24 and the closest stand-in for its hidden
counterpart; the rivals' recent means there are 0.6–1.0% below ours.

## Expected effect

Most variants within ±0.2%. Rule, fixed in advance: the best variant goes on if its mean is ≤ −0.25% with t ≤ −2.5 (a margin for
choosing the best of nine). Stage 2: 64 fresh seeds (6101–6164) on t24 plus the type-24 analogs k24a / k24b and the other big K = N
analogs (k21–k25 a/b, 4 fresh seeds each): adopt if t24 is ≤ −0.2% with t ≤ −2.0 and the analogs pooled are not worse than +0.1%.
Then the judge head to head (20 + 20, totals only, release last unless the new mean is at least the release's).

## Implementation notes

`-D` builds of the release (`build/x240/p24_*`), no code change.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`-D` builds `build/x240/p24_*`).
- **Results:** fixed work at judge level, no invalid output. Stage 1, t24 seeds 6001–6064 (64 pairs each): **`RUIN_MAX` 40 −0.701%
  (se 0.149, t −4.71)**, 60 −0.332% (t −2.12), 120 +0.065%; `TEMP_FACTOR` 12 −0.320% (t −2.21), 27 −0.216%; `FM_AT` 0.5 −0.164%, 0.3
  −0.099%; `CAND_ROUTES` 14 +0.022%, 30 ±0 (decision-identical: the cap does not bind). Stage 2, `RUIN_MAX` 40, fresh seeds: t24
  6101–6164 **−0.419% (se 0.154, t −2.73)**; k21–k25 a/b seeds 6101–6104 (40 pairs) **+0.104%** (se 0.236): k23a +1.48, k22a +0.64,
  k24b +0.43, k25b −1.25, k25a −0.58%, the rest within ±0.15%.
- **Verdict:** failed (near miss): t24 passes (−0.42%, t −2.73), the analogs' +0.104% misses the rule's +0.1% by 0.004 (se 0.24).
- **Lessons:** on the real t24 smaller ruins are clearly better (monotone: 40 < 60 < 85 < 120), robust over 128 seeds; the earlier
  screens could not see it on t24 with their few seeds per instance. The guard of 40 pairs cannot resolve ±0.1%: 247 repeats the test
  for N > 1000 only, with a larger guard.
