# 018 – Day-aware relatedness (ruin and candidate routes)

- **Parent:** 016
- **Date:** 2026-11-20

## Idea

Relate customers by place **and shared days**. A second neighbour list `nbrDay[i]` holds the NBR = 40 nearest
customers j (by `d(i,j) + d(j,i)`, as `nbr`) that are active on at least one common day
(`activeMask[i] & activeMask[j] != 0`). Use it in:

1. the related ruin: with probability `DAYREL_P` a related ruin takes the seed's `nbrDay` instead of `nbr`;
2. the candidate routes of `reinsert` (macro `DAYCAND`): the routes of `nbrDay[c]` instead of `nbr[c]`.

## Why

- 67–77% of the t12/t18 customers are active on exactly one day; t24's customers are active every 3rd, 6th or
  9th day with a random phase, so two period-3 customers with different phases never share a day. The judge
  tests called "rare visits" (12, 18, 23) are among our weakest (G/X 0.954, 0.958, 0.930).
- The related ruin removes the seed and its geographic neighbours. Customers that are not active on common days
  do not interact when they are reinserted: their insertion costs are on different days, so the "joint"
  reassignment the ruin is meant to enable mostly does not happen. A ruin of customers that share the seed's
  day(s) in one area frees a part of several route-days at once and lets the recreate re-split that day's work
  between routes (fewer km on that day) — which is the gap named in section 8 ("which customers share a
  route").
- Candidate routes: a route passes near c on c's days only if its customers near c are active on those days.
  The routes of day-neighbours are the routes that actually drive nearby when c needs a visit. On K-limited
  tests (7–13 routes) all routes are candidates anyway; this matters on K = N tests with many routes.
- For customers active on many days, `nbrDay` ≈ `nbr` (nearly everyone shares a day), so nothing changes there.

## Expected effect

Screening (5 seeds, `SLOW=4` and `SLOW=1`): t12 and t18 −1% or better with `DAYREL_P` 0.5 or 1; t24 not
worse; t06 neutral. Candidate change: neutral on t12/t18 (all routes are candidates), small ± on t24.
On the generated suite (017): the rare-visit instance (g23) improves.

## Implementation notes

- `buildNeighbors()`: build `nbrDay` next to `nbr` with the same distance key and tie order (`partial_sort` on
  `(d(i,j) + d(j,i), j)` over the j with a common day). If fewer than NBR such j exist, the list is shorter
  (it can even be empty: a customer with no day in common with anyone — then use `nbr[s]` for that seed).
  Cost O(N² log NBR) once, as for `nbr`.
- Macros (defaults must keep the current behaviour **decision-identical**, verify with the `FIXED_ITERS=3000`
  `cmp` check of idea 016 on t04, t06, t12, t18, t24, seeds 1–3):
  - `DAYREL_P` (default 0.0): in `ruin()`, related branch (`u < 0.40`): `const vector<int> &nb =
    (DAYREL_P > 0 && urand() < DAYREL_P && !nbrDay[s].empty()) ? nbrDay[s] : nbr[s];` — the `DAYREL_P > 0`
    guard keeps the random stream unchanged at 0. Draw after choosing the seed s, before `take(s)`.
  - `DAYCAND` (default 0): `candRoutes()` iterates `nbrDay[c]` instead of `nbr[c]` (if `nbrDay[c]` is empty,
    `nbr[c]`).
- Leave the string ruin and everything else unchanged.
- Screening (implementer): non-EVAL builds of the configs (DAYREL_P, DAYCAND) = (0, 0) base, (0.5, 0),
  (1, 0), (0, 1), (0.5, 1); `tools/compare.sh` on t06, t12, t18, t24 with seeds 61–65, once with `SLOW=4` and
  once with `SLOW=1`; `python3 tools/score.py` on the saved outputs. Also report the mean iterations per config.
  Commit the code (defaults = current behaviour) before the runs.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `c83fab5` (macros `DAYREL_P` / `DAYCAND`, default off = 016 behaviour; reverted after the
  evaluation). No logged run (nothing kept).
- **Results:** default build decision-identical (15/15 `cmp`, `FIXED_ITERS=3000`). `nbrDay` has the full 40
  entries on every test (never short or empty).

  Screening, seeds 61–65, cost relative to the base (P, C) = (0, 0):

| Config | SLOW | t06 | t12 | t18 | t24 | g22 | g23 | Local score sum |
|---|--:|--:|--:|--:|--:|--:|--:|--:|
| (0.5, 0) | 4 | +0.09% | −0.71% | +0.60% | +0.35% | −0.98% | −1.26% | 3.514 → 3.505 |
| (1, 0) | 4 | −0.01% | −1.19% | −0.26% | +1.03% | −2.17% | −1.08% | → 3.526 |
| (0, 1) | 4 | +0.03% | −0.54% | +1.12% | +0.49% | −1.81% | +1.04% | → 3.486 |
| (0.5, 1) | 4 | −0.03% | −0.46% | +1.10% | −0.20% | +0.07% | −1.00% | → 3.503 |
| (0.5, 0) | 1 | −0.10% | +0.15% | −0.85% | +1.21% | −1.40% | −0.05% | 3.687 → 3.675 |
| (1, 0) | 1 | −0.23% | +0.09% | +0.10% | +0.44% | −2.48% | −0.67% | → 3.673 |
| (0, 1) | 1 | −0.18% | +0.36% | −0.63% | +0.60% | −0.02% | +1.52% | → 3.683 |
| (0.5, 1) | 1 | −0.21% | +0.05% | +1.17% | −0.12% | −0.59% | −0.50% | → 3.663 |

  Iterations fall with every non-base config (e.g. (1, 0) at `SLOW=1`: t12 −24%, t18 −22%, g23 −19%, t24
  −4%): day-related ruins remove customers that really compete for the same route-days, so more of them find
  feasible positions to evaluate.

  Confirmation of (1, 0), fresh seeds 66–75 (`build/conf018_s{4,1}.txt`):

| Test | `SLOW=4` base → (1, 0) | `SLOW=1` base → (1, 0) |
|---|---|---|
| t06 | 34.397M → 34.443M (+0.13%) | 34.366M → 34.374M (+0.02%) |
| t12 | 25.641M → 25.645M (+0.02%) | 25.595M → 25.572M (−0.09%) |
| t18 | 73.148M → 73.595M (+0.61%) | 72.178M → 72.272M (+0.13%) |
| t24 | 222.25M → 223.28M (+0.46%) | 216.12M → 214.49M (−0.75%) |
| g22 | 78.21M → 77.81M (−0.51%) | 74.39M → 74.19M (−0.26%) |
| g23 | 87.45M → 86.43M (−1.17%) | 86.07M → 85.07M (−1.16%) |
| Local score sum | 3.530 → 3.497 | 3.644 → 3.663 |

- **Verdict:** failed (not a clear win: only g23 improves consistently; the screening gains on t12 and g22 were
  noise; local sum worse at `SLOW=4`, better at `SLOW=1`).
- **Lessons:**
  - A day-aware related ruin helps the rural rare-visit type (g23 −1.2% at both speeds, the only steady
    effect) but costs 5–25% of the iterations elsewhere, which eats any gain on the time-bound tests.
  - Day-aware candidate routes (`DAYCAND`) are neutral to worse: the geographic neighbours' routes are the
    better candidates.
  - Third false winner of a 5-seed screening on g22 (−2.2% → −0.5%): screening differences below ~2× the
    seed sd are not signals.
  - Possible later use: as one operator among others under adaptive weights (ALNS), where it would only be
    chosen on instances where it pays.
