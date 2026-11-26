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

- **Commit:**
- **Results:**

| Test | Cost X | G/X | Score | Time (s) |
|------|-------:|----:|------:|---------:|

- **Verdict:** worked | failed | partial
- **Lessons:**
