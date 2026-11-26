# 237 – Reproduce the test 22 slope: window models

- **Parent:** 236
- **Date:** 2026-11-26

## Idea

236 found no k22 variant with test 22's compute slope (+3.4% at a quarter of the search, judge, 235); geometry and visit load were
tried. The window model is the remaining suspect: our "many" windows (start 6:00–15:00, 1–5.5 h wide, half-hour steps, 171 distinct)
leave the urban routes waiting half of the day. Three new window models in `tools/gen.py` (existing modes unchanged):

- `unique`: the same ranges as `many`, but minute-level, so every customer has its own window ("sok egyedi időablak");
- `morning`: starts 7:00–12:00, 2–6 h wide;
- `nested`: starts 7:30–9:30, 2–4 h wide (close to the real tests' 8–11 / 8–14, but every window its own).

Each with the k22 visit load (`daily` 0.12) and with t24's (`daily` 0.28): six variants, the rest as `v0` of 236 (N 1330, Q 40,
urban 0.9, real visit model, normal urban radius), generator seeds 32371 and 32372, solver seeds 2371–2373 (6 pairs per variant).

## Why

t24, the only steep local test, has little waiting (19% of the route duration) and full routes; our k22 analog waits 50%. Denser
windows make routes fuller and the search harder. `unique` checks that the granularity alone does not matter (no solver structure
depends on the number of distinct windows).

## Expected effect

`morning` or `nested` with the higher load at least +2.5%; `unique` like `v0` of 236 (+1.1%). Rule, fixed in advance, as in 236: a
variant reproduces test 22 if its mean slope is at least +2.5% and at least 1.6× the mean slope of `unique` with `daily` 0.12 (the
reference of this run); the steepest such variant becomes the test bed. If none does, the window model is not the cause either.

## Implementation notes

`tools/gen.py --windows unique|morning|nested`; binaries of 235 (`build/x235/base`, `q`), `tools/fw_run.sh` with the calibration line
`k22a`. Instances in `gen237/` (gitignored).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `6d44903` (generator modes); binaries of 235; instances `gen237/` (gitignored, regenerate with the options above).
- **Results:** fixed work at judge level, quarter against full search, 2 instances × 3 seeds per variant, no invalid output:

  | Variant | Slope | se | Pairs |
  |---|--:|--:|---|
  | `unique`, daily 0.12 (reference) | +1.04% | 0.35 | +2.26 −0.25 +0.60 +1.06 +0.99 +1.59 |
  | `unique`, daily 0.28 | +2.45% | 1.04 | +1.23 +1.01 +7.60 +1.41 +1.66 +1.79 |
  | `morning`, 0.12 | +0.83% | 0.41 | |
  | `morning`, 0.28 | +1.12% | 0.42 | |
  | `nested`, 0.12 | +2.10% | 1.59 | +5.47 −1.56 +6.99 −2.35 +3.94 +0.11 |
  | **`nested`, 0.28** | **+3.09%** | 0.66 | +4.41 +4.03 +4.58 +0.41 +3.11 +1.99 |

  Base solutions (seed 2371, instance 1): `nested` 0.28 has 28 routes, 23.2 stops per urban car-day, route duration 0.76 M (deadline-
  bound, not time-bound), almost no distance beyond the allowance; `unique` 0.12 16 routes, 29.2 stops, 0.92 M, distance-bound.
- **Verdict:** reproduced: `nested` with daily 0.28 passes the rule (+3.09% ≥ 2.5% and ≥ 1.6 × 1.04%). Test bed: `gen237/nestedH_1`,
  `nestedH_2`. `unique` alone behaves like `v0` of 236 (the granularity does not matter).
- **Lessons:** the hungry regime is a high visit load (about 40% of the customers per day) with early, narrow deadlines: many routes
  limited by their deadlines rather than by M or the distance allowance. All earlier parameter and operator screens ran on suites
  without such an instance (the slope of our analogs was 1.1–1.5%), so their plateau need not hold here.
