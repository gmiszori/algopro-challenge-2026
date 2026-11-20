# 040 – Car-day ruin: empty a route on one day

- **Parent:** 039 (code of `beef384`)
- **Date:** 2026-11-21

## Idea

A new ruin operator aimed at the unit that costs the most, the car-day. With probability `CARDAY_P` the ruin
picks a running car-day (route r, day q) and removes **all customers of r that are active on day q** (their
whole membership in r, so their other days change too). The recreate is unchanged. If they all find room in
routes that already run on day q, route r no longer runs on day q: one fee (S ≈ 44–100k) saved, minus the
detours.

Choice of the car-day: tournament of two. Each candidate = a random non-empty route and a random day on which
it runs; the one with fewer stops on its day wins (light car-days are the cheapest to empty and the most
wasteful to keep).

## Why

- 039: the price of consistency is almost entirely car-days: our routes run on every day (t12 7 cars each
  day, the per-day solutions 4–7); light car-days (≤ 3 stops) pay a full fee: t12 26 (~1.4M ≈ 5% of X),
  t06 18, t24 12.
- None of today's ruins targets a car-day: related and string ruins are geographic, random is random, whole
  route removes all days. The customers of one car-day are spread over the route, so a geographic ruin
  almost never removes all of them together; the SA cannot see the fee saving until the last one is gone.
- 038: the classical moves find nothing; the missing structure is the day dimension of the routes.

## Expected effect

Fewer car-days on t12, t06, t18 (rare / mixed visits): −1 to −4% cost. t24 (frequent visits, 350 customers
active every day) neutral or small gain. Guard: t24, g20, g22 not worse (|t| < 2).

## Implementation notes

- Macro `CARDAY_P` (default 0 = off, decision-identical: the extra random draw only when `CARDAY_P > 0`;
  test 0.1 and 0.2). In `ruin()`, first: `if (CARDAY_P > 0 && urand() < CARDAY_P)`: two candidates; each:
  random route index (skip empty routes, up to 20 tries), random day with `dayLen(cur[ri], q) > 0` (up to 50
  tries); the one with the smaller `dayLen` wins; remove every customer of `day(cur[ri], q)`; return. Fall
  through to the normal ruin if no candidate was found.
- Count the car-day ruins tried / accepted (stderr).
- Smoke test: t12 and t06 seed 1, 10 s: car-days (checker's last field) and cost vs `CARDAY_P=0`. Then
  screening: 10 seeds, t12, t06, t18, g19, t24, g22.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none: smoke-test code only, discarded uncommitted (the implementation notes above are complete;
  default 0 was decision-identical, 18/18 `cmp`; `CHECK_FAST` + `CHECK_REBUILD` with 0.2: no abort on t12).
- **Results:** smoke test, seed 1, 10 s (checker: feasible, X, car-days):

| Test | `CARDAY_P` 0 | 0.1 | 0.2 |
|------|------:|------:|------:|
| t12 | 25,724,944 / 190 | 25,292,858 / 190 | 25,734,102 / 190 |
| t06 | 34,284,383 / 182 | 34,418,467 / 208 | 34,395,333 / 208 |

  9–22k car-day ruins per run.
- **Verdict:** failed (no car-day is ever emptied for good: t12 stays at exactly 190).
- **Lessons:** the light car-days are not removable one at a time: on t12 they are the far rural customers on
  dedicated routes, and the per-day solutions serve those as tails of urban trips (039, t12 day 18), a shape a
  single-car-day move cannot create. Also: t06 reaches 182 car-days (the per-day level) at nearly the same
  cost as with 208: on t06 car-days are traded against km.
