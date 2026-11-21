#!/usr/bin/env python3
"""Cost split of a solution by route type: per route its cost (fees + km + lateness over all days), customers,
rural share, mean depot distance. Then the share of the total cost carried by rural-only routes, mixed routes
and urban-only routes, and by the rural customers (their routes' cost, split by stops).
Usage: python3 tools/route_costs.py INPUT OUTPUT"""
import sys
tok = open(sys.argv[1]).read().split(); p = 0
def nx():
    global p; p += 1; return tok[p - 1]
N, Q, K, C, M, V, T = [int(nx()) for _ in range(7)]
S = [0, 0]; Df = [0, 0]; P = [0, 0]
for k in range(2): S[k] = int(nx()); Df[k] = int(nx()); P[k] = float(nx())
G = int(nx())
r = [0] * (N + 1); a = [0] * (N + 1); b = [0] * (N + 1); w = [0] * (N + 1)
for i in range(1, N + 1):
    r[i], a[i], b[i], w[i] = int(nx()), int(nx()), int(nx()), int(nx()); nx(); nx()
n1 = N + 1
d = [[int(nx()) for _ in range(n1)] for _ in range(n1)]
t = [[int(nx()) for _ in range(n1)] for _ in range(n1)]
act = [set() for _ in range(Q)]
for q in range(Q):
    L = int(nx())
    for _ in range(L):
        i = int(nx()); nx(); nx(); act[q].add(i)
out = open(sys.argv[2]).read().split(); p2 = 0
R = int(out[0]); p2 = 1; routes = []
for _ in range(R):
    tau = int(out[p2]); m = int(out[p2 + 1]); seq = [int(x) for x in out[p2 + 2:p2 + 2 + m]]; p2 += 2 + m
    routes.append((tau, seq))
tot = 0; split = {'rural-only': 0, 'mixed': 0, 'urban-only': 0}; ruralCustCost = 0; rows = []
for tau, seq in routes:
    cost = 0; cd = 0; stops = 0; rstops = 0; rcost = 0
    for q in range(Q):
        ds = [c for c in seq if c in act[q]]
        if not ds: continue
        tm = tau; dist = 0; pen = 0; prev = 0; urb = False
        for c in ds:
            urb |= r[c] == 1; tm += t[prev][c]; dist += d[prev][c]
            tm = max(tm, a[c]); pen += w[c] * max(0, tm - b[c]); tm += V; prev = c
        dist += d[prev][0]; k = 1 if urb else 0
        dc = S[k] + P[k] * max(0, dist - Df[k]) + pen
        cost += dc; cd += 1; stops += len(ds)
        nr = sum(1 for c in ds if r[c] == 0); rstops += nr; rcost += dc * nr / len(ds)
    nrur = sum(1 for c in seq if r[c] == 0)
    typ = 'rural-only' if nrur == len(seq) else ('urban-only' if nrur == 0 else 'mixed')
    split[typ] += cost; tot += cost; ruralCustCost += rcost
    md = sum(d[0][c] for c in seq) / len(seq) / 1000
    rows.append((cost, len(seq), nrur, cd, stops / max(1, cd), md, typ))
nrural = sum(1 for i in range(1, N + 1) if r[i] == 0)
print('%s: X %.0f, %d routes, rural customers %d of %d (%.0f%%)' % (sys.argv[1].split('/')[-1], tot, R, nrural, N, 100 * nrural / N))
for k, v in split.items(): print('  %-11s routes carry %5.1f%% of the cost' % (k, 100 * v / tot))
print('  rural customers carry %.1f%% of the cost (route-day cost split by stops)' % (100 * ruralCustCost / tot))
for row in sorted(rows, reverse=True)[:8]:
    print('    cost %10.0f  n %4d  rural %4d  car-days %3d  stops/cd %5.1f  mean d0 %6.1f km  %s' % row)
