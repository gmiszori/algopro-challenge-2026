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

_Filled in after implementation. This is the only section that may be edited later._
