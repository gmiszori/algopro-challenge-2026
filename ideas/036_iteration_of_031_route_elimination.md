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

- **Commit:** `33dd724` (`ELIM_P`, default 0 decision-identical: 18/18 `cmp`; also the generator type `grouped` and
  g14/g19 in `tools/gen_suite.sh`), solver part reverted in `e006b12`.
- **Results:** smoke test g14 seed 1: 16.35M, 7 routes, 425 attempts / 2 accepted (the default run of that seed
  had 17.69M with 8 routes before). Then 10 seeds, full speed, `ELIM_P=0.005` vs 0:

| Test | Mean default | Mean 036 | Change | t |
|------|------:|------:|------:|---:|
| g14 | 16.78M (sd 3.4%) | 16.99M (sd 4.2%) | +1.43 ± 2.08% | +0.7 |
| g19 | 29.60M (sd 2.1%) | 29.39M (sd 1.9%) | −0.68 ± 0.73% | −0.9 |

  The bad outcomes remain (036 seed 1 18.63M). Structure of 12 default g14 runs: 7 routes / 224 car-days /
  fees 14,147,040 in 10 runs (km 2.1–2.4M, one 3.3M), 8 routes in two runs (fees 15.2M, 16.9M).
- **Verdict:** failed (single seeds are not reproducible in time-limited runs; over 10 seeds no effect).
- **Lessons:** g14/g19 ("grouped") are bimodal: ~30% of the runs end 6–13% worse, either with one route too
  many or with a bad assignment (+1M km). The basin is decided in the first ~3 s (trajectories). One
  targeted move does not fix it: a variance problem, not a missing move (→ 037 restarts).
