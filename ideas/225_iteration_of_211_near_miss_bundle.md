# 225 – Bundle of the near misses (RUIN_MAX 85, STR_ROUTES 2, 2 runs up to N 1000, Lagrangian partition)

- **Parent:** 211 (also 181/182, 189/190, 208/209)
- **Date:** 2026-11-26

## Idea

Four changes, each of which had the right sign in two independent samples but failed its own strict rule, go in
together:

- A. `RUIN_MAX` 55 → 85 (181: −0.107%, 182: −0.089%);
- B. `STR_ROUTES` 3 → 2 (189: −0.146% / −0.068%, 190: −0.036%);
- C. 2 runs for 700 < N ≤ 1000 (`RESTART_N2` 1000, `RESTARTS2` 2; no partition there) (208: −0.097%, 209: −0.062%,
  t −2.41);
- D. the partition of the pooled routes (210) with the subgradient Lagrangian bound and the discrepancy search of
  211, `SP_T` 0.2 s and `SP_OPS` 1e8 for N > 200; N ≤ 200 keeps the 210 settings (0.12 s, 4e7) (211: −0.067%
  inside the run, t −13; +0.014% on the small types).

## Why

Effects of 0.03–0.1% are not provable one by one in a reasonable time (≈1000 pairs each), and the judge cannot see
0.1 points (five draws have se 0.06–0.17). Together, after shrinking each measured effect by about half, they are
worth ≈ −0.06% on the 15 big tests, ≈ +0.1 points. The user decided (2026-11-26) to take them as one package with
one short check that only excludes obvious harm.

## Expected effect

Fixed work at judge level, 82 instances (gen2, gen7, gen9, gen11, gen12, gen13), seeds 4101–4103, 246 pairs
against the release `660d387`: mean relative cost change ≈ −0.06% (−0.02 .. −0.15%).

**Rule (fixed before the run, read once):** the bundle is kept if the mean relative change over all pairs is ≤ 0
and no N group (N ≤ 200, 200 < N ≤ 700, 700 < N ≤ 1000, N > 1000) is worse with t ≥ +2. If a group is worse with
t ≥ +2, only the element that acts only on that group is dropped (C for 700 < N ≤ 1000, D for N ≤ 700), without a
new measurement; if the group is N > 1000 (only A and B act there) or the mean is > 0, the bundle fails.

## Implementation notes

- Parameter block: `RUIN_MAX` 85, `STR_ROUTES` 2, `RESTART_N2`, `RESTARTS2`, `SP_T` / `SP_OPS` depend on N.
- `solve()`: `R = N <= RESTART_N ? RESTARTS : N <= RESTART_N2 ? RESTARTS2 : 1`; the partition and its reserved
  time only for N ≤ `RESTART_N` (the bitset is `RESTART_N + 1` wide).
- `spDfs` / `spSolve` from the 211 prototype `build/x189/spw2.cpp` (subgradient on the customer duals, candidates
  by reduced cost, depth-first in reduced-cost order with growing discrepancy limit).
- Size: 99,083 bytes after shortening six long comments (limit 100 KB).
- Smoke: t24, p16a, w11a valid, 9.75–9.91 s alone (release 10.04 s on w11a).

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `16bea4d` (local run `fc461d9`).
- **Screen** (fixed work, 82 instances × seeds 4101–4103, 246 pairs against `660d387`, read once): all −0.0179%
  (se 0.0651, t −0.27); 200 < N ≤ 700 +0.0406% (n 78, t +0.34); 700 < N ≤ 1000 −0.0854% (n 114, t −0.89);
  N > 1000 +0.0402% (n 54, t +0.31). No N ≤ 200 instance in the sample. 0 infeasible. The rule holds (mean ≤ 0,
  no group with t ≥ +2), so the bundle is kept.
- **Checks:** `CHECK_REBUILD`/`CHECK_FAST` and `CHECK_PRUNE` on 14 instances: no mismatch, the two check builds
  give identical outputs; ASan+UBSan 14/14 clean; `tools/fuzz.sh 40 92250` 40/40 valid (two first-of-batch runs
  10.34 s, 9.79 s alone, as the release).
- **Results** (`tools/run_all.sh 225`, 4 in parallel):

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|
| t12_budapest | 25,293,717.73 | 0.9647 | 0.8977 | 10.05 |
| t18_budapest | 70,225,900.30 | 1.0011 | 1.0000 | 10.22 |
| t24_kecskemet | 209,946,166.72 | 1.0003 | 1.0000 | 10.22 |

- **Judge** (five draws, totals only, 2026-11-26 13:41–13:57): 91.36, 91.08, 91.67, 91.63, 91.18; mean 91.384, sd 0.263,
  se 0.118, best 91.67; against `f5b0bbb` (91.196, se 0.062): +0.19, se 0.13, t 1.4: not significant.
- **Verdict:** partial: kept by its deliberately weak rule; the screen shows no gain (−0.018% ± 0.065%), so the
  expected +0.1 point is not confirmed. The highest judge mean so far, but within the noise.
- **Lessons:** the four near misses did not add up: together they are within ±0.13% (2 se) of zero on 246 pairs.
  Small parameter effects measured one by one (each 0.04–0.1%) were mostly noise or cancel each other; a bundle
  does not turn near misses into points.
