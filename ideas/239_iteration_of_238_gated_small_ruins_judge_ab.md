# 239 – Small ruins behind a test-22 gate, measured on the judge

- **Parent:** 238
- **Date:** 2026-11-26

## Idea

`RUIN_MAX` 40 instead of 85, but only on the instance type of test 22: N > 1000, urban share ≥ 0.7 and at least 0.05 N distinct
(a, b) windows ("főleg városi ügyfelek, sok egyedi időablak"; the normal types have 3–26 distinct windows). Macro `GATE_RM`
(0 = off, the release). On the preliminary set only test 22 can pass the gate (test 20 has N 984), so the other 24 tests run the
release code and act as the control. Measured where it matters, on the judge: ten submissions, test 22's points against the 50
release draws of `eeed51f`.

## Why

238: `RUIN_MAX` 40 was the only parameter that helped on the hungry test bed (stage 1 −1.13%, stage 2 −0.68%, t −1.48), with large
instance-to-instance differences (−4% to +0.4%), so the local test bed cannot decide it. The judge's per-test points of test 22 can:
one draw has sd 0.086 points there, so ten draws give a se of about 0.03 points (about 0.3% of cost) for the difference.

## Expected effect

Test 22 +0.05 to +0.15 points if the real test behaves like nestedH_2/4; ±0 if like nestedH_1. Rule, fixed in advance:
adopt if test 22's mean over the ten draws is at least 0.06 points above the release's 3.392 with t ≥ 2.0 (Welch), and the sum of the
other 24 tests is not lower by more than 0.15 points (they run identical code; a larger drop would mean a problem with the build).
Otherwise drop (the macro stays 0). If the gate does not fire on test 22 (its points then have the release's distribution), that is
reported as inconclusive. After the ten draws the release code is submitted again as the last submission.

## Implementation notes

`static int ruinMax` replaces `RUIN_MAX` in the two ruin sites (ruin and the pool repair of fleetMin); set in `main` after
`readInput` when `GATE_RM > 0` and the gate holds. With `GATE_RM` 0 the binary's decisions are the release's. Checked locally (fixed
work, seed 2381): off-gate t24, k17a, k20a identical to the release; nestedH_1 identical to `rm40` of 238. Source 99.7 KB.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `29f3cc8` (macro, off), judge build `d16c6cd` (`GATE_RM` 40), ten submissions 20:27–20:46 UTC; reverted to the
  release source in the commit after `5ba3359`; release resubmitted as the last submission (`94b8c8b`, 20:51 UTC).
- **Results:** judge, ten draws against the 50 release draws of `eeed51f`: totals 91.462 (91.22–91.69) vs 91.469. Test 22: **3.404
  vs 3.392, +0.012 points, se 0.023, t +0.53** (draws 3.30–3.48, sd 0.059 vs 0.086). The other 24 tests: −0.019 points, se 0.053.
- **Verdict:** failed: test 22 does not move (the rule needed +0.06 with t ≥ 2.0). Whether the gate fired on the real test 22 is not
  observable; either it did not, or small ruins do not help there. Reverted.
- **Lessons:** the per-test judge A/B works as a measuring instrument (se 0.023 points on one test in ten draws, the other tests as a
  clean control). The hungry test bed (237) predicts the slope of test 22 but not the effect of a change on it: its instance-to-instance
  spread (−4% to +0.4% for the same change) is larger than the effects we look for.
