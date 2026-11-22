# 147 – Core/flex start on t12 (diagnostic)

- **Parent:** 146 (t12 consistency diagnostic), 041 (assembled start)
- **Date:** 2026-11-22

## Idea

On t12 the 106 customers visited on ≥ 2 days carry about 75% of the visits; 361 are visited once. Build
**core** routes from the frequent customers only (sub-instance solved by our solver), then insert the
once-visited customers by cheapest insertion (opening **flex** routes where cheaper) and continue with R&R.
Flex routes would run only on busy days, which consistency allows for once-visited customers.

## Why

Our routes are geographic slices that each run every day (039); the core/flex structure is a different
basin that the R&R cannot reach by small moves.

## Expected effect

Fewer car-days on t12-like instances (039: days solved alone need 18% fewer).

## Implementation notes

Debug-only partial warm start (`INIT_PARTIAL`, `construct` with `keep`), the sub-instance and remap scripts in
`build/x147/` (not committed).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none (diagnostic code reverted).
- **Core sub-instance:** 106 customers, 6 routes, 21.59M.
- **Full start:** 8 routes, 26.69M.
- **After R&R** (1×, seeds 100–111, paired with normal runs): −0.21% (se 0.22), final 25.26–25.51M, the
  usual basin.
- **Structure of the result:** practically identical to the normal solution (190 car-days, 55 rural / 135
  urban with the same fees, every route on all 27 days with 11–24 frequent customers each). The R&R dissolves
  the core/flex structure completely.
- **Verdict:** failed.
- **Lessons:** t12 has a very strong attractor; even the frequent customers alone cost 21.6M in 6 daily
  routes. Start structures do not survive the R&R (as in 041, 111, 113).
