# 093 – Cap the fleet during the fleet-minimisation trial

- **Parent:** 050 (and 062)
- **Date:** 2026-11-21

## Idea

050 removes the smallest route at `FM_AT` and then runs a trial of `FM_TRIAL` seconds. If the trial finds no new
best, it rolls back. During the trial the route cap stays at K, so the search can reopen a route right away. The
trial then mostly tests the old fleet size again, not the reduced one.

The fix sets `routeCap` to the live route count after a successful removal. Three variants:

| `FM_CAP` | when the cap is lifted |
|---|---|
| 1 | never, for the rest of the search |
| 1 with `FM_CAP_END` | from that search fraction |
| 2 | at the end of the trial |

`FM_CHAIN_END` is a further option. After a kept trial, while the search fraction is below it, another removal
is tried at once.

## Why

The traces of r17 showed that the reduced fleet never survives into the trial. Every trial reopened a route
(trace `routes 15` right after `15 -> 14 routes: done`). The fleet basin is still the gap on test 19 (G/X
0.91–0.95 against 0.99 for the best team).

## Expected effect

More low-fleet outcomes on the grouped and urban types: −0.5 to −1.5% there.

## Implementation notes

All flags default to off except `FM_CAP` (2 after the evaluation). When the trial is undone, the cap goes back to
K.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `a95225a` (`FM_CAP` 2 default; `FM_CHAIN_END` and `FM_CAP_END` off). Judge submission
  `results/judge/a95225a.txt`.
- **Results:** fixed-work at judge level, vs `rc087` (change% < 0 is better).
  - `FM_CHAIN_END` 0.8 alone: +0.03% (the second removal is almost always undone).
  - Realistic suite (`-2`), seeds 16–25:

    | variant | pooled | t | r17 | t24 |
    |---|---|---|---|---|
    | `FM_CAP` 1 | −0.13% | −2.3 | −1.20% | +0.26% |
    | `FM_CAP` 2 | −0.16% | −3.1 | −1.19% | +0.21% |
    | `FM_CAP` 1, `FM_CAP_END` 0.8 | −0.14% | — | — | — |

  - `FM_CAP` 2 on fresh seeds:

    | suite, seeds | pooled | t | notable tests |
    |---|---|---|---|
    | realistic, 26–35 | −0.06% | −1.4 | r14 −0.19%, r17 −0.34%, r19 −0.17%, t24 +0.08% |
    | old, 16–23 | +0.04% | — | g19 −0.68%, g11 +0.51%, t24 +0.27% |
    | old, 24–31 | −0.19% | −2.2 | g19 −1.57% (t −6.2), g17 −0.78%, g22 +0.28%, t24 +0.12% |

  - Weak spot, t24: a capped trial can keep a reduced fleet that beat the pre-trial best but ends worse than
    the uncapped search would have (seed 18: 26 routes, 213.6M against 212.1M).
  - Judge, one draw: **93.25**. Test 19 G/X 0.9695, against 0.908 / 0.954 / 0.940 in the last full draws. 20:
    0.9587, 21: 0.9580, 25: 0.9654.
- **Verdict:** worked (mean of the four screens −0.09%; large on the grouped type, t24 slightly worse).
- **Lessons:** an attempt at a smaller fleet has to be protected from the search's own repair (reopening a route
  is always the cheapest repair).
  064 tested the same cap, but only as a t24 smoke test (2 seeds), the one type where 093 is also slightly
  worse.
