# 017 – Instance generator for the missing test types

- **Parent:** 016
- **Date:** 2026-11-20

## Idea

A generator `tools/gen.py` of random instances that resemble the preliminary test types we do not have locally,
and a small validation suite of generated instances in both K regimes and all N groups. With it we can
(1) see why judge test 22 (urban, many distinct time windows, N = 1350, Q = 40, K = N; G/X 0.89, our worst)
and 21/23 are weak, and (2) check later ideas on more than 5 local instances (robustness rule).

## Why

Every local test has only 11–26 distinct windows, ~90% of them 8–11 h or 8–14 h. The judge's weak tests are
types we never see: "many distinct windows" (20, 22), "rare visits, rural" at N ≈ 1430 (23), "mixed,
scattered, K = 35" (21). Analysis of the local instances (main chat, 2026-11-20):

- Coordinates are in metres relative to the depot. `d / euclid`: median 1.26 (p10 1.15, p90 1.5).
- Speed `d / t`: from the depot to urban customers ~40 km/h (median depot distance 6–16 km), to rural ones
  ~75–85 km/h (median 150–200 km); all pairs: median 54–73 km/h.
- Windows: (8 h, 11 h) for urban, (8 h, 14 h) for rural customers, a few others (5–7, 6–7, 7–8, 7–9, 8–9 h …).
  w ∈ [3, 155], median 6–14.
- Visits: "rare" tests (t12, t18): 67–77% of customers are active on exactly 1 day, the rest 2–17 days;
  "frequent" (t24): every customer on 3, 6, 9, … days (multiples of 3 of Q = 39); t06: 2, 4, 6 … days.
- Demand per visit: e mean 11–17 (max up to C), f is 0 in 97–99% of visits (rare large pickups up to 500).
- Common: C = 1000, M = 46800, V = 300, T = 9000; S0 = 100000, D0 215–274 km, P0 0.416–0.433;
  S1 44–53k, D1 87–106 km, P1 0.449–0.473.

## Expected effect

No score change (tool only). Deliverables: the generator, a suite of 8 generated instances, the comparison
tools working on them, and a first measurement: per suite instance the seed mean of the current solver at
`SLOW=4`, `SLOW=1` and `SLOW=0.25` (4× more time), to see which types are iteration-bound. Prediction: the
"many distinct windows" urban instance at N ≈ 1350 is far more time-sensitive than t24 (cost at `SLOW=0.25`
≥ 4% below `SLOW=1`).

## Implementation notes

**`tools/gen.py`** (Python 3 + numpy only; deterministic for a given `--seed`; writes the instance to stdout or
`-o FILE` in exactly the input format of the statement, see CONCEPT.md section 1):

- Arguments: `--n`, `--q`, `--k` (`N` or `small` = max(⌊N/40⌋, 10)), `--urban` (fraction 0..1 of urban
  customers), `--spread` (`normal` | `scattered`: rural customers farther and more uniform), `--windows`
  (`standard` | `many` | `afternoon`), `--visits` (`rare` | `frequent`), `--seed`, `-o`.
- Geometry: depot at (0, 0). Urban customers: within ~25 km of the depot (2-D normal, sd ~8 km, clipped).
  Rural: `normal` = a few (5–10) clusters of towns at 40–250 km plus noise (like t18/t24, median ~150 km);
  `scattered` = uniform-ish over a 400 × 300 km box. Integer metres.
- Distance: `d_ij = round(1.26 · euclid_ij · (1 + u_ij))` with a small asymmetric noise `u_ij ∈ [0, 0.15]`
  (independent for i→j and j→i), then make it a metric with Floyd–Warshall (numpy min-plus, `d = min(d,
  d[:, k, None] + d[None, k, :])` for every k). Diagonal 0.
- Time: speed depends on the length of the leg and on whether both ends are urban: urban–urban legs
  ~25–35 km/h, otherwise `v(d) = 35 + 50 · (1 − exp(−d / 40 km))` km/h (≈ 40 km/h at 6 km, ≈ 80 km/h at
  150 km), `t_ij = round(d_ij / v)` in seconds, then Floyd–Warshall on t as well.
- Windows (seconds of the day): `standard` = urban (8 h, 11 h), rural (8 h, 14 h), and ~8% of the customers
  one of (5, 7), (6, 7), (7, 8), (7, 9), (8, 9), (8, 10), (7.5, 11), (9, 10). `many` = for every customer an
  independent window: start uniform on the half hours of 6:00–15:00, width uniform in {1, 1.5, 2, …, 5} h
  (hundreds of distinct windows). `afternoon` = start uniform in 12:00–16:00, width 2–4 h.
- Priority `w`: integer, log-uniform in [3, 155].
- Visits: `rare` = 70% of the customers active on exactly 1 uniformly chosen day, the rest on 2–17 days
  (uniform count, random days); `frequent` = a period p ∈ {3, 6, 9, 13} days per customer (weights 0.45,
  0.25, 0.15, 0.15) with a random phase, active on every p-th day. Every customer at least once.
- Demand per active day: `e` = max(1, round(lognormal with mean ~15)), capped at 300; `f` = 0 with
  probability 0.98, else uniform 50–480. Lines with e + f > 0 only, ascending i, `L` per day.
- Constants: C = 1000, M = 46800, V = 300, T = 9000 (for `afternoon` windows keep T and use M = 36000 to model
  the "short working time"). S0 = 100000, D0 uniform 215–274 km (integer m), P0 uniform 0.416–0.433 (3
  decimals); S1 uniform 43700–53400, D1 87–106 km, P1 0.449–0.473.
- Feasibility: for every customer `t0i + V + ti0 ≤ M` and `a_i + V + ti0 ≤ T + M`-style sanity: drop and redraw
  a customer whose singleton route is infeasible (always, also for K small; the K-small instances then
  usually have a feasible solution; the solver reports if it does not find one).
- G: unknown; write `G = 1` (the comparison tools use costs, not scores, on generated instances).

**Suite** (`tools/gen_suite.sh` writes them to `gen/` — add `gen/` to `.gitignore`, the files are large and
reproducible): names `gNN_<type>`:

| Name | Like judge | n | q | k | urban | spread | windows | visits |
|---|---|--:|--:|---|--:|---|---|---|
| g01_mixed_many | 1 | 40 | 20 | N | 0.5 | normal | many | rare |
| g07_urban_afternoon_k | 7 | 110 | 29 | small | 0.9 | normal | afternoon | frequent |
| g11_mixed_scattered | 11 | 520 | 33 | N | 0.5 | scattered | standard | frequent |
| g17_urban | 17 | 830 | 37 | N | 0.9 | normal | standard | frequent |
| g20_urban_many | 20 | 980 | 33 | N | 0.9 | normal | many | frequent |
| g21_mixed_scattered_k | 21 | 1420 | 38 | small (35) | 0.5 | scattered | standard | frequent |
| g22_urban_many | 22 | 1350 | 40 | N | 0.9 | normal | many | frequent |
| g23_rural_rare | 23 | 1430 | 37 | N | 0.1 | normal | standard | rare |

(seed = the judge test number.) The visit frequency of 20/22 is not stated; use `frequent` (the statement
only calls 12/18/23 "rare").

**Tools:** `tools/compare.sh` accepts a test given as a path to an existing `.in` file in addition to a name
in `task/` (`IN=task/$2.in; [ -f "$2" ] && IN=$2`; keep the output format, the test column then shows the
basename without `.in`). New `tools/score.py FILE` (replaces the untracked `build/score.py`, same input):
per (binary, test) the mean cost, the seed sd in %, the mean score if the test is a local one with a real G
(read G from `task/<test>.in`), and the mean cost relative to the first binary in %; plus the score sum over
the local tests as now.

**Measurement** (after committing): the current solver (non-EVAL build of HEAD) on all 8 suite instances,
seeds 1–3, at `SLOW=4`, `SLOW=1`, `SLOW=0.25` (`SLOW=0.25` runs take 40 s real time: run at most 4 at a
time; the whole measurement ~ 8 × 3 × (10/4·... ) — keep it under ~20 min; one speed after the other). Report
per instance: mean cost at each speed, iterations, and the output of the structure analysis for one run at
`SLOW=1` (car-days per day, routes, fees / km / lateness split, waiting, duration-bound car-days). Also check
that every output is feasible with `build/checker`.

## Evaluation

_Filled in after implementation. This is the only section that may be edited later._

- **Commit:** `14c6318` (tools/gen.py, tools/gen_suite.sh, compare.sh accepts .in paths, tools/score.py).
- **Results:** generation 18 s for the whole suite (g21/g23 5 s each). Properties match the local data
  (d/euclid 1.27–1.30, depot speeds ~47 km/h urban / ~84 km/h rural, e mean 15, f = 0 in ~98%); `many`
  windows give 170 distinct windows, `standard` 10, `rare` 70% one-day customers. All 8 outputs feasible.

  Current solver (`bc02d65`, non-EVAL), seeds 1–3, mean cost / iterations:

| Instance | `SLOW=4` | `SLOW=1` | `SLOW=0.25` | 4→1 | 1→0.25 |
|---|---|---|---|--:|--:|
| g01 (N=40) | 9.971M / 52k | 9.971M / 216k | 9.971M / 870k | 0.00% | 0.00% |
| g07 (110, K=10, M=10 h) | 7.961M / 25k | 7.977M / 101k | 7.939M / 409k | +0.21% | −0.48% |
| g11 (520, scattered) | 71.77M / 14.1k | 70.31M / 56k | 70.21M / 234k | −2.03% | −0.15% |
| g17 (830, urban) | 42.68M / 9.5k | 41.81M / 42k | 39.67M / 163k | −2.04% | −5.11% |
| g20 (980, urban, many windows) | 54.30M / 4.7k | 52.84M / 22k | 51.91M / 106k | −2.69% | −1.76% |
| g21 (1420, K=35) | 167.81M / 8.1k | 159.20M / 37k | 156.80M / 154k | −5.13% | −1.51% |
| g22 (1350, urban, many windows) | 78.74M / 3.3k | 75.37M / 15k | 73.04M / 74k | −4.29% | −3.09% |
| g23 (1430, rural, rare) | 88.49M / 16.3k | 85.64M / 67k | 84.72M / 270k | −3.22% | −1.08% |

  Structure (`SLOW=1`, seed 1, `tools/analyze.py`): routes / car-days per day / lateness share / car-days
  ≥ 95% of M / mean waiting: g11 12 / 11.3 / 2.6% / 10% / 3.4 h; g17 14 / 13.7 / 1.1% / 3% / 4.6 h; g20 12 /
  11.3 / 2.9% / 26% / 4.8 h; g21 27 / 24.8 / 2.6% / 11% / 3.5 h; **g22 15 / 13.9 / 3.0% / 41% / 4.5 h** (mean
  duration 11.5 h, 16–31+ stops per car-day); g23 12 / 11.8 / 1.4% / 13% / 2.7 h. Load almost never binds.

- **Verdict:** worked (tool). The prediction "g22 ≥ 4% better with 4× time" is not met (−3.1%), but every big
  generated type is strongly time-bound: 4× less time (`SLOW` 1 → 4) costs 2–5%, more than on t24 (~3%).
- **Lessons:**
  - At judge speed the big types run only 3–16k iterations; g22/g20 (many windows) are the slowest per
    iteration (long routes: 16–31+ stops per car-day). Speed per iteration remains a lever on big N.
  - Many distinct windows make routes duration-bound (41% of g22's car-days at ≥ 95% of M) with 4.5 h mean
    waiting, and lateness reaches ~3% of the cost (vs < 1% locally): with a common τ every day, the waiting
    is set by the windows of the day with the earliest needs.
  - Our generated instances are not calibrated to G, so they only compare versions (relative costs).
