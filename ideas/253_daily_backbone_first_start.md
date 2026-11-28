# 253 – Start from the daily backbone: most frequent customers inserted first

- **Parent:** 002 / 044 (cheapest-insertion starts), 242 (t24 basins), 244 (split starts)
- **Date:** 2026-11-28

## Idea

The insertion starts use farthest-first orders (and two window orders), and the cheapest start wins. On t24, 350 of the 1263 customers
are visited on all 39 days (about 70% of every day's stops) and 545 on 3 days only: the daily customers are a backbone that repeats
every day. `BB` 2: the start inserts the customers by days active (descending), farthest first among equals, and this start is used
whatever its cost. (`BB` 1 only adds the order to the competition; the cheaper farthest-first start then wins on t24.)

## Why

242: t24's final cost depends on the basin fixed early; the start decides where it begins. A backbone-first start puts the routes where
the daily customers are. Smoke test (fixed work at judge level, seed 6101): start 627M (farthest first 549M), final 211.49M against the
release's 213.63M (one seed).

## Expected effect

t24 −0.3 to −1%. Rule, fixed in advance: stage 1 t24 seeds 7101–7132 and k21–k25 a/b seeds 7101–7104 (`BB` 2 against the release);
goes on if t24 ≤ −0.3% with t ≤ −2.0 and the analogs pooled ≤ +0.1%. Stage 2: fresh t24 seeds 7201–7264, the same analogs 7201–7208
and the rest of the suites (gen13, gen10 z, nestedH) seeds 7201–7202; adopt if t24 ≤ −0.2% with t ≤ −2.0 and everything else pooled
≤ +0.05% with t ≤ +1.0. Then the judge head to head (20 + 20, totals only, release last unless the new mean is at least the release's).

## Implementation notes

Scratch build `build/x240/bb.cpp` (macro `BB`; 0 = the release). With `BB` 2 only one start is built (the others are skipped).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (scratch build `build/x240/bb.cpp`, `bb2`).
- **Results:** stage 1, fixed work at judge level, no invalid output: t24 seeds 7101–7132 **+0.002%** (se 0.370); k21–k25 a/b
  seeds 7101–7104 −0.181% (se 0.190, t −0.96; k23b −1.57, k24b +0.98%).
- **Verdict:** failed (t24 ±0 against ≤ −0.3% with t ≤ −2.0).
- **Lessons:** the start does not decide t24's basin (with 244 / 245: neither a split start nor a backbone start moves it); the hot
  phase forgets it. The per-pair spread on t24 is about 2%, larger than earlier estimates.
