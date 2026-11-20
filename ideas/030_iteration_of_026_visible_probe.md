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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
