# 026 – Use all cores (probe first)

- **Parent:** 022
- **Date:** 2026-11-20

## Idea

Run T = min(4, hardware_concurrency()) R&R workers in parallel threads if the judge measures wall-clock time.
Before any solver work: a **probe submission** that only tells how the judge measures time.

1. **Probe** (asked to the user before submitting): the current code (`2b6bb46`) plus one `std::thread` that
   busy-spins from the start of `main` until the solver has finished (then it is joined, then the output is
   written). Thread creation is in `try { … } catch (const std::system_error &)`; on failure the solver runs
   alone as before.
   - same scores, no time-outs → the judge measures **wall-clock** time and gives us ≥ 2 cores: go to step 2;
   - time-outs (≈ 19.9 s reported) or zeros → it sums the CPU time of all threads: idea A is dead;
   - no time-outs but clearly lower scores on the big tests (11–25) → wall-clock, but both threads share
     one core: A is dead as well (a single submission is noisy; read only the mean over tests 11–25);
   - runtime errors → `std::thread` does not work in the judge's static build (glibc < 2.34 crashes with
     `-static` instead of throwing): A would need a workaround or is dead.
   Right after the probe the last validated version is resubmitted (the last submission is the one re-run on
   the hidden set).
2. **Parallel R&R** (only if the probe shows wall-clock with ≥ 2 cores):
   - T = min(4, hardware_concurrency()) (0 or 1 → serial). Each worker has its own current solution, RNG
     (seeded from the main RNG), SA temperature schedule and scratch buffers. All global mutable search state
     (`cur`, `routeOf`, `touchedIdx`, `touchedBak`, `isTouched`, `sizeBefore`, `candMark`, the function-local
     `static` buffers of `bestInsertImpl`, `insertCustomer`, `rebuild`, `reinsert`) moves into a per-worker
     struct; the matrices, `nbr`, `daysOf`, `E`, `F`, etc. stay shared and read-only.
   - All workers start from the best start of the construction phase (serial, unchanged).
   - Every ~0.5–1 s (scaled time) the workers meet at a barrier: the global best (feasible, lowest cost) is
     published; half of the workers (the ones with the worst current cost, never the owner of the global best)
     adopt it as their current solution, the other half keep theirs (diversity).
   - Stop at wall time 9.95 s **and** when the process CPU time (`clock()` / `getrusage`) reaches
     T · 9.95 s · 0.98 as a safety net.
   - `FIXED_ITERS` and the `CHECK_*` builds stay serial (T = 1), so the `cmp` exactness tests keep working.
     With T = 1 the decisions must equal the current code (decision-identical refactor first, as its own step).
3. **Side check** (independent of the probe): `#pragma GCC optimize("O3")` at the top of the file (the judge
   compiles with `-O2`). Verify `cmp` identity of the `FIXED_ITERS` stdout and measure the speed of
   fixed-iteration runs. Never `target("avx2")` (an illegal instruction would crash on the judge).

## Why

Step 0 (025) measures how much compute buys per type. The judge's big tests run at about ¼ of our local
speed (012), and halving the time costs 2–5% on the big generated types (017): 4 workers would be worth
roughly the ¼× → 1× step, about +2–3 judge points, more than any loop change of the last day. Whether the
judge allows it is unknown: CMS often counts CPU time over all threads, hence the probe.

## Expected effect

Probe: unknown (that is its purpose). Parallel R&R (if allowed): at `SLOW=4` with 4 real threads, the big types
cost about what `SLOW=1` costs serially (025 table), i.e. −2–5% on t24/g20–g23.

## Implementation notes

- Probe: `#include <thread>`, `<atomic>`, `<system_error>`; a global `atomic<bool> spinStop`; in `main`, before
  `readInput()`, start `thread([] { volatile unsigned long long x = 0; while (!spinStop.load(memory_order_relaxed)) x++; })`
  inside `try`; after `solve()` and the final checks, set `spinStop`, `join()`, then write the output. In every
  build (not only `EVAL`), so that the local logged run is of the same code; `run_all.sh` times stay < 10 s
  locally (the M5 has spare cores).
- The probe code is committed, logged with `tools/run_all.sh 026p`, submitted (after the user's OK), then
  reverted, logged again and resubmitted.
- Step 2 details are written as an iteration of this idea once the probe has been answered.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `02bf492` (branch `probe-026`, logged in `0f401f6`); never submitted.
- **Results:** not submitted: the probe could not distinguish "threads forbidden" (the `system_error` is
  swallowed) from "wall-clock with ≥ 2 cores". Replaced by the visible probe 030.
- **Verdict:** failed (superseded by 030, which showed that the judge gives one core: parallel R&R is dead).
- **Lessons:** a probe must make every outcome observable; a silent fallback hides the answer.
