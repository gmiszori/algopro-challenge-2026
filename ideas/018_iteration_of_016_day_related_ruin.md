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
