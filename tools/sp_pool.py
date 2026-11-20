#!/usr/bin/env python3
"""Idea 032 pre-test: exact set partitioning over a route pool written by POOL_DUMP (offline analysis only).

Usage: python tools/sp_pool.py INPUT POOL TIME_LIMIT_S SOLUTION [THREADS]
Needs highspy and numpy (not part of the submission; e.g. a scratch virtualenv).
Minimises sum cost * x over the pool routes, every customer exactly once, at most K routes (only if K < N).
SOLUTION = the run's best solution (output format); its routes are looked up in the pool and given to the MIP as
the starting incumbent. Only the time-limited MIP is solved (a separate LP of this size can take very long);
prints the pool size, the incumbent, the MIP's dual bound and both relative to the run's best."""
import sys
import numpy as np
import highspy

inp, pool = sys.argv[1], sys.argv[2]
limit = float(sys.argv[3])
solfile = sys.argv[4]
threads = int(sys.argv[5]) if len(sys.argv) > 5 else 1
with open(inp) as f:
    N, Q, K = map(int, f.readline().split()[:3])
costs, starts, idx, col = [], [0], [], {}
for line in open(pool):
    p = line.split()
    col[tuple(map(int, p[2:]))] = len(costs)
    costs.append(float(p[0]))
    idx.extend(int(c) - 1 for c in p[2:])
    starts.append(len(idx))
R = len(costs)
limitK = K < N
lp = highspy.HighsLp()
lp.num_col_ = R
lp.num_row_ = N + (1 if limitK else 0)
lp.col_cost_ = np.array(costs)
lp.col_lower_ = np.zeros(R)
lp.col_upper_ = np.ones(R)
lp.row_lower_ = np.array([1.0] * N + ([0.0] if limitK else []))
lp.row_upper_ = np.array([1.0] * N + ([float(K)] if limitK else []))
a_idx, a_start = [], [0]
for r in range(R):
    rows = idx[starts[r]:starts[r + 1]]
    if limitK:
        rows = rows + [N]
    a_idx.extend(rows)
    a_start.append(len(a_idx))
mat = highspy.HighsSparseMatrix()  # the matrix needs its own dimensions, or HiGHS treats it as empty
mat.format_ = highspy.MatrixFormat.kColwise
mat.num_col_ = lp.num_col_
mat.num_row_ = lp.num_row_
mat.start_ = np.array(a_start, dtype=np.int32)
mat.index_ = np.array(a_idx, dtype=np.int32)
mat.value_ = np.ones(len(a_idx))
lp.a_matrix_ = mat
lp.integrality_ = [highspy.HighsVarType.kInteger] * R
h = highspy.Highs()
h.setOptionValue("output_flag", False)
h.setOptionValue("time_limit", limit)
h.setOptionValue("threads", threads)
h.passModel(lp)
lines = open(solfile).read().split('\n')
x0 = np.zeros(R)
best = 0.0
for l in lines[1:1 + int(lines[0])]:
    seq = tuple(map(int, l.split()[2:]))
    x0[col[seq]] = 1
    best += costs[col[seq]]
sol = highspy.HighsSolution()
sol.col_value = list(x0)
sol.value_valid = True
# h.setSolution(sol): breaks highspy 1.16 (reports Optimal with objective 0); the MIP runs without a start
h.run()
info = h.getInfo()
mip = info.objective_function_value
status = h.modelStatusToString(h.getModelStatus())
used = int(round(sum(v for v in h.getSolution().col_value)))
bound = info.mip_dual_bound
line = (f"pool {R} routes  best {best:.0f}  MIP {mip:.0f} ({status}, {used} routes) {100 * (mip / best - 1):+.3f}%"
        f"  bound {bound:.0f} {100 * (bound / best - 1):+.3f}%")
print(line)
