# 051 – Repeated fleet-minimisation attempts

- **Parent:** 050 (code of `8f09f60`)
- **Date:** 2026-11-21

## Idea

050 forces one route out once, at 40% of the search. With it, g19 ends with 10 routes in 4 of 12 runs (better
than any earlier result), which suggests further removals pay. Try three attempts, at 30%, 50% and 70% of the
search, each with the 1.5 s trial rollback (a new attempt only after the previous trial ended).

## Why

- 050's g19 runs: routes 10 ×4, 11 ×7, 12 ×1 (seeds 1–12); smoke test seeds 3/4 with three attempts: 10 routes,
  28.00M / 28.15M (050: 28.75M / 29.19M).

## Expected effect

g19/g14 a further −0.5 to −1%; others neutral (undone trials cost ≤ 1.5 s each).

## Implementation notes

- Macros `FM_STEP` (default 1.0 = one attempt, as 050) and `FM_LAST` (0.75); the variant is `FM_AT=0.3
  FM_STEP=0.2`.
- Screening per CONCEPT rule 7: seeds 611–620 on g19, g14, g22, g20, t24, t18, g23, paired vs 050.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (uncommitted macro, discarded; the notes above are complete).
- **Results:** 10 seeds, full speed, paired vs 050 (change ± se, t, iteration ratio):

| Test | Change | t | Iterations |
|------|------:|------:|------:|
| g14 | −0.26 ± 0.48% | −0.5 | ×0.94 |
| g19 | −0.63 ± 0.42% | −1.5 | ×0.98 |
| g20 | +0.09 ± 0.27% | +0.3 | ×0.99 |
| g22 | −0.17 ± 0.19% | −0.9 | ×1.00 |
| g23 | +0.36 ± 0.31% | +1.2 | ×0.97 |
| t18 | +0.16 ± 0.38% | +0.4 | ×0.99 |
| t24 | −0.46 ± 0.24% | −2.0 | ×0.99 |
| pooled | −0.13 ± 0.13% | −1.0 | |

- **Verdict:** failed (no significant pooled gain; not adopted).
- **Lessons:** the first forced removal takes most of the gain; later attempts are mostly undone (9 → fewer
  routes is too many) or act as random kicks. A smarter trigger (e.g. only when the last attempt was kept)
  might be worth a later test, but the effect is small.
