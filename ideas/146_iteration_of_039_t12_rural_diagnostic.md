# 146 – t12: where the price of consistency sits (diagnostic)

- **Parent:** 039 (price of consistency), 144 (diagnostics)
- **Date:** 2026-11-22

## Idea

Direction B of 144: find the structure behind the car-day gap on a real instance with a known G. t12 (G/X
0.964, 3.7% above G; more compute does not help, 025) is the test bed. Steps:

1. split t12 into its 27 days, solve each alone, compare with our solution by tariff class
   (`tools/breakdown.py`);
2. fleet minimisation off on the K-limited instances (we use 8 of K = 11 routes on t12);
3. hybrid start: our solution with the once-visited rural (or all once-visited) customers removed and served
   by new routes that replay the per-day solutions' groups day by day (for a once-visited customer the
   consistency costs nothing), then R&R from it (`build/x145/hybrid.py`, warm start `INIT`).

## Why

If the hybrid is cheaper, the structure exists and our search does not find it: that names the move to build.

## Expected effect

None (diagnostic).

## Implementation notes

`build/x145/` (not in git): day instances (`tools/split_days.py`), `hybrid.py`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (no solver change); base = release candidate `642145f` (debug build), fixed work.
- **Per-day solutions vs ours** (t12, seed 100):

  | | Ours | Days alone |
  |---|---:|---:|
  | Rural-tariff car-days | 55 | 44 |
  | Rural km | 34.1k | 27.7k |
  | Rural cost | 14.77M | 11.98M |
  | Urban car-days | 135 | 111 |
  | Urban km | 18.4k | 22.0k |
  | Urban cost | 10.39M | 11.72M |
  | **Total** | **25.31M** | **23.75M** |

  The per-day solutions carry 34 rural stops on mixed (urban-tariff) routes, so the per-tariff split shifts
  cost between the classes.
- **Fleet minimisation off** (`FM_AT` 0, 12 seeds):

  | Instance | Change |
  |---|---:|
  | t12 | −0.01% |
  | t18 | +0.06% |
  | r21 | −0.20% (se 0.25) |
  | m21a | −0.29% (se 0.14) |

  The unused routes are not the cause.
- **Hybrid start:**

  | Start | Routes | Start cost | After R&R (1×, seed 7) |
  |---|---:|---:|---:|
  | Once-visited rural (48 customers) | 10 | 30.10M | 25.31M |
  | All once-visited (361) | 13 > K | 35.47M | 25.26M |
  | Control (own solution) | 8 | 25.31M | 25.31M |

- **Verdict:** failed (diagnostic). Replaying the per-day groups as separate routes costs far more (the
  groups ride with other customers in the per-day solutions; alone they add about 3 car-days per day). R&R
  falls back to the usual basin.
- **Lessons:** the per-tariff gap is not a transferable structure. The car-day gap of 039 needs a different
  sharing of routes, not separate routes for the once-visited customers.
