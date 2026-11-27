
- **Commit:** `2194b3e` (macro `DS_D`, off), probe `f1125e0` (`DS_D` 4, singleton routes where the gate holds), both reverted in
  `d01a538`; local diagnostics with `build/x240/*` (session scratchpad `y7/`).
- **Results:** probe submission 2026-11-27 10:37 UTC: **91.75, every test normal** (test 22 3.46): the gate of 239 holds on no
  preliminary test, test 22 included. 239 therefore measured the release on test 22 (its +0.012 points were noise), and this idea's A/B
  would measure nothing either. The A/B was not run: making a gate fire on test 22 by probing it would choose per-test logic by the
  judge's answers (our policy in `CONCEPT.md`, rule 7.1). Release resubmitted as the last submission (10:43 UTC).
- **Verdict:** failed (as a gated change); the diagnostic stands.
- **Lessons:** the fleet size is a large lever on deadline-bound, fee-heavy instances (nestedH: a cap from the start −2.3 to −6.7%,
  a squeeze by four routes at 40% −2.4%), and the search does not find it by itself (4× compute −1.1%). On the other big types the
  natural fleet is right (a cap +0.3 to +22%). A usable version has to decide by itself, inside the run, on evidence from the instance
  at hand (for example a fair race of the squeezed and the natural search from the same state), and be validated on the local suites
  only. Features of the tests must not come from the judge: a probe that reveals the content of a test is not allowed.
