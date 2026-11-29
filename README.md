# AlgoPro Challenge 2026 – utvonal

A solver for `utvonal`, the route-planning task of the
[AlgoPro Challenge 2026](https://challenge.algopro.hu): plan delivery and
pickup routes that stay the same every day and cost as little as possible
over all days. The entry is 100% Claude: a Claude session proposes each
idea, implements it and evaluates it against the logged numbers, while I
direct the work. The code was written with AI under my direction.

![One day of a solution for the 138-customer Budapest test: 8 routes leave the depot at the centre and visit 38 customers, the rest of the customers are faded out](docs/images/routes.png)

[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
![C++20](https://img.shields.io/badge/solver-C%2B%2B20-00599C)
![Python](https://img.shields.io/badge/tools-Python-3776AB)

## Features

- **Ruin-and-recreate solver in one file.** `src/utvonal.cpp` builds routes
  by cheapest insertion (and, when the route count is limited, by splitting
  a giant tour), then improves them with ruin and recreate under threshold
  accepting until just before the judge's 10 s limit. Instances of up to 700
  customers get three shorter searches, and a set partition with a Lagrangian
  bound then combines the best routes they found; up to 1000 customers get
  two searches.
- **Exact cost, every day.** Routes are fixed across days but only run when
  one of their customers has demand, so every move is priced on every day,
  with the optimal departure time. Exact lower bounds skip most of the
  insertions without changing a decision, and the route state is updated in
  closed form instead of being simulated again.
- **Logged evaluation.** One script builds the solver with the judge's flags,
  runs all local tests, checks each output and appends the cost and score to
  `results/log.csv`.
- **Seed comparison.** `tools/compare.sh` runs several binaries over several
  seeds, because single runs on the big tests vary by about ±3%. A fixed-work
  mode replaces the clock by counted work, so screens are deterministic and
  use every core.
- **Every idea on record.** Each attempt has its own file in `ideas/` with the
  plan, the measured numbers and a verdict, including the ones that failed.

## Status

The online round closes on 29 November 2026 at 24:00. The last judged code
is `46b313e`, tagged `online-final` (idea 267: agent-oriented comments, exact
parser speed-up): 91.84 points of 100 on the 25 preliminary tests, one draw of
the same decisions as `19058fe` (21-draw mean 91.44) and `eacb789` (91.43).
The final on 5 December is offline: see [`docs/OFFLINE.md`](docs/OFFLINE.md).

## Quick start

You need bash and a C++20 `g++` (the script prefers `g++-16`). Python 3 with
numpy and matplotlib is only needed for the visualiser.

```bash
tools/run_all.sh
```

It compiles the solver and the checker into `build/`, runs every
`task/t*.in` with a 10 s limit, writes `out/<test>.out`, and prints cost,
G/X and score per test. Every output is checked for the hard constraints, so
this is also the test run.

Check a single output in detail:

```bash
build/checker task/t06_budapest.in out/t06_budapest.out
```

Plot it with the organisers' visualiser (`--nap` picks the day):

```bash
python3 task/megjelenito.py task/t06_budapest.in out/t06_budapest.out --nap 1
```

## How it works

```
task/*.in ─► build/utvonal ─► out/*.out ─► build/checker ─► results/log.csv
              (src/utvonal.cpp)            (tools/checker.cpp)
```

[`docs/OFFLINE.md`](docs/OFFLINE.md) explains the solver for a human reader
(pipeline, data structures, insertion, search, how to change and check it).
The comments in `src/utvonal.cpp` are written for agents (terse, `[idea NNN]`
tags); `CLAUDE.md` has the rules for agents working on it.
[`CONCEPT.md`](CONCEPT.md) has the problem summary, the judge limits, the
judge results, the index of all ideas and the lessons from every idea. The
Hungarian PDF in `task/` is the authoritative statement.

| Directory | What |
|-----------|------|
| `src/` | `utvonal.cpp`, the single-file submission (reads stdin, writes stdout). |
| `tools/` | Checker, run and comparison scripts, generator, fuzz, analysis and submission (see below). |
| `ideas/` | One file per idea, written from [`ideas/TEMPLATE.md`](ideas/TEMPLATE.md). |
| `results/` | `log.csv` with one line per evaluated run, and judge results. |
| `task/` | The original statement, the local tests and the official visualiser. |
| `docs/` | The offline guide and the README image. |

### Tools

| Tool | Use |
|------|-----|
| `run_all.sh [IDEA] [GLOB]` | Judge build, all local tests, checked, logged to `results/log.csv`. |
| `checker.cpp` | Hard constraints and cost of an output (built by `run_all.sh` into `build/checker`). |
| `official_eval.py` | The organisers' cost function, for cross-checking the checker. |
| `compare.sh`, `score.py` | Several binaries over several seeds; paired statistics against a reference. `screen_tests*.txt` are its default test sets, `fw_calib.txt` its fixed-work rates. |
| `fw_run.sh`, `fw_calib_179.txt`, `fw_fit.py` | One fixed-work run at judge-level compute; the rates per instance; the fit of the rates. |
| `gen.py`, `gen_suite*.sh` | Instance generator and the scripts that made the git-ignored suites `gen*/`. |
| `fuzz.sh`, `fuzz_border.sh` | Robustness: random instances over all size groups / at the group borders, judge build. |
| `analyze.py`, `breakdown.py`, `route_costs.py` | Structure of a solution: car-days, fees, km, lateness, route types. |
| `submit.py`, `rivals.py` | Submission to the judge (credentials from the environment or `.env`); the public ranking. |

## License

[MIT](LICENSE)
