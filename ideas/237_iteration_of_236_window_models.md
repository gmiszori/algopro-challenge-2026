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

- **Commit:**
- **Results:**
- **Verdict:**
- **Lessons:**
