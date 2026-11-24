# 187 – Re-time a day instead of simulating it again, plus the carried bounds of 186

- **Parent:** 158 (retime on a τ change), 186 (carried day bounds)
- **Date:** 2026-11-24

## Idea

On a τ change `retimeDays` keeps the days whose first service start does not move and simulates every other unchanged day again in full (`simulateDay`: loads, time maps, distances, matrix
reads). Only the schedule (st, dep, cumulative waiting, lateness, return time) depends on τ. Walk the day with the delay instead: the arrival time of a stop follows from the old
data (service start minus its waiting), no matrix read; once a stop's service start does not move, the rest of the day only shifts cw and key by a constant. Together with 186 (`BOUND_STOP` 0.02, carried
minima).

## Why

Profile after 179 (top of stack, r22 / t24): simulateDay under retimeDays 6% / 9%, under insertCustomer (simulateDayPart) 10% / 6%, the call bound 11% / 9%.

## Expected effect

Same decisions; local time −3 to −7% in total with 186, i.e. about +0.03 to +0.05 points. 60% that the exactness holds with a gain of at least 3%.

## Implementation notes

Exact: identity at fixed iterations against `4a079ad`, `CHECK_REBUILD` and `CHECK_FAST` builds, then fuzz and a judge probe (FIXED_ITERS 8000, same costs on all tests).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `0853364` (ideas 186 and 187 together; reverted), judge probes `e4b24bc` (old) and `fbaf925` (new), one timed submission `9ca6d37` (94.81, max judge time 9.906 s).
- **Identity:** 134 of 134 runs (67 instances × 2 seeds, `FIXED_ITERS` 8000) equal to `4a079ad`; `CHECK_FAST` + `CHECK_REBUILD` and ASan / UBSan builds clean on 12 of 12 instances;
  `CHECK_PRUNE` clean on 11 of 12, on t24 it stops with bound −1.9e-9 against ref −3.7e-9, also with the old code (rounding, harmless). Fuzz 40 of 40 feasible.
- **Local time** (`FIXED_ITERS` 25000, user time, 3 runs at a time): carry alone 0.976, carry + retime 0.971 (10 instances × 3 seeds). Re-timing alone gives about 0.6%: the days it saves are mostly
  absorbed days already, the changed days stay `simulateDay`. Re-timing before the insertion (so that a partial update could follow) gave nothing (0.970 = 0.970).
- **Judge probes** (`FIXED_ITERS` 8000, 2026-11-24): the same cost on 26 of 26 tests; time ratio on tests 6–25 1.013 (se 0.023) after 0.15 s start-up, 1.032 (se 0.029) on 11–25, slower on 9 of
  20. No gain, perhaps a small loss; the judge is memory-bound and the local timing does not predict it (095, 104, 155 again).
- **Verdict:** failed on the judge: reverted, `4a079ad` stays. (The local gain of 186 was the best of 4 variants.)
- **Lessons:** one judge probe per variant has a per-test scatter of about ±8%, so it cannot resolve a 3% gain; a speed idea needs a predicted gain of at least 5–8% to be worth a probe.
