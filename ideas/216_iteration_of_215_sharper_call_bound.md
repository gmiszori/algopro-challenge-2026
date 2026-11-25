# 216 – Margin and sharper bound for the losing calls

- **Parent:** 215 (bound of the whole call: 179)
- **Date:** 2026-11-25

## Idea

After 215 the call bound excludes 60–72% of the calls with a bound; about 80% of the remaining scans lose. Two ways to exclude more:
(a) a margin: exclude also if the lower bound reaches bound − m · (bound − sumLB) (heuristic); (b) exact: the bound of a slot also
contains the lateness that the delay causes at the next 1 or 3 stops.

## Why

The losing scans take 10–29% of the time.

## Expected effect

(a) some percent of time for few lost wins; (b) byte-identical, less time.

## Implementation notes

Diagnosis copies in build/x189 (`marg.py`, `sharp.py`), not in `src/`. Dropped at once if (a) loses more wins than it saves scans or
(b) is not faster than 0.99 (8 instances).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none. The measurements were made before this file was written.
- **(a)** m 0.05 / 0.1 / 0.2 / 0.3 (r16, r22, r25, s24b, 6000 iterations): the margin excludes 1.9–3.1 / 3.9–6.1 / 8–12.5 / 12.6–19.3% of the
  remaining scans and loses 0.4–1.3 / 1.2–3.0 / 3.0–8.4 / 5.1–14.0% of the wins of these routes. 10% margin = about 1% time.
- **(b)** identical outputs, time x1.011 (1 stop), x1.022 (3 stops) on 8 instances: slower.
- **Verdict:** failed.
- **Lessons:** as in 145, 168 and 171: the pairs that the bound cannot exclude are real competitors.
