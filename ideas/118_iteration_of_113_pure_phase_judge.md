# 118 – Type-pure early phase, judged on the judge

- **Parent:** 113
- **Date:** 2026-11-21

## Idea

Idea 113 again, cleanly: with `K ≥ N`, the constructions and every reinsertion until the search fraction
`PURE_END` only use routes of the customer's type (by the route's first customer); mixing is allowed after.

## Why

Test 19's result is fixed by the early basin (117). Our generated instances do not reproduce test 19, so 113's
local verdict (−0.18% n.s.) does not decide; one judge result ≥ 3.75 on test 19 would (never in 79 of ours).

## Expected effect

A better basin on test 19; small changes elsewhere.

## Implementation notes

A global `purePhase`, set before the constructions, cleared at `PURE_END` in the search loop. `PURE_END` 0 is
decision-identical to the release (checked).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commits:** `3b5d279` (`PURE_END` 0.2), `ecadc9f` (0.15).
- **Local, fixed-work, seeds 16–23:** test-19 set 0.2 −0.18%, 0.1 −0.27% (n.s.); village set 0.2 +0.26%
  (t 1.6), 0.1 +0.49% (w20 +0.8 / +1.5%).
- **Judge:** 0.2 **94.23** (our best; 19: 3.55, 21: 3.73, 22: 3.59, 24: 3.90); 0.15 93.70 (19: 3.64).
- **Verdict:** failed (decided locally, rule 7.1: judge results do not choose variants); reverted in the
  commit after `ecadc9f`.
- **Lessons:** test 19 was not lifted to the leaders' level (3.55, 3.64).
