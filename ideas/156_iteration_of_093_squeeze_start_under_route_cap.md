# 156 – Squeeze start under a binding route cap

- **Parent:** 093 (fleet minimisation), 022 (split starts for K < N)
- **Date:** 2026-11-22

## Idea

When K < N and every capped insertion start fails (the routes fill up before every customer is placed), build
one **uncapped** insertion start (more than K routes) and squeeze it during the search: the R&R runs with the
fleet capped at its current size, every `SQ_STEP` (2%) of the search one `fleetMin` step (remove the smallest
route, repair with one route fewer, budget `SQ_FM_T` 0.1 s) is tried, and a new best is recorded only once at
most K routes are left. Until then the split start (the old start) stays the output fallback. `SQUEEZE 1` (a
pure-repair squeeze before the search) is kept as a switch; `TEMP_ANCHOR 1` (temperature scale from the best
cost, not the start cost) too.

## Why

The leader's typical draw (last 10 submissions) is ahead of ours by 0.28 points, and almost all of it is on the
tests with a route cap (7, 12, 18, 21: +0.24) and on 19. Test 21 (K = 35, N = 1423) has our widest judge spread
(G/X 0.958–0.997) while tests 11 and 16 of the same type with K = N do not. Our proxies of the type use 23–30
routes, so K = 35 never binds there. Capping them below their natural route count reproduces the signature:

- r21 at K = 23: every capped insertion start fails, the start is the giant-tour split at 793M (final ≈ 180M,
  4.4× the final cost; the temperature is 4.4× too hot), the search is still descending fast at the end, and
  the 6 seeds split into two groups, 180.7–182.2M and 190.0–190.7M (spread 5.5%; uncapped 2.7%).
- Anchoring the temperature to the best cost: mean −0.75% (6 seeds), the bad group remains. The start is the
  problem.
- A pure repair squeeze (32 → 23 routes before the search) fails at the last route even with 3 s.

## Expected effect

Instances where the capped insertion fails: −0.5 to −2%, no bimodal 190M group on r21 K = 23. Everything else
decision-identical (the path only runs when all capped insertion starts fail).

## Implementation notes

- `solve()`: after the starts, if `K < N && insBest >= INF`: construct with `K = N` temporarily (orders[0],
  open when cheaper); if it has more than K routes, `sqFallback` = the split best and the R&R starts from the
  uncapped solution.
- `ruinAndRecreate`: `sqActive` while more than K routes are live: `routeCap` = live routes, the removal step
  every `SQ_STEP`, no best recording, no fleet trial at 40% and no stall reset before the squeeze ends.
- Decision identity off-trigger checked: t12, t18, t24, u20a, m21a, r21, g07 identical (fixed work, seed 9).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** see the commit "feat: idea 156" (`SQUEEZE` 1 = fallback only). The screened variants (squeeze
  whenever the capped insertion fails, pure-repair squeeze, `TEMP_ANCHOR`) are in the working-tree history of
  that day only; the results are below.
- **Stage 1** (fixed work at judge level, seeds 71–76 / 81–84, base vs squeeze whenever all capped insertion
  starts fail): r21 K 23 −1.9% (base 180.7–190.7M, two groups; squeeze 180.0–184.7M), m21 K 25 −1.77%,
  r21 K 24 −0.55%, t18 K 13 −0.20%, g21 K 22 +0.67%. `TEMP_ANCHOR` 1 on r21 K 23: −0.75%; with factor 27 +0.2%.
- **Stage 2** (fresh seeds 85–92, 7 capped instances): g21 K 22 +0.84%, r21 K 23 +0.94%, m21 K 25 −0.25%,
  r21 K 24 +1.76%, u22 K 19 −0.13%, t18 K 13 and u20 K 18 identical (their capped insertion succeeds);
  **pooled +0.45% (se 0.17, t 2.6)**. Stage 1 was seed luck: the 190M group of base did not come back.
- **Robustness:** g21 K 20 and m21 K 22 have no start under the cap (split and capped insertion fail); the
  old code spent the whole 10 s on capped insertion attempts and wrote singletons (invalid output, 0 points).
  With the squeeze as a fallback (capped attempts stop at 1.0 s, then the uncapped start is squeezed during
  the search): 20 routes at 16% of the search, final 158.3M / 222.7M, both feasible by the checker.
- **Verdict:** failed as a better start; **adopted as a fallback** (`SQUEEZE` 1 only when no start fits K
  routes). Decision-identical wherever any start fits: t06, t12, t18, t24, u20a, m21a, g07, r21 K 23,
  g21 K 22, t18 K 13 (fixed work, seed 9).
- **Lessons:**
  - A start 4× above the final cost does not make the search worse on average: threshold accepting from the
    giant-tour split catches up, and an uncapped insertion start squeezed down converges to slightly worse
    basins (+0.45%).
  - Two-stage screens remain essential: a 6-seed −1.9% with an apparent bimodal base reversed completely.
  - The test-21 gap to the leader is not explained by a binding cap in our proxies.

- **Judge** (`75bc418`, one draw): **94.60**, within the range of the identical-decision predecessor (94.43–94.88);
  test 7 again 13.85M (the fallback does not trigger on the preliminary tests, as expected).
