# 262 – Smaller ruins on big instances with frequent visits

- **Parent:** 246 / 247 (`RUIN_MAX` 40 above N 1000), 255 (ruin size per day), 237 (nestedH analogs of test 22)
- **Date:** 2026-11-28

## Idea

`RUIN_MAX` 40 instead of 85 for N > 1000, but only where the customers are visited often: act ≥ 0.3, with act = mean visits per
day / N (255). Rare-visit instances (type 23, act 0.10) and the act 0.25 types keep 85.

## Why

246 / 247 found smaller ruins better on the real t24 (act 0.40: −0.70, −0.42, −0.06% on three 64-seed samples) and on the nestedH
analogs of test 22 (act 0.39–0.41: −1.56 / −1.89 / −0.73 / −0.24%), and clearly worse on the rural rare-visit type 23 (act 0.10:
+1.2 to +2.0%); 247 failed on its pooled guard. Mechanism (255): a ruin frees about act × its size stops per day; at act 0.4 a ruin of
up to 85 frees up to 34 stops a day, at act 0.1 only 9. At N 1330 one run gets about 27k iterations (profile 2026-11-28); a smaller
ruin is a cheaper move. Test 22, where the rivals lead most (about +0.19 points), is reproduced only by the high-visit nestedH
analogs (237).

**Bias warning:** the gate (act ≥ 0.3) was chosen after looking at the 247 data per instance. So the screen uses fresh seeds and
includes high-act instances 247 never ran (morningH, uniqueH, h24, the K-limited copies).

## Expected effect

−0.2 to −0.5% on the high-act big instances, all others identical. Rule, fixed in advance:

- **Stage 1:** `-DRUIN_MAX=40` against 256 (`19058fe`), fixed work at judge level (`CAL=k22a` for gen237 / gen240 instances, own
  lines for k24 / h24 / t24 copies as available), seeds 8901–8904 on 20 instances with N > 1000 and act ≥ 0.3: K = N k24a, k24b,
  h24a, h24b, nH_32375, nH_32376, nestedH_1–4, morningH_1/2, uniqueH_1/2; K-limited k24a_k22, nestedH_1_k26, nestedH_3_k27,
  nestedH_4_k23, nH2k25, t24k26 (80 pairs), plus t24 seeds 8901–8932 (32 pairs). Goes on if the 80 pairs pool to ≤ −0.2% with
  t ≤ −2.0, t24 is not worse than +0.1%, and no family (k24 / h24; nested / morning / unique; nH; K-limited) is worse than +0.3%.
- **Stage 2:** the gate as code (N > 1000 and act ≥ 0.3: limit 40), fresh seeds 8911–8918 on the same 20 instances and t24 seeds
  8911–8942; guard: k23a, k22a, k21a (act < 0.3) and y7q1 with 2 seeds must keep their cost exactly. Adopt if the 160 pairs are
  ≤ −0.15% with t ≤ −2.0, t24 not worse than +0.1%, and no family worse than +0.3%.
- **Judge:** head to head with 256, at least 20 + 20 alternating (totals only); 256 stays last unless the new mean is at least
  256's in that series.

## Implementation notes

act is computed once after the input is read (Σ day sizes / (Q N)). `ruinLimit()` (256) gets the case `N > 1000 && act >= 0.3 ? 40`.
The random stream of every other instance is unchanged.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (`-D` build `build/x261/rm40` against `build/x261/base` = `19058fe`).
- **Results:** stage 1, fixed work at judge level, seeds 8901–8904 (t24 8901–8932), no invalid output: the 20 instances pool to
  **−0.000%** (se 0.153, t −0.00, 80 pairs). Families: nested / morning / unique +0.119% (32 pairs; nestedH_1 +0.00, nestedH_2 −0.38,
  nestedH_3 −0.06, nestedH_4 +1.12), k24 / h24 **+0.694%** (t +1.90, 16 pairs; h24b +1.84), nH −1.039% (8 pairs; nH_32375 −1.93),
  K-limited −0.276% (t −1.06, 24 pairs); t24 −0.264% (se 0.153, t −1.72, 32 pairs).
- **Verdict:** failed at stage 1 (pooled −0.000% against ≤ −0.2% with t ≤ −2.0; k24 / h24 worse than +0.3%).
- **Lessons:** the nestedH gains of 247 (−0.24 to −1.89% on 4 seeds) do not repeat on fresh seeds: 4 seeds per instance on N 1330
  cannot resolve ±1%. act does not separate the winners: the t24 analogs k24 / h24 (act 0.36–0.38) lose while the real t24 (0.40)
  gains a little in every sample (−0.70, −0.42, −0.06, −0.26%). Only t24 itself is consistently better; a gate for one instance is overfitting.
