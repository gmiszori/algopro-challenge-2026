# 123 – Diagnosis of the many-window type; inflated rural fee early in the search

- **Parent:** 109
- **Date:** 2026-11-22

## Idea

Part 1 (diagnosis, many-window urban type, judge tests 20 and 22; proxies r20, r22):

- exact polish (2-opt, Or-opt, 2-opt*, the 038 diagnostic) of the final solution;
- every day solved on its own (one-day instances, our solver, 10 s each) as a rough bound on the cost of
  consistency;
- a capped route count (K lowered in the input);
- the split starts (021) also when K = N.

Part 2 (grouped type, test 19): on v191 the best known solution (9 routes) has two mixed routes that serve
urban customers in their 8–11 window and rural customers afterwards (until 14:00) at the cheap urban tariff;
typical 10-route solutions keep the rural customers in rural-tariff routes. To push the search towards mixed
routes, the rural fixed fee is `S0_MULT` × S0 during the first `S0_END` of the search, then the true fee
(all routes re-evaluated, the best restarts from the current solution).

## Why

Tests 20/22 lose 0.14/0.17 points against the leaders and test 19 0.37 points.

## Expected effect

Part 1: name the structure we miss. Part 2: more runs reach the 9-route basin on the grouped type.

## Implementation notes

`setRuralFee` sets `S[0]`, clears the singleton-cost memo and re-simulates every route. `S0_MULT` 1 is
decision-identical (v191 seed 19 = 30,479,266). Patch outside the repository (scratchpad `idea123.diff`).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (patches outside the repository).
- **Results, part 1 (r20, r22):**
  - Exact polish of the final solution: −0.06% on both. No local blind spot.
  - Each day solved on its own: r22 51.67M against 56.39M consistent (−8.4%), 10.4 cars a day against 14.3.
    The rural part costs 30.6M per day against 32.3M consistent (−5%, 3.1 against 3.3 cars). The urban part
    needs 7.3 against 11 cars a day.
  - Rural routes are 57% of the r22 cost (three routes run every day, 485–720 km a day). 10× compute does
    not change them; it only lowers the urban km (−1.9%).
  - Capped route count, seeds 16–23: r20 K 12 / 13 +0.42% / +0.43%, r22 K 14 / 15 +1.39% / +1.01%.
  - Split starts with K = N: test-19 set +0.02% (n.s.), realistic suite +0.28% (t 1.8; t24 +1.5%).
  - Visit days in our proxies and in the real samples are random, not periodic, so no phase grouping.
- **Results, part 2:**
  - Two-stage check (half the work on a copy with S0 × 1.4, then a warm start on the true instance), against
    the same two stages with the true S0: v191 −0.8%, v192 −2.8%, v193 −0.7%. The restart itself costs
    +1 to +3%.
  - In the solver, fixed-work, test-19 set, seeds 16–23, pooled: × 1.3 −0.04%, × 1.6 +0.07%, × 2.0 +0.16%,
    × 1.6 until 0.5 +0.70% (t 2.9). Per instance it helps v191, x19e, x19f (−0.6 to −1.3%) and hurts v193,
    x19b (+1.6 to +2.3%, worst seeds +10%).
- **Verdict:** failed.
- **Lessons:**
  - The good structure depends on the instance. On v191 it is mixed routes; on v193 it is large rural-only
    routes (109). A fixed nudge helps one and hurts the other.
  - The many-window type has no local gap. The consistency cost (8.4% against the per-day solutions) sits in
    the urban car count, and our search does not reduce it with more compute or with a route cap.
