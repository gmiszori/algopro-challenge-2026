# 204 – Day order of the call bound

- **Parent:** 179 (order as in 129)
- **Date:** 2026-11-25

## Idea

`callExcluded` goes through the days of c in a fixed order. Start with the day that excluded c last time (per customer).

## Why

`bestInsertImpl` is 65–76% of the time; an excluded call needs 1.5–3.5 days on average.

## Expected effect

Exact. Worth a solver version only with at least 5% fewer slot evaluations (187: smaller speed-ups cannot be resolved on the judge).

## Implementation notes

Diagnosis only (`build/x189/mk203.py`, not committed). This file was written after the count; the 5–8% threshold is older (187).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none.
- **Count** (`FIXED_ITERS` 6000, seed 1, all slot evaluations, new / old): s24a −0.20%, u17a −0.06%, s13b −0.16%, r16 −0.22%, r22 −0.19%, q18a −0.17%, q12a −0.07%. The outputs are identical on 7 of 7.
- **Where the slots are evaluated:** excluded calls 8–34%, the bound in surviving calls 8–21%, the position loop 47–85%.
- **Verdict:** failed (at most 0.22%).
- **Lessons:** the fixed day order is close enough; the carried minima were already tried in 186 / 187 (no gain on the judge).
