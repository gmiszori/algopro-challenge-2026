# 219 – Time price scaled by the day tightness, large sample

- **Parent:** 217 (near miss of V1; the user decided on 2026-11-25 to measure it on a large fresh sample)
- **Date:** 2026-11-25

## Idea

The two V1 variants of 217, unchanged: the time price of the insertion key (055) is multiplied by c0 + c1 · u, u = no-wait duration of the
day with c / M; (c0, c1) = (0, 2) `t02` and (0.5, 1) `t51`. Cost, acceptance and output stay on the true cost.

## Why

217, stage 1: −0.152% (t −2.0) and −0.156% (t −1.6) on 110 pairs, but selected from seven variants with a slightly unlucky base.

## Expected effect

Probably −0.05 to −0.1% (about +0.1 points); about 25% chance to pass.

## Implementation notes

Binaries of 217 (`build/x189/v217.base`, `.t02`, `.t51`). Fixed work, 8 at a time, seeds 63–68 (none used for 217): the 55
development instances and gen11, gen12, gen13 (56 instances): 111 instances, 666 pairs per variant, 1998 runs, about 20–25 minutes. One look,
at the end.

**Rule (fixed in advance).** Both variants are charged +0.010% for the time (the largest measured extra time of 217, x1.017). A variant passes if
(1) the mean over all pairs, charged, is at most −0.08% with t <= −2.5; (2) the t over the instance means is <= −2.0; (3) the mean of
gen11–gen13, charged, is at most −0.04%; (4) no type (two-digit number of the instance name) is worse with t >= 2.5; (5) no new invalid
output. If both pass, the lower mean is taken. Then code, checks, ASan, fuzz 40, `run_all.sh`, five submissions. If none passes: dropped, not tried again.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Status:** in progress
