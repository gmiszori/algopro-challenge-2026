# 242 – Test 24: shallow fleet race, two runs, hot-phase portfolio (diagnostic screens on the real instance)

- **Parent:** 241, 208 / 209 (restarts), 037 / 127 (portfolios)
- **Date:** 2026-11-27

## Idea

Work on the real `task/t24_kecskemet.in` (judge test 24, where the rivals' recent means are 0.6–1.0% cheaper than ours) instead of
analogs. Three cheap variants, each a macro build of the release:

1. the fleet race of 241 without its gate, squeezing by 1 or 2 routes (`build/x240/all_d1`, `all_d2`);
2. two half-length runs (`RESTART_N2` 1300);
3. a portfolio of hot phases: two searches from the start, each run to `frac` 0.4 of the schedule in `PF` of the time, the better
   continues from 0.4 to the end with the temperatures of the release (`PF` 0.2 / 0.15, `build/x240/pf20`, `pf15`).

## Why

On t24 the release's runs fall into two groups (16 seeds: 207.9–211.4M and 213.1–214.1M, sd about 1%), about the rivals' lead; the
best at `frac` 0.4 predicts the final cost (correlation +0.67, 0.3: +0.38, 0.2: −0.30). If the basin shows at 40%, choosing between
two hot phases could pay for their halved compute (2: only the hot phase is halved, unlike a full restart).

## Expected effect

At least −0.4% on t24 over 32 seeds without a loss on the big analogs k21–k25 (4 seeds each); otherwise dropped.

## Implementation notes

Scratch builds only (`build/x240/race3.cpp`, `pf.cpp`); `pf.cpp` adds `fOff`, `fMul`, `fStop` to the schedule and a reference cost
for the start temperature; `PF` 0 is the release (checked).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (scratch builds).
- **Results:** fixed work at judge level, against the release.
  - Race without gate, t24 seeds 5601–5616: by 1 route −0.06% (se 0.17), by 2 −0.03% (se 0.21) (the −0.7% of 4 seeds in 241 was noise).
  - Two half-length runs, t24 16 seeds: −0.01% (se 0.42).
  - Portfolio `PF` 0.2: t24 seeds 5601–5616 −0.53% (se 0.39), seeds 5617–5632 added: **−0.12% over 32**; k21–k25 a/b (seeds
    5501–5504) +0.08 / +0.15 / −0.06 / +0.14 / 0.00 / −0.45 / **+0.67 / +0.65** / +0.26 / +0.09%; pooled +0.03% (se 0.16, n 72).
    `PF` 0.15 on t24 16 seeds −0.33%.
- **Verdict:** failed: nothing reaches −0.4% on t24, the portfolio costs +0.65% on the k24 analogs.
- **Lessons:** t24's two groups are luck of the basin; the 40% best predicts it, but every way to choose between basins pays as much
  compute as it gains (as 037, 127, 208 / 209). A 16-seed screen on one instance can show −0.5% by chance: 32 seeds or more.
