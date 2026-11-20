# 036 – Improvement-only route elimination

- **Parent:** 031 (code of `40e9b9b`)
- **Date:** 2026-11-20

## Idea

With probability `ELIM_P` (0.005) per iteration, the ruin removes a **whole route of any size** (the smaller,
by customer count, of two random live routes) instead of the usual ruins. The recreate is unchanged. Such an
iteration is accepted **only if the new cost is lower than the current cost** (no SA acceptance), so a failed
attempt only costs its compute (~3 normal iterations).

## Why

- New local types g14/g19 ("rural customers in groups, closer to the depot", judge tests 14 and 19; generator
  spread `grouped`): fees are 87% of the cost (g19: fees 25.1M, km 3.7M) and every route runs every day, so
  one route more costs ~34 days × 47–100k ≈ 5–10% of the total.
- g14 seeds 1–10 are bimodal: seven at 16.37–16.69M with 7 routes, three at 17.55–17.86M; seed 1 (17.69M)
  ends with 8 routes. The R&R removes whole routes only up to 40 customers (`ROUTE_REMOVE_MAX`); these routes
  have ~60, so an extra route is never removed again.
- Judge test 19 is our worst and most volatile test (scores 0.869 and 0.738 for the same algorithm).
- 009 removed big routes as ordinary SA moves (t24 +2.3%); here the removal is improvement-only, so it cannot
  push the search into worse states.

## Expected effect

g14: no 8-route outcome, mean −1 to −2%, sd halved; g19 better or equal; t24, t18, t12, g20–g23 not worse
(|t| < 2).

## Implementation notes

- Macro `ELIM_P` (default 0 = off, decision-identical; test 0.005). In `ruinAndRecreate`, before `ruin`:
  `elim = ELIM_P > 0 && urand() < ELIM_P` (draw only when `ELIM_P > 0`, so the default random stream is
  unchanged). If `elim`: choose two random live routes, take the one with fewer customers, mark all its
  customers removed; skip `ruin()`.
- Acceptance: `if (ok && (elim ? newCost < curCost - 1e-6 : SA rule))`.
- Count elimination attempts and successes (stderr).
- Smoke test: g14 seed 1 (the 8-route seed) must end with 7 routes; then g14/g19 seeds 1–10, then the
  screening on t24, t18, t12, g20, g21, g22, g23 (10 seeds, full speed).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
