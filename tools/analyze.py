#!/usr/bin/env python3
# Structure of a solution: per car-day stops, km vs allowance, duration, load, waiting, lateness.
# Usage: python3 tools/analyze.py INPUT OUTPUT   (prints a summary and one line per route)
import sys
import numpy as np

def read(inp):
    tok = open(inp).read().split()
    it = iter(tok)
    nx = lambda: next(it)
    N, Q, K, C, M, V, T = (int(nx()) for _ in range(7))
    S, Df, P = [], [], []
    for _ in range(2):
        S.append(int(nx())); Df.append(int(nx())); P.append(float(nx()))
    G = int(nx())
    r = [0]*(N+1); a = [0]*(N+1); b = [0]*(N+1); w = [0]*(N+1)
    for i in range(1, N+1):
        r[i], a[i], b[i], w[i] = int(nx()), int(nx()), int(nx()), int(nx()); nx(); nx()
    n1 = N+1
    d = np.array([int(nx()) for _ in range(n1*n1)], dtype=np.int64).reshape(n1, n1)
    t = np.array([int(nx()) for _ in range(n1*n1)], dtype=np.int64).reshape(n1, n1)
    E = [dict() for _ in range(Q)]; F = [dict() for _ in range(Q)]
    for q in range(Q):
        L = int(nx())
        for _ in range(L):
            i, e, f = int(nx()), int(nx()), int(nx())
            E[q][i] = e; F[q][i] = f
    return dict(N=N, Q=Q, K=K, C=C, M=M, V=V, T=T, S=S, Df=Df, P=P, G=G, r=r, a=a, b=b, w=w, d=d, t=t, E=E, F=F)

def main():
    I = read(sys.argv[1])
    tok = open(sys.argv[2]).read().split(); p = 0
    R = int(tok[p]); p += 1
    routes = []
    for _ in range(R):
        tau, m = int(tok[p]), int(tok[p+1]); p += 2
        routes.append((tau, [int(x) for x in tok[p:p+m]])); p += m
    N, Q, C, M, V = I['N'], I['Q'], I['C'], I['M'], I['V']
    d, t = I['d'], I['t']
    rows = []
    for ri, (tau, seq) in enumerate(routes):
        for q in range(Q):
            ds = [c for c in seq if c in I['E'][q]]
            if not ds: continue
            load = sum(I['E'][q][c] for c in ds); maxl = load
            tm = tau; dist = 0; pen = 0; wait = 0; prev = 0; urb = False
            for c in ds:
                urb |= I['r'][c] == 1
                tm += t[prev][c]; dist += d[prev][c]
                if tm < I['a'][c]: wait += I['a'][c] - tm; tm = I['a'][c]
                if tm > I['b'][c]: pen += I['w'][c]*(tm - I['b'][c])
                tm += V
                load += I['F'][q][c] - I['E'][q][c]; maxl = max(maxl, load)
                prev = c
            tm += t[prev][0]; dist += d[prev][0]
            k = 1 if urb else 0
            cost = I['S'][k] + I['P'][k]*max(0, dist - I['Df'][k]) + pen
            waste = I['P'][k]*max(0, I['Df'][k] - dist)
            rows.append((ri, q, len(ds), dist, I['Df'][k], tm - tau, wait, maxl, pen, cost, waste, k))
    a = np.array(rows, dtype=float)
    X = a[:, 9].sum()
    print(f"routes {R}, car-days {len(a)} ({len(a)/Q:.1f}/day), X {X:.0f}, G/X {I['G']/X:.4f}")
    print(f"  fees {sum(I['S'][int(k)] for k in a[:,11]):.0f}, km {sum(a[:,9]) - sum(I['S'][int(k)] for k in a[:,11]) - a[:,8].sum():.0f}, pen {a[:,8].sum():.0f}, unused allowance value {a[:,10].sum():.0f}")
    stops = a[:, 2]
    print("  stops/car-day: " + " ".join(f"{lo}-{hi}:{((stops>=lo)&(stops<=hi)).sum()}" for lo, hi in [(1,1),(2,3),(4,7),(8,15),(16,31),(32,999)]))
    util = a[:, 3]/a[:, 4]
    print("  D/Dfree: " + " ".join(f"<{x}:{(util<x).sum()}" for x in [0.25, 0.5, 0.75, 1.0]) + f"  >=1.5:{(util>=1.5).sum()} >=2:{(util>=2).sum()}")
    dur = a[:, 5]/M
    print(f"  duration/M: >=0.95:{(dur>=0.95).sum()} >=0.8:{(dur>=0.8).sum()}  mean wait h {a[:,6].mean()/3600:.2f}  mean dur h {a[:,5].mean()/3600:.2f}")
    ld = a[:, 7]/C
    print(f"  maxload/C: >=0.95:{(ld>=0.95).sum()} >=0.8:{(ld>=0.8).sum()}")
    # cost of the car-days with < 25% allowance used, and the per-route day count
    low = util < 0.5
    print(f"  car-days with D < Dfree/2: {low.sum()}, their cost {a[low,9].sum():.0f} ({a[low,9].sum()/X*100:.1f}% of X)")
    per = {}
    for row in rows: per.setdefault(row[0], []).append(row)
    print("  per route: customers / days run / mean stops / binding (dur>=.95 days, load>=.95 days)")
    for ri, (tau, seq) in enumerate(routes):
        rs = per.get(ri, [])
        if not rs: continue
        print(f"    r{ri:3d} tau {tau/3600:5.2f}h n {len(seq):3d} days {len(rs):2d} stops {np.mean([x[2] for x in rs]):5.1f} "
              f"D/Df {np.mean([x[3]/x[4] for x in rs]):4.2f} dur {sum(x[5]>=0.95*M for x in rs):2d} load {sum(x[7]>=0.95*C for x in rs):2d} "
              f"wait {np.mean([x[6] for x in rs])/3600:4.1f}h urb {np.mean([x[11] for x in rs]):.2f}")

if __name__ == '__main__':
    main()
