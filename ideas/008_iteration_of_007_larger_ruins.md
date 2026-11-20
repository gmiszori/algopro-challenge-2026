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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
