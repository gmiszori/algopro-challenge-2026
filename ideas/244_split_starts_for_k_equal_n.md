# 244 – Giant-tour split starts also when K = N

- **Parent:** 021 / 022 (split starts, K < N only), 242 (t24 basins)
- **Date:** 2026-11-28

## Idea

`splitStarts` (giant tours by nearest neighbour + 2-opt and sweeps, cut by the exact DP split of Prins) runs only when K < N; 022
found that with K = N "the split cuts the tour into too many routes and only costs time". Run it for K = N too (`SPLIT_ALL`): its
best solution competes with the cheapest-insertion starts, the cheaper one starts the search. Nothing else changes.

## Why

242: on t24 the final cost depends on the basin, which is fixed in the first 40% of the search (correlation of the 40% best with the
final cost +0.67); the start decides where the hot phase begins. Smoke test (fixed work at judge level, seed 5601): the split start
costs 381M against the insertion start's 549M on t24, and the run ends at **204.40M against the release's 213.26M**; on nestedH_2
159M against 347M at the start (final 110.04M vs 109.99M). The split takes 7–9 ms on these instances; 022 was measured long before
the current search (139, 167, 214–225), on other suites.

## Expected effect

t24 −0.5 to −1.5%; other K = N types between −0.5% and +0.2%; K < N unchanged. Rule, fixed in advance:

- **Stage 1:** `SPLIT_ALL` 1 against the release, fixed work at judge level, t24 seeds 5601–5616 and every local suite (gen10–gen13,
  nestedH_1–4, y7q1–4, t06, t18) seeds 5701–5702. Goes on if the pooled K = N pairs are ≤ −0.1% with t ≤ −1.5 and no suite is worse
  than +0.3%.
- **Stage 2:** fresh seeds (t24 5631–5646, the suites 5711–5714). Adopt if pooled ≤ −0.1% with t ≤ −2.0 and no suite worse than +0.3%
  with t ≥ 2.
- **Judge:** head to head, at least 20 + 20 submissions alternating with the release (totals only), release last unless the new mean is
  at least the release's in that series.

## Implementation notes

One condition: `if (K < N || SPLIT_ALL) splitStarts(best, bestCost);` (scratch build `build/x240/spl.cpp`). `splitTour` already handles
K = N (no route-count dimension). The split runs until `SPLIT_END` at most, but stops after its 18 tours (7–9 ms here).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (scratch build `build/x240/spl.cpp`, `spl1`).
- **Results:** stage 1, fixed work at judge level, 210 pairs, no invalid output: pooled **−0.085%** (se 0.068, t −1.25); K < N
  instances identical. By type: t24 −0.42% (18 pairs; the −4.2% of the smoke test was one lucky seed), nestedH −1.07 / −0.81 / −1.51 /
  −1.89%, w14 −1.01%, y06 −0.99%; but type 17 worse: k17a +2.36%, p17b +1.00, p17c +2.35, p17d +0.54%; N > 1000 pooled −0.37%
  (t −1.75, n 46; k21–k25 a/b between −0.88 and +0.61).
- **Verdict:** failed by its rule (pooled −0.085% with t −1.25 against ≤ −0.1% with t ≤ −1.5).
- **Lessons:** the split start helps the large instances, above all the hungry urban type, and hurts the urban N ≈ 800 type 17 (a
  cheaper start into a worse basin). The N > 1000 subset was chosen after looking: 245 tests it on fresh seeds.
