# 264 – Suffix-minimum key ends the delay propagation (iteration of 224)

- **Parent:** 224 (branch-free propagation), 098 (closed form of the delay propagation)
- **Date:** 2026-11-28

## Idea

Exact speed-up. Each stop gets one more field, `mk` = the minimum of `key` over this stop and all later stops of the day. The delay
propagation in `fastSlot` (and in the second loop of `laterSlotCost` and in `lateIncrease`) stops at the first stop j with x ≤ mk_j instead
of x ≤ cw_j. Since key_i ≥ cw_i ≥ cw_j for i ≥ j, mk_j ≥ cw_j: the new loop never runs longer, and every stop it skips has key ≥ x, so adds
w · max(0, x − key) = 0. The loop keeps one comparison per step (224's lesson: no extra branch). The return time needs "the delay reaches
the end of the day", which is x > cw_{L−1} (cw is non-decreasing), instead of j == L.

`mk` is recomputed by one backward pass at the end of `simulateDay`, `insertDay`, `removeDay` and `shiftDay`, the only writers of the stop
array.

## Why

Callgrind of nestedH_1 (gen237, N 1330, judge-level work ×4): `bestInsertImpl` with `fastSlot` and `callExcluded` inlined 85% of the
instructions; the propagation loop of `fastSlot` alone about 15% (lines 853–855). Counted on the same run at judge-level work: 689M
propagation steps for 88.5M `fastSlot` calls (7.8 per call); 248M of them (36%) are at stops after which no stop has key < x. 2× compute is
worth about −0.4% cost on the compute-bound types (183), test 22 about −1.7% (235): every exact percent of time counts on the big tests.

## Expected effect

Identical decisions, 3–6% less time on the big high-visit instances (t24, nestedH), little elsewhere. Rule, fixed in advance (as 223 / 224):

- **(a)** byte-identical outputs to `19058fe` on the official samples and gen8, gen10–gen14, gen230, gen237, gen240, gen240k (230 instances),
  `FIXED_ITERS` 8000, seeds 5 and 6;
- **(b)** `CHECK_REBUILD` / `CHECK_FAST` / `CHECK_PRUNE` runs (20 instances) and ASan + UBSan (10 instances) clean; fuzz 40 of 40 valid (or only
  failures that `19058fe` has as well);
- **(c)** user time at `FIXED_ITERS` 8000 at most x0.985 of `19058fe` on 10 instances (t24_kecskemet, t18_budapest, t12_budapest,
  nestedH_1, nestedH_3, morningH_1, k22a-like gen240 instance, a gen230 instance, a gen14 instance, a gen13 instance; best of 3), no instance
  slower than x1.01.
- **Judge:** head to head with 256 (`19058fe`), at least 20 + 20 alternating, totals only; adopted as the last submission if its mean is at
  least 256's in that series.

## Implementation notes

`PS` gets `int mk` (20 bytes per stop). A helper `setMinKeys(r, q)` does the backward pass; it adds no `WORK` (so the fixed-work runs of
`19058fe` and 264 differ only through the `W_PROP` count). The first loop of `laterSlotCost` (stops before the slot) needs the absorption
itself (`cw`) and stays. `checkRebuild` also compares `mk`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** none; the code is kept as `build/x264/idea264.patch` (on `19058fe`; variant B with `mk` in its own array: `build/x264/vB.cpp`).
- **Identity (a):** 420 of 420 byte-identical to `19058fe` (the listed sets hold 210 instances, not 230; `FIXED_ITERS` 8000, seeds 5 and 6).
- **Work:** nestedH_1, judge-level fixed work: the propagation steps that add nothing after the suffix test are 36% (248M of 689M).
- **Time (c):** user time at `FIXED_ITERS` 8000, one process, alternating, best of 3 on the 10 instances:
  - `mk` in the stop record (20 bytes): **x1.008** (0.945 t18 to 1.061 morningH_1; nestedH_1 x1.016, t24 x0.955);
  - variant B, `mk` in its own array (stop record 16 bytes): **x1.001** (0.931 to 1.060).
  - The two sessions timed the same base binary 0–18% apart (morningH_1 3.05 / 3.60 s): the noise per instance is several percent.
- **Checks (b):** not run (stopped at (c)).
- **Verdict:** failed (needed x0.985 with no instance above x1.01).
- **Lessons:** a third fewer propagation steps does not show as time: the loop reads a contiguous stop array that is in cache and its
  steps are cheap next to the scattered matrix reads per slot. Callgrind instruction shares overstate such loops on a memory-bound program;
  only wall time decides an exact speed-up (as 169).
