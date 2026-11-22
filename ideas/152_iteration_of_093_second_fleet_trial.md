# 152 – A second fleet-minimisation attempt

- **Parent:** 093 (capped fleet trial), 050 (fleet minimisation with trial rollback)
- **Date:** 2026-11-22

## Idea

One more fleet-minimisation attempt (same removal, capped trial and rollback) at `FM_AT2` of the search (0.6 /
0.7 / 0.8), after the first one at 0.4.

## Why

On the urban many-window type the trial at 0.4 is almost always kept (the search still improves at 0.4), but
after the cap is lifted the search reopens the route in 3–4 of 5 seeds (r20, u20a, seeds 400–404). The 30×
runs gain mainly by keeping one route fewer (144). A later attempt, in a cooler search, has to beat a stronger
best and is kept only if the smaller fleet really pays.

## Expected effect

−0.1 to −0.3% on the urban many-window and grouped types.

## Implementation notes

`FM_AT2` (default 0 = off) reuses the 050 / 093 code path: it fires once when the first attempt is done and no
trial is running.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** code in the commit of ideas 151–153 (`FM_AT2`, `FM_KEEP2`), reverted in the next commit.
- **Stage 1** (suite and gen7 seeds 60–67, grouped seeds 60–63; t in brackets):

  | Variant | Suite | gen7 | Grouped |
  |---|---:|---:|---:|
  | `FM_AT2` 0.6 | +0.06% | +0.01% | −0.01% |
  | `FM_AT2` 0.7 | +0.02% | −0.03% | −0.00% |
  | `FM_AT2` 0.8 | +0.07% (+4.5) | +0.02% | +0.12% (+1.7) |
  | `FM_AT2` 0.6 + `FM_KEEP2` (cap kept after a kept trial) | +0.05% | +0.17% (+3.2) | −0.04% |
  | `FM_AT2` 0.7 + `FM_KEEP2` | +0.03% | +0.02% | +0.00% |
  | `FM_AT2` 0.8 + `FM_KEEP2` | +0.08% (+4.9) | +0.05% | +0.13% (+1.7) |

- **Verdict:** failed.
- **Lessons:** a late second attempt mostly ends in a rollback and loses its trial time; forcing the smaller fleet
  (cap kept) is worse still. At 1× compute the reopened route is the better solution, not a missed chance.
