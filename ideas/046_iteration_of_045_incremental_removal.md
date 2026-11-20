# 046 – Incremental removal after the ruin

- **Parent:** 045 (code of `67cb2bb`)
- **Date:** 2026-11-21

## Idea

After the ruin, every touched route is rebuilt from scratch (`rebuild`: count pass, new layout, `dayPass1` and
`simulateDay` for all Q days). Removing customers only changes the days on which a removed customer was
active. With the gapped layout (045) the other days can stay where they are: filter the removed customers out
of `seq` and out of the affected days' sequences in place, recompute Eq of the affected days (`dayPass1`), the
new τ, and simulate only the affected days if τ is unchanged (all days if it changed).

## Why

- Profile of `67cb2bb` (t24): `rebuild` after the ruin = 11.7% of the time (`simulateDays` 6%, `dayPass1`
  2.5%, the layout and array resets the rest).
- On rare-visit tests (t18, t12, g23: most customers active on 1–3 days) a ruin touches few days of a route;
  on t24 a removed every-day customer touches all days, but the layout work and the resets are saved anyway.
- Exact: same values, same decisions (`CHECK_REBUILD`).

## Expected effect

−3 to −6% time on t24, more on t18/g23.

## Implementation notes

- `removeMarked(GRoute &r, const vector<char> &isRem)`: mask of affected days = OR of `activeMask` of the
  removed customers of r; filter `seq`; per affected day, filter the day sequence in place, `lenV[q]` = new
  length, `dayPass1` → `Eq[q]` (must succeed: removal keeps a route feasible); τ = max(T, max over all days of
  `tauLow(Eq[q])`); τ changed → `simulateDays`, else `simulateDay` for the affected days and the total in day
  order (as in `insertCustomer`).
- In `ruinAndRecreate`, the removal loop calls `removeMarked` instead of filtering + `rebuild`.
- `CHECK_REBUILD`: `checkRebuild(r)` after `removeMarked`.
- Verification: `CHECK_REBUILD` + `CHECK_FAST` on t24, t18, g22, t12, t04; `same.sh` 18/18; `tm.sh` 5 reps.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `184b939`.
- **Results:** `CHECK_REBUILD` + `CHECK_FAST` (`FIXED_ITERS=1500`) clean on t24, t18, g22, t12, t04, g21;
  `same.sh` 18/18 identical. User time of `FIXED_ITERS=15000` runs (mean of 5, alternating, vs `67cb2bb`):
  t24 3.38 → 3.14 s (**−7.1%**), t18 1.02 → 0.92 s (**−9.8%**), g22 5.96 → 5.25 s (**−11.9%**).
  Logged run `046` (seed 12345): t04 2536421.96 / t06 34284383.11 / t12 25467450.84 / t18 70687360.18 / t24
  214773243.08, sum 4.7083.
  Judge (2026-11-21, `184b939`): **92.71** (best so far; 14 0.960, 19 0.917, 23 0.897; 22 still 0.781).
- **Verdict:** worked (exact, −7 to −12% time).
- **Lessons:** with the gapped layout (045), removal and insertion are both incremental: a route change costs
  the changed days only. Cumulative exact speedup 042 + 045 + 046 vs `9125c35`: t24 3.75 → 3.14 s (−16%),
  t18 1.35 → 0.92 s (−32%), g22 6.00 → 5.25 s (−12%), plus 044's freed construction time.
