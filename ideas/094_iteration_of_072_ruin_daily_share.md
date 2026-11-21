# 094 – Ruin probability by visit frequency

- **Parent:** 072
- **Date:** 2026-11-21

## Idea

The ruin takes a customer visited on more than half of the days only with probability `DAILY_P`, and every other
customer only with probability `SPARSE_P`. A rejected candidate is skipped; the operators continue with the next
candidate where they can.

## Why

Daily customers are expensive to reinsert. A ruin that always skips them cuts the time of a fixed iteration
count by 51% on t24 (79% of its visits are daily), 19% on r19 and 7% on r22. Cheaper ruins mean more iterations
per second. The opposite direction tests whether the daily customers, which set the route structure, need to
move more often.

## Expected effect

More iterations on the frequent types, at a small loss in move quality.

## Implementation notes

A check in the ruin's `take`. One extra `urand()` per candidate, so the random stream changes.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Results:** realistic suite, seeds 16–25, vs `rc093`:

  | variant | pooled | t | notable tests |
  |---|---|---|---|
  | `DAILY_P` 0.5 | +1.25% | +5.3 | r19 +4.4%, t24 +2.0% |
  | `DAILY_P` 0.25 | +2.54% | +12.7 | t24 +6.8%, r22 +4.6% |
  | `SPARSE_P` 0.7 | +0.35% | +2.8 | — |
  | `SPARSE_P` 0.4 | +0.83% | +6.5 | t18 +2.4% |

- **Verdict:** failed.
- **Lessons:**
  - The daily customers have to move as often as the others; they carry the route structure.
  - Skipping candidates also breaks the string ruins, so neither direction pays.
