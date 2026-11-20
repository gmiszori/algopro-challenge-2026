# 030 – Thread probe that reports through the judge's time column

- **Parent:** 026
- **Date:** 2026-11-20

## Idea

The 026 probe swallows a failed thread start (`catch (system_error)` → the solver runs alone), so "threads
forbidden" and "wall-clock with ≥ 2 cores" both give normal scores. This probe makes every outcome visible:

- the spinning thread cannot start (`system_error`) → `return 3` before any output: **runtime error** on
  every test;
- it starts: the main thread busy-waits 0.3 s and measures its own CPU time (`CLOCK_THREAD_CPUTIME_ID`) against
  the wall time of that window; `shared = ratio < 0.75` (both threads on one core);
- the search end becomes `(shared ? 8.0 : 9.0) + 0.1 · min(hardware_concurrency(), 9)` seconds instead of
  9.95 s. The judge's time column then tells the core count and whether the spinner had its own core;
- the judge sums CPU time of all threads → about twice the time → **time-outs**.

| Judge shows | Meaning | Parallel workers |
|---|---|---|
| runtime error | no threads (limit or static glibc) | dead |
| time-outs | CPU time summed over threads | dead |
| times 8.x s | wall-clock, but one core | dead |
| times 9.x s, x = cores | wall-clock, separate cores | go (up to x workers) |

## Why

Parallel R&R workers would be worth about the ¼× → 1× (or 1× → 4×) compute step of 025: −2 to −4% cost on
the big types, roughly +1–2 judge points. Whether it is possible is a property of the judge only.

## Expected effect

One of the four rows above, the same on every test. Scores otherwise about as usual (the search ends 0.05–1.9 s
earlier).

## Implementation notes

- Globals `atomic<bool> spinStop`, `double searchEndRt = SEARCH_END`; `solve()` uses `searchEndRt` instead of
  `SEARCH_END`. In `main` before `readInput()`: start the spinner thread in `try`, on `system_error` return 3.
  Then the 0.3 s measurement window and the new `searchEndRt` (in every build, so the logged local run is of
  the same code). After `solve()`: `spinStop = true`, `join()`, then write the output.
- Submitted after the user's OK (given 2026-11-20); the user resubmits the best version manually before the
  round ends, so the probe is not followed by an automatic resubmission. Reverted in code afterwards.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `0765f5c` (logged as `030p`, local sum 4.7383, all feasible), reverted in `0275449`. Judge
  submission 2088004460467206695: **89.11** (`results/judge/0765f5c.txt`).
- **Results:** every test reports 8.190–8.198 s (earlier submissions: search end 9.95 s → 9.936–9.944 s, so
  the reported time ≈ search end − 0.01 s) → search end 8.2 = **shared core** (main-thread CPU/wall < 0.75)
  and `hardware_concurrency() = 2`. No runtime error (threads can start, also in the static build), no
  time-out. Locally: CPU/wall 1.00, 10 cores, end 9.90 s.

  Per-test cost vs the last regular submission (`2b6bb46`, 92.15): the small tests are identical (converged),
  the big ones lost with about half the compute for the solver: 16 +6.1%, 20 +3.5%, 22 +5.9%, 23 +3.7%,
  24 +4.9%, 15 +4.0% (12 −0.9%, 19 −1.0%: noise).
- **Verdict:** worked (as a probe): parallel workers are **dead**. A second busy thread takes half of our
  single core; whether the judge counts wall or summed CPU time does not matter then.
- **Lessons:**
  - The judge gives one core (2 logical CPUs visible, but a busy second thread halves the main thread).
  - Direct measurement of the compute sensitivity on the judge: about half the compute and 1.75 s less search
    cost 3.0 points (92.15 → 89.11), almost all on tests 11–25. Conversely, a 2× faster core loop should be
    worth roughly +2–3 points: speed is the main lever.
