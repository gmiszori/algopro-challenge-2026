# 240 – Squeeze the fleet by four routes on the test-22 type, measured on the judge

- **Parent:** 239 (gate, judge A/B), 156 (squeeze), 050 / 093 (fleet minimisation)
- **Date:** 2026-11-27

## Idea

At `FM_AT` (40% of the search), on instances that pass the gate of 239 (N > 1000, urban share ≥ 0.7, at least 0.05 N distinct
(a, b) windows), the single fleet-minimisation attempt is replaced by a squeeze: the fleet cap is set to the live route count
minus `DS_D` (4), the squeeze of 156 removes one route per `SQ_STEP` with `fleetMin`, and the fleet stays capped for the rest of
the search. A trial of 30% of the search: without a new best by then, the solution from before the squeeze is restored and the cap
is lifted (the natural search goes on). Macro `DS_D` (0 = off, the release); the cap is a variable `capK` (= K, or the target).

## Why

Diagnostic of 2026-11-27 (fixed work at judge level, `build/x240/`, results in the session scratchpad `y7/`):

- On the test-22 analogs of 237 (`gen237/nestedH_1–4`, which reproduce test 22's compute slope), 4× compute is −1.10% (se 0.34,
  16 pairs), and the better runs have **one route fewer** in almost every pair; every route runs on all 40 days, one urban route
  is about 1.8% of the cost.
- A hard fleet cap from the start (K edited in the input) is much better than more compute there: nestedH_2 K 24 / 25 / 26
  −4.1 / −3.6 / −2.3% against the natural 27–28 routes (4 seeds); nestedH_1 K 25 −4.1%, nestedH_3 K 27 −2.6%, nestedH_4 K 22
  −6.7%. The search's own fleet is 3–4 routes too large on this type. The same cap is worse on most other big types (k16a, k20a,
  k22a, k23a, k24a +0.3 to +22% one to three routes under the natural count; k25a infeasible); k17a (−2.3% at one route fewer) and
  k19a (−1.7%) gain from one route fewer only. t24: K 26 −0.3%, 27 ±0, 25 +2.2%.
- Neither an opening price (078's `OPEN_PEN` 0.25–1.0: nestedH −0.3 to −1.4%, others up to +1.5%) nor a second fleet attempt at 70 /
  80% (±0.1%) nor the fleet-minimisation knobs (`FM_AT` 0.25 / 0.6, `FM_TRIAL` 3, `FM_CHOICE` 6, `FM_BUDGET` 1: all within
  ±0.6%, noise) get there.
- The squeeze at 40% with a 30% trial, nestedH_1–4, seeds 5501–5502 (8 pairs): by 3 routes −1.88% (t −4.1), **by 4 −2.39% (se 0.72,
  t −3.3; every instance −1.9 to −3.1%)**, by 5 −0.96%; by 4 at 30% −1.78%, at 50% −2.55%, at 10 / 20% +0.2 / +0.4%. All trials were
  kept. Ungated on the other big types (by 2 / 3 routes) +0.3 to +3.7% (the trial costs compute even when it is undone): hence the gate.
- The gate also passes the old analogs k22a / k22b ("many" windows, a quarter of the customers per day): there the squeeze is
  **+0.88%** (se 0.31, t +2.85, 8 pairs). Which of the two the real test 22 resembles only the judge can say (239's method: on the
  preliminary set only test 22 can pass the gate, the other 24 tests are the control).

## Expected effect

Test 22 +0.15 to +0.3 points if it behaves like nestedH (−1.5 to −3% cost), −0.05 to −0.1 if like k22a. Rule, fixed in advance:

1. **Probe (one submission):** an EVAL build that writes singleton routes when the gate holds. If any test other than 22 drops, or
   test 22 does not, the gate is not what we think: stop and re-plan.
2. **A/B:** ten submissions of the `DS_D` 4 build, test 22's points against the 110 pooled release draws (`results/judge/release_pooled.txt`,
   test 22 mean 3.387, sd 0.085). **Adopt** if test 22's mean is at least 0.06 points above 3.387 with Welch t ≥ 2.0 and the sum of the
   other 24 tests is not lower by more than 0.15 points. Otherwise drop (`DS_D` stays 0). After the ten draws the release (or the
   adopted build) is submitted again as the last submission.

## Implementation notes

`capK` replaces `K` in the route cap and the squeeze of `ruinAndRecreate` (reset to K at the start of every run); with `DS_D` 0 the
decisions are the release's (checked: t24, t12, k17a, nestedH_2, y07d6_1 identical, fixed work). The squeeze block runs instead of the
first fleet-minimisation attempt; the trial restores `fmPre` and lifts the cap. Source 99,894 bytes after shortening four comments.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._
