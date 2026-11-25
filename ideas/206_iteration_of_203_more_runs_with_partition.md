# 206 – More, shorter runs with a partition of their routes (N ≤ 700)

- **Parent:** 203 (partition at 0.1 s: −0.043%, t −4.5), 194 (`RESTARTS` 2–6)
- **Date:** 2026-11-25

## Idea

Partition the routes of the new bests (second 70% of each run) of R independent runs, R 3 / 4 / 5 / 6, with 0.1 s of search. More runs give more different routes to combine.

## Why

199 / 203 lost the gain mostly to a pool of only three runs. The user asked for small steps; 203 alone failed its rule, so this is a new version measured on fresh data with a smaller bar fixed before the run.

## Expected effect

−0.03 to −0.08%; probability that the rule is passed about 30%.

## Implementation notes

Pre-test offline (`build/x189/pool2.cpp`, `RESTARTS` macro, `sp2` 0.1 s), 33 instances, seeds 3201–3206, 198 runs per R, baseline = R 3 without partition. The 0.1 s is not charged here (about 1% of the search, +0.006%).
Rule: the R with the lowest mean goes on if its mean ≤ −0.05% and t ≤ −2.5. Then a solver version (time charged, node limit), confirmation on new seeds and gen11 (at least 780 pairs): mean ≤ −0.03% and t ≤ −2.5, gen11 ≤ 0,
no type worse with t ≥ 2.5, types 1–10 not worse than +0.02%, size below 100,000 bytes, ASan and fuzz clean. Then one probe submission.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (offline prototypes `build/x189/b.q3` … `b.q6`, `sp2` with 0.1 s; plan `07ed8fc`).
- **Pre-test** (33 instances × seeds 3201–3206, 198 runs per R, against R 3 without partition): R 3 with partition −0.038% (se 0.005, t −7.0), R 4 −0.055% (se 0.050, t −1.1), R 5 −0.032% (t −0.7), R 6 −0.081% (se 0.041, t −2.0).
  Without partition: R 4 −0.022%, R 5 +0.006%, R 6 −0.035%. Against R 3 with partition: R 4 −0.017 (t −0.3), R 5 +0.006, R 6 −0.043 (t −1.0). The 0.1 s limit was hit in 111 / 133 / 147 / 155 of 198 runs.
- **Rule:** the R with the lowest mean (R 6) has t −2.0, not ≤ −2.5: failed. R 3 with partition has t −7.0 but a mean of −0.038%, above the bar of −0.05%.
- **Verdict:** failed, nothing adopted. The partition itself is now seen in three samples (203: −0.043%, here −0.038%), worth about 0.02 points (five tests), before the 0.1 s it costs.
- **Lessons:** the number of runs does not add to the partition beyond noise; the t of the R 3 row is large only because it is compared with itself before the partition.
- **Note:** the submission count in the plan ("one probe") was changed by the user to five on 2026-11-25; not needed here.
