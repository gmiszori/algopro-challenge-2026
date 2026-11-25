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

- **Commit:** none (prototype `build/x189/v217.py` on `33728ac`; analysis `an219.py`, written before the runs).
- **Results:** 1998 runs, 666 pairs per variant, no invalid output, one look, means charged with +0.010%:

  | Condition | `t02` (0, 2) | `t51` (0.5, 1) |
  |---|---|---|
  | (1) all pairs, at most −0.08%, t <= −2.5 | −0.060%, se 0.038, t −1.57: no | −0.087%, se 0.036, t −2.38: **no (t)** |
  | (2) instance means, t <= −2.0 | t −1.78: no | −0.087%, t −2.87: yes |
  | (3) gen11–gen13, at most −0.04% | −0.142% (t −2.4): yes | −0.098% (t −1.7): yes |
  | (4) no type worse with t >= 2.5 | worst type 22 t +1.5: yes | worst type 25 t +0.5: yes |
  | (5) no new invalid output | yes | yes |

  `t51` on the development instances −0.075% (t −1.7), `t02` +0.024% (t +0.5). Without the time charge the mean of `t51` would be −0.097%
  (about t −2.7); the rule and the script used the charged one, so this does not count.
- **Verdict:** failed (near miss): `t51` misses condition (1) by its t. By the rule dropped and not measured again.
- **Lessons:** the size shrank from −0.15% (best of seven) to −0.09% on fresh seeds. Sign negative in both halves and on the instance
  level; adopting it without proof would be the user's decision, as for 174.
- **Adopted without proof** (user, 2026-11-25, "Építsd be, teszteld le"): `1400807`, `SLACK_C0` 0.5, `SLACK_C1` 1. `FIXED_ITERS` 3000: 28 of 28
  instances identical with the measured prototype, with (1, 0) 28 of 28 identical with `33728ac`. `CHECK_REBUILD` / `CHECK_FAST` / `CHECK_PRUNE`
  20 of 20 clean, ASan + UBSan 10 of 10 clean, fuzz (seeds 21900–21939) 40 of 40 valid, 95,562 bytes. Judge: see below.
- **Judge** (five submissions of `1400807`, 2026-11-25 23:13–23:29, `results/judge/1400807.txt`): 91.16, 91.51, 91.43, 91.35, 90.88: mean
  91.266, sd 0.252, se 0.113 (`33728ac` before it: mean 91.202, se 0.152). Difference +0.06, not distinguishable from 0; no loss.
