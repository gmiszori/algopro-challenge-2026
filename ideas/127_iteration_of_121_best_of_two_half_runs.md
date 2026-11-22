# 127 – Best of two half-length runs on the grouped type

- **Parent:** 121
- **Date:** 2026-11-22

## Idea

Run two independent searches of half the time each and output the better one.

## Why

On the grouped type the seed spread is 1.4–2.6% (y19). The cost traces are nearly flat after half the time
(y19c: frac 0.5 → 1.0 gains 0.8–1.3%), and the final basin is set by the route-count events at 0.25–0.45. A
warm start from a bad solution (y19c 33.81M) ends at 31.6–33.5M, the same spread as fresh runs: the start does
not decide the basin.

## Expected effect

Best-of-2 at half time below the single full run on y19a–f.

## Implementation notes

Emulated with fixed-work runs at half the work (`WORK_RATE` / 2), seeds 1–16 paired (s, s + 8).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (emulation only).
- **Results:** against the full run (mean of 16 seeds):

  | Instance | Full sd | Half run | Best of 2 half | Best of 2 full |
  |---|---:|---:|---:|---:|
  | y19a | 1.4% | +2.23% | +0.90% | −0.94% |
  | y19b | 1.4% | +1.65% | −0.09% | −0.80% |
  | y19c | 2.6% | +0.36% | −1.10% | −1.58% |
  | y19d | 1.5% | +1.53% | +0.96% | −1.00% |
  | y19e | 1.9% | +1.21% | +0.34% | −1.09% |
  | y19f | 1.7% | +1.92% | +0.05% | −1.10% |

  Pooled best of 2 half: +0.18%.
- **Verdict:** failed.
- **Lessons:** the second half is not wasted even where the trace looks flat: half the time costs 1.5%, and
  that eats the whole best-of-two gain.
