# 008 – Larger ruins

- **Parent:** 007
- **Date:** 2026-11-20

## Idea

Find the upper end of the ruin size. 007 raised `RUIN_MAX` from 20 to 40 (removed customers per iteration:
uniform 1 .. min(N, RUIN_MAX)) and it helped every test, but 40 was the largest value tested (10 < 20 < 40).
Test 60, 90, 140 and a size that scales with N.

## Why

- 007: RUIN_MAX 40 won by +0.17 in the score sum despite 40% fewer iterations; the trend was still rising.
- The ruin has to touch a route-day's structure: a route has 45–120 customers, each active on ~15–25% of the
  days, so removing 40 customers spread over a few routes still removes only a few stops per route-day.
- A size that scales with N could matter for the hidden test groups: N ranges from 25 to 1500, while a fixed
  cap treats N = 138 and N = 1263 alike. Candidate: `RUIN_MAX = max(40, N / 10)` (t06 40, t12 46, t18 91,
  t24 126).

## Expected effect

- Some value > 40 beats 007 by ≥ 0.03 in the 5-seed score sum; t24 (iteration-bound) is the risk.
- If the fixed winners differ by test size, the scaled variant should be at least as good as the best fixed
  value on every test.

## Implementation notes

- `RUIN_MAX` is already a macro. Add a second macro `RUIN_DIV` (default 0 = off): when > 0, the cap is
  `max(RUIN_MAX, N / RUIN_DIV)`. In `ruin()`: `int cap = RUIN_DIV > 0 ? max(RUIN_MAX, N / RUIN_DIV) :
  RUIN_MAX; int k = 1 + irand(min(N, cap));`. (Make `cap` a static computed once if you prefer.)
- Stage 1: non-EVAL binaries for baseline (007 defaults), RUIN_MAX 60, 90, 140, and RUIN_MAX 40 with
  RUIN_DIV 10. `tools/compare.sh` on t06, t12, t18, t24, seeds 1–5, at most 4 parallel; score with
  `python3 build/score.py`.
- Winning rule (same as 007): sum > baseline + 0.03 and no test's mean cost more than 1% worse than the
  baseline's. Among the winners take the best sum; if the scaled variant is within 0.01 of the best fixed
  winner, prefer the scaled variant (it adapts to the hidden N ranges).
- If the best winner is the largest value tested (140) or the scaled one, also run RUIN_MAX 200 and
  RUIN_MAX 40 / RUIN_DIV 6 against it (seeds 1–5) before deciding.
- Also run t04_bekescsaba (N = 25) once with the chosen setting (run_all covers it) — it must stay at
  2,536,421.96 or better.
- Set the chosen defaults, commit, `tools/run_all.sh 008` (all feasible; if only the first test fails on time,
  rerun that test: macOS first-launch overhead, see CONCEPT.md lesson 007), commit results/log.csv, push.
  Final `tools/compare.sh "build/v007 build/v008" "<4 tests>" "1 2 3 4 5" 4` (v007 = non-EVAL build of commit
  `8866171`), scored with score.py.
- Report all score.py tables, mean iterations per config and test, and route counts if they change.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `6209279` (macro `RUIN_DIV`, default 10 = cap max(40, N/10)), log `1918bb8`. Reverted by
  `67952f7` (default `RUIN_DIV 0`, i.e. the 007 behaviour; the macro stays). Revert run logged at `95887c2`.
- **Results:** logged run of `6209279`:

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t00 (example) | 110.00 | 0.9091 | 0.751315 | 8.53 |
| t04 | 2,536,421.96 | 0.9896 | 0.969073 | 8.52 |
| t06 | 34,352,592.89 | 0.9781 | 0.935706 | 8.52 |
| t12 | 25,647,092.48 | 0.9514 | 0.861103 | 8.52 |
| t18 | 72,242,947.11 | 0.9731 | 0.921467 | 8.52 |
| t24 | 217,660,333.27 | 0.9648 | 0.898090 | 8.52 |

  Sum 4.5854 (007 logged: 4.6827; single runs are noisy).

  Stage 1, seeds 1–5 (mean cost; sum of seed-mean scores; mean iterations on t24):

| Config | t06 | t12 | t18 | t24 | Sum | Iter t24 |
|---|--:|--:|--:|--:|--:|--:|
| RUIN_MAX 40 (007) | 34.47M | 25.58M | 72.77M | 219.5M | 3.573 | 14.0k |
| RUIN_MAX 60 | 34.34M | 25.47M | 72.33M | 219.0M | 3.618 | 11.5k |
| RUIN_MAX 90 | 34.40M | 25.58M | 72.26M | 217.3M | 3.626 | 6.7k |
| RUIN_MAX 140 | 34.44M | 25.40M | 71.87M | 221.0M | 3.611 | 6.8k |
| max(40, N/10) | 34.40M | 25.58M | 71.57M | 218.1M | 3.642 | 7.6k |

  Stage 2: max(40, N/6) 3.606, RUIN_MAX 200 3.565 (both lose on t24). Chosen: max(40, N/10).

  Fresh confirmation, seeds 1–5, 007 → 008: t06 34.44M → 34.36M, t12 25.46M → 25.46M, t18 72.73M → 72.02M,
  t24 216.93M → 219.08M (+0.99%). Sum 3.621 → 3.627 (+0.006). The identical 007 code gave t24 219.5M in stage
  1 and 216.9M here: seed means still move by ~1%.

- **Verdict:** failed (within noise). The stage-1 advantage (+0.069) shrank to +0.006 on the confirmation and
  t24 got worse by 1%, so the 0.03 rule is not met. Reverted to the 007 behaviour.
- **Lessons:**
  - Ruin sizes 40–140 are a flat plateau; the differences between them are seed noise. 40 stays (twice the
    iterations of the larger caps, safer on a slower judge machine).
  - Winner's curse: picking the best of 5 configs on the same 5 seeds overstates its gain. From now on the
    winning rule is applied to a confirmation run on fresh seeds (6–10), not to the selection run.
