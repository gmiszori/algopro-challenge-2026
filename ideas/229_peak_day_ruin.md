# 229 – Peak-day ruin

- **Parent:** none (new ruin operator; opposite of the lightest car-day ruins 040 / 077 / 136, different from 185)
- **Date:** 2026-11-26

## Idea

A fourth ruin operator, chosen with probability `R_PEAK` before the usual mix: a route by cost (`costRoute`, 058), its tightest day
(largest max(no-wait duration, M − smallest stop key), the measure of 228), and all customers of that day that are not active on every
day, in random order, up to the ruin size k. They can then move to routes where that day is light.

## Why

Routes are sized for their worst day: the mean daily stops per route are only 0.65–0.83 of the peak day's (t12 0.65, t18 0.70,
k23a 0.70, t24 0.83), and the deadlines are the scarce resource (relaxation diagnostic of 228). No operator targets the peak day.

## Expected effect

−0.1 to −0.2% on the rare-visit types (12, 18, 23), neutral elsewhere; about 15% chance to pass.

## Implementation notes

`if constexpr (R_PEAK > 0)` in `ruin()`: with 0 the random stream and the binary are identical to the release (md5 checked). O(stops of
the route) per call. Variants `R_PEAK` 0.1 (`p1`) and 0.25 (`p2`), binaries `build/x228/p1`, `p2`; the base runs of 228 stage 1 are
shared (same binary, same seeds).

**Rule (fixed in advance).** Same as 228: stage 1 gen12 + gen13, seeds 2281 and 2282 (80 pairs), at most one variant goes on if its mean
is at most −0.10% with t <= −1.5; stage 2 fresh seeds 2283–2286 on gen12, gen13, gen11 and the z instances of gen10 (304 pairs): adopt if
the mean is at most −0.08% with t <= −2.0, no type worse with t >= 2.5, no invalid output, time per iteration at most +3%.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `307fbf8` (macro `R_PEAK`, off by default), reverted in the commit after `67923b3`.
- **Results:** fixed work at judge level, no invalid output.

  | Stage | Variant | Pairs | Mean | se | t |
  |---|---|--:|--:|--:|--:|
  | 1 (gen12 + gen13, seeds 2281/2282) | `R_PEAK` 0.1 | 80 | +0.107% | 0.095 | +1.12 |
  | 1 | `R_PEAK` 0.25 | 80 | −0.193% | 0.092 | −2.09 |
  | 2 (gen12, gen13, gen11, gen10 z; seeds 2283–2286) | `R_PEAK` 0.25 | 304 | −0.046% | 0.053 | −0.86 |

  Stage 2 per type: 12 −0.27% (t −2.9), 14 −0.28%, 17 −0.20%, 24 −0.42%; **16 +0.29% (t +3.0), 18 +0.32% (t +3.2)**, 25 +0.40%.
  Release checks (before stage 2 ended): `CHECK_REBUILD` / `CHECK_FAST` / `CHECK_PRUNE` and ASan + UBSan on 6 instances each, clean.
- **Verdict:** failed: stage 2 misses the mean, the t, and types 16 and 18 are worse with t >= 2.5. Reverted.
- **Lessons:** another stage-1 winner reversed on fresh seeds (the 0.1 variant had the opposite sign, a hint of noise). Removing a route's
  peak-day customers helps the rare-visit urban type 12 a little but hurts the rare rural type 18 and scattered 16: the ruin mix is on a
  plateau, as for every earlier operator.
