# 228 – Day tightness by the deadline room, also beyond the free allowance

- **Parent:** 219
- **Date:** 2026-11-26

## Idea

219 multiplies the time price of the insertion key (055) by 0.5 + u, u = no-wait duration of the day with c / M, and only on days
within the free distance allowance. Two changes of the key only (cost, acceptance and output stay exact):

- **R1 (deadline room):** u = max(no-wait duration, M − mk) + added time, over M; mk = the day's smallest stop key = the largest
  delay at the route start that makes no stop late (`PS::key`). A day with little room before a deadline counts as tight even if it
  is short. Cached per day (`Day::mk`, reset in `setDayCost`, computed on first use).
- **R1B:** R1, and on days beyond the allowance the same price times `BEYOND_W` 0.5 (0 until now).

## Why

Relaxation diagnostic (2026-11-26, 10 instances): every deadline +1 h makes the solutions 3.8–10% cheaper, M +10% only −2.6 to +1%,
C +20% nothing: the deadlines are the scarce resource on every large type. 219 measures tightness by the duration only, and on the base
solutions 78–97% of the car-days are beyond the allowance, where the key has no time price at all.

## Expected effect

−0.1 to −0.3% on the large types (gen12, gen13); about 20% chance to pass.

## Implementation notes

Macros `TIGHT_ROOM` (0/1) and `BEYOND_W` in `src/utvonal.cpp`; the new u is at least the old one and the extra is >= 0, so
`callExcluded` (old price, 0 beyond the allowance) stays a valid lower bound. Binaries `build/x228/{base,r1,r1b}` (base = macros off,
the release's decisions).

**Rule (fixed in advance).** Fixed work at judge level (`tools/fw_run.sh`), 4 at a time.
Stage 1: gen12 and gen13 (40 instances, types 16–25), seeds 2281 and 2282, 80 pairs per variant. A variant goes on if its mean
relative change is at most −0.10% with t <= −1.5; at most one (the lower mean) goes on.
Stage 2, fresh seeds 2283–2286: gen12, gen13, gen11 and the z instances of gen10 (76 instances, 304 pairs). Adopt if the mean is at most
−0.08% with t <= −2.0, no type (two-digit number in the name) worse with t >= 2.5, no invalid output, and the time per iteration
(`FIXED_ITERS`) at most +3%. Otherwise dropped and reverted.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `307fbf8` (macros, off by default; binaries `build/x228/base`, `r1`, `r1b`).
- **Results:** stage 1, fixed work at judge level, gen12 + gen13 (40 instances), seeds 2281 and 2282, 80 pairs per variant, no invalid output:

  | Variant | Mean | se | t | Types better / worse |
  |---|--:|--:|--:|---|
  | R1 (deadline room) | −0.113% | 0.105 | −1.07 | 22 −0.95% (t −3.9), 25 −1.0%, 24 −0.55%, 16 −0.22%; 17 +0.22%, 19 +0.16% |
  | R1B (+ beyond the allowance, 0.5) | −0.061% | 0.100 | −0.61 | 20 −0.31% (t −1.6), 23 −0.76%; 21 +0.48% |

- **Verdict:** failed: R1 has the mean (−0.113%) but not the t (rule t <= −1.5); stage 2 not run. Dropped, code stays off.
- **Lessons:** pricing the deadline room in the key moves single types both ways (22 better, 17/19 worse), the pooled effect is within
  noise; the time price beyond the allowance does not help (as 217 V2). The key family is exhausted at this sample size.
