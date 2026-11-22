# 154 – 32-bit route state (judge probe)

- **Parent:** 066 (judge speed probe), 067 (matrix locality), 135 (no hot spot left)
- **Date:** 2026-11-22

## Idea

The per-stop and per-slot arrays of a route that every slot evaluation reads (service start, departure, load
after, prefix / suffix max load, the time maps preA/preB/sufA/sufB, departure load, day distance, return time,
no-wait duration) are 64-bit. All their values fit in 32 bits (times ≤ 2 days, loads ≤ C, day distances ≤ 2,100
km); the time-map sentinel NEG is stored as −2²⁹ (every consumer only takes a max with a real time). This
shrinks the route state the insertion evaluation streams through by about 40%. Day lateness stays 64-bit.

## Why

066: the judge runs at 0.71× / 0.58× / 0.44× the local speed on t04 / t06 / t24. t04 is mostly startup, t06 fits
in cache, so the judge's CPU is about 0.58× and memory costs up to another ~1.3× on the biggest tests. After 067
(matrix locality) the route state is the largest data the hot loop touches that was never made smaller. Local
timing cannot show it (the M5's caches hide it), so it is measured with two fixed-iteration probes on the judge.

## Expected effect

0–15% less judge time on tests 16–25 (more iterations ≈ −0.1 to −0.4% cost there).

## Implementation notes

Decision-identical (fixed-work outputs byte-identical on t06, t12, t18, t24, u20a, u17a, x19a, g22, r25). Local
time with `FIXED_ITERS` 8000: t24 1.55 / 1.57 s, u20a 1.67 / 1.64, g22 1.76 / 1.73 (new / old): neutral.
Probes: `FIXED_ITERS` 8000 on the new and on the old code, submitted one after the other.

## Evaluation

- **Commit:** `d8b8099` (code), probes `bc0ce8d` (new) and `2bf5fad` (old), both `FIXED_ITERS` 8000, submitted
  2 minutes apart. Local run of the normal build (`05a94c5`): all feasible, t24 G/X 1.025, t12 0.962.
- **Judge probes:** identical cost on all 26 tests (decision-identical on the judge too). Time new / old: 0.979
  (geometric mean of tests 6–25), 0.978 on tests 11–25, faster on 20 of 20 (0.952 – 0.999). Probe score 91.7 both.
- **Verdict: partial (adopted).** A real but small speedup: ~2% more iterations on the judge ≈ −0.02% cost,
  ~+0.01–0.02 points, no risk (decision-identical).
- **Lesson:** the route state is not what makes the judge slow. Since t06 fits in cache and already runs at 0.58×,
  the judge's gap is mostly CPU speed, and the further step to 0.44× on t24 is not the route arrays. The memory
  direction (067, 154) is exhausted; no 1.3× is available from data layout.
- **Judge** (normal search, submitted as `05a94c5` = same source as `d8b8099`): **94.88**, our best draw so far.
