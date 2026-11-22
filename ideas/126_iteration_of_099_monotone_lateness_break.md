# 126 – Stop the position scan on c's own lateness

- **Parent:** 099
- **Date:** 2026-11-22

## Idea

`bestInsertImpl` scans every position of the route. On each day of c, the departure time of c's predecessor
never decreases along the day, and a later τ only delays it. So c's service start at any later position is
at least that departure plus `minIn[c]`, the fastest travel time into c from any node. That gives c's own
lateness a lower bound that is non-decreasing in the position. Added to the day lower bounds (`sumLB`), it
bounds the cost increase at this and every later position. `lim` never grows, so once the bound reaches
`lim` the scan stops.

The bound does not use the triangle inequality, so it is exact even if the data violates it.

## Why

10× compute is worth 1.8–2.4% on the many-window proxies (r20, r22), our weakest tests against the field
(20, 22). On many-window instances the routes run from early morning to the evening, while windows are 1–5 h
long: most positions lie after b_c.

## Expected effect

Decision-identical; faster on many-window instances, unchanged elsewhere.

## Implementation notes

`lateK[k]` per day of c and their sum are updated only for the days whose slot advances (the loop already
visits them), so the check is O(1) per position. A version that recomputed the sum over all days at each
position was ×0.84–1.00 (slower). `POS_BREAK` 0 restores the old scan.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `b159fdb` (log run 126: local real tests 4.7674).
- **Results:**
  - Identity: `FIXED_ITERS` 15000, t04–t24 seeds 1–3, r20 / r22 / r21 / r25 / y19c seed 1: 20 / 20 identical.
  - Skipped positions (3000 iterations): r22 43% (8.6M of 19.8M), y19c 10%, t24 8%, r17 12%, r21 12%.
  - User time for 3000 iterations, without / with the break:

    | Instance | Without | With | Speedup |
    |---|---:|---:|---:|
    | r20 | 0.79 s | 0.69 s | ×1.15 |
    | r22 | 1.19 s | 1.09 s | ×1.09 |
    | t06, t18, r16, r17 | | | ×1.01–1.02 |
    | t24, y19c, r21, r25 | | | ×0.99–1.01 |

- **Verdict:** worked (small, exact). Judge 93.57 (one draw; test 22 G/X 0.948, test 20 0.944, test 19 0.940).
- **Lessons:** the skipped positions were mostly pruned after one day anyway, so 43% fewer positions give only
  9%. Only an O(1) check pays.
