# 232 – Diagnostic: screen insertion positions on a few days, check the top ones exactly

- **Parent:** none (speed bet after 228–231; the 30× compute run of 144 reaches t24 −3.1%, the new target is −5.7%)
- **Date:** 2026-11-26

## Idea

Rank every insertion position of a reinserted customer by its cost change on m of its active days (m = 2–4: the route's peak days,
random days, or days spread over its days), evaluate only the best k positions exactly on all days. Decisions stay exact for the
top k; the hope was 3–10× fewer day evaluations on the big instances (t24: 69% of the visits are daily, up to 39 days per position).

## Why

The leaders are beyond our 30× compute on t24; if the insertion is the cost, a cheaper screen would buy compute.

## Expected effect

Diagnosis: (1) how often the exact best position is in the screened top k; (2) the day evaluations per call now and with the screen.

## Implementation notes

Copy `build/x232/diag.cpp` of the release: every 211th `reinsert` call (customers with more than 4 days, first 400 per run) evaluates
every position of the candidate routes exactly (`rebuild`) and by the screen (each sampled day simulated at the route's current tau, no-wait
duration check on those days only). Wall-clock runs (10 s, seed 3) on t24, t18, k16a, k17a, k19a, k20a, k22a, z13a; work counters
(`calls`, `pos`, `fast`, `prop`) from the same runs. The samples come from the early part of the search.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (diagnostic copy, not in `src/`).
- **Results:** 3177 samples, on average 16.8 active days and 228 positions per call.

  | Screen | Exact best in top 1 | top 3 | top 10 |
  |---|--:|--:|--:|
  | 2 peak days | 47% | 72% | 93% |
  | 3 peak days | 53% | 78% | 95% |
  | 4 peak days | 58% | 82% | 97% |
  | 3 random days | 44% | 69% | 90% |
  | 3 spread days | 43% | 68% | 90% |

  The release already evaluates only **9–27 day-slots (`fastSlot`) per call** (t24 27.3, k20a 16.5, k22a 17.1, t18 9.0), against
  about 228 × 16.8 ≈ 3800 for a naive scan: `callExcluded` and the lower-bound pruning are already a screen with exact bounds. A
  3-day screen would need about 228 × 3 ≈ 680 day evaluations per call, 25–75× more than now, and still miss the best position in 22%
  of the calls (top 3).
- **Verdict:** failed (diagnosis): no speed to gain from a day screen, and it would cost quality.
- **Lessons:** the insertion is not slow per call; the bounds of 005/010/179 already reduce it to a few dozen exact day evaluations. The
  time goes into the number of calls (customers × candidate routes) and the updates. A large speed-up would have to come from fewer
  calls (smaller or smarter neighbourhoods), not from cheaper calls.
