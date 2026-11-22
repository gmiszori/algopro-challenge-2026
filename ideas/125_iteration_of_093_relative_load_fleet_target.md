# 125 – Fleet minimisation removes the most underloaded route of its class

- **Parent:** 093
- **Date:** 2026-11-22

## Idea

Fleet minimisation removes the smallest route. With K ≥ N it now removes the route with the fewest visits per
running day relative to the mean of its tariff class (rural = runs at the rural tariff on most days), if that
relative load is lower than the smallest route's by more than `FM_MARGIN` (0.05).

## Why

New grouped instances (`gen6/y19a`–`f`, `z19g`–`l`: urban share 0.15–0.5, daily share 0.2–0.45) show a large
gap on the grouped type. Our seeds spread by 1–2.7%, 10× compute gains 1.2–4%, and the best run is 3–6% below
our mean (the other teams are ~3% better on test 19). On y19e the best solution has 8 rural routes and typical
ones 9; each rural route runs every day at 100k. Fleet minimisation removes the smallest route, there an urban
route (36 customers) packed into the 8–11 window. Its repair leaves 60–65M of lateness, and the 1.5 s trial
is undone. An underloaded rural route can be removed instead.

## Expected effect

More kept fleet-minimisation trials on the grouped type, no change elsewhere.

## Implementation notes

In `fleetMin`; `FM_REL` 0 restores the release (v191 seed 19 = 30,479,266). Not used with K < N (t18 +0.14%,
r21 +0.18% there). Variants tried (patch `idea125_experiments.diff` in the scratchpad):
1. Smallest rural route.
2. Smallest, then rural if undone.
3. Rural, then smallest if undone.
4. Relative load (kept).
5. Relative load, then smallest if undone.
6. Repair both and keep the relative one unless 1.5× worse.
7. Relative working time.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `2032258` (log run 125: local real tests 4.7573; t18 G/X 1.0014, t24 0.9968).
- **Results:** fixed-work, pooled against rc114 (negative = better):

  | Variant | y19a–f (seeds 16–23) | Test-19 set | Village set | Realistic suite |
  |---|---:|---:|---:|---:|
  | 1 rural only | −0.63% (y19d +2.5%) | +0.10% (x19a +0.8%) | −0.05% | +0.07% (t 2.9) |
  | 2 smallest, rural | −0.56% | +0.07% | | +0.04% (r14 +0.5%) |
  | 3 rural, smallest | −0.76% | +0.21% (t 2.3) | | +0.13% (t 4.1) |
  | 4 relative load | −0.87% (t −3.0) | +0.03% | −0.22% (t −2.9) | +0.01% |
  | 6 both repairs | −0.65% | +0.09% | −0.19% | +0.05% |
  | 7 working time | −0.86% (y19d +2.8%) | | | |
  | 4 + margin 0.05 | −0.85% (t −2.8) | +0.02% | −0.19% (t −2.6) | +0.02% |
  | 4 + margin 0.05, K ≥ N (kept) | | | −0.19% (t −2.6) | −0.01% |

  - Fresh instances z19g–l, seeds 24–31: relative load −0.32% (t −2.2), with margin −0.28% (t −1.9; z19g
    −1.4%, z19j +0.4%).
  - y19e −2.8%, y19f −1.6%, y19b −1.0%, w19 −0.9%. y19d stays +1.2% (its rural routes are full; the rule picks
    a rural route whose repair costs 140–175M against 49–54M).
- **Verdict:** worked (small). Judge 93.90 (one draw; test 19 G/X 0.956, test 14 1.0007, test 24 1.0113).
- **Lessons:**
  - On the grouped type the fleet is set by the rural route count, and the target of the single fleet
    minimisation attempt decides it.
  - Load relative to the class is a better signal than size. Neither fixed target is right everywhere, and
    trying both costs too much time.
