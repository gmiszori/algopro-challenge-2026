#!/usr/bin/env python3
"""Cost breakdown of a solution: where the cost goes and what limits each car-day.

Usage: tools/breakdown.py INSTANCE.in SOLUTION.out
"""
import sys


def read_instance(path):
    it = iter(open(path).read().split())
    nx = lambda: next(it)
    N, Q, K, C, M, V, T = (int(nx()) for _ in range(7))
    S, D, P = [0, 0], [0, 0], [0.0, 0.0]
    for k in range(2):
        S[k], D[k], P[k] = int(nx()), int(nx()), float(nx())
    G = float(nx())
    cust = [None] + [tuple(int(nx()) for _ in range(4)) + (float(nx()), float(nx())) for _ in range(N)]
    n1 = N + 1
    d = [[int(nx()) for _ in range(n1)] for _ in range(n1)]
    t = [[int(nx()) for _ in range(n1)] for _ in range(n1)]
    days = []
    for _ in range(Q):
        L = int(nx())
        dem = {}
        for _ in range(L):
            i, e, f = int(nx()), int(nx()), int(nx())
            dem[i] = (e, f)
        days.append(dem)
    return dict(N=N, Q=Q, K=K, C=C, M=M, V=V, T=T, S=S, D=D, P=P, G=G, cust=cust, d=d, t=t, days=days)


def main():
    I = read_instance(sys.argv[1])
    tok = open(sys.argv[2]).read().split()
    R = int(tok[0])
    pos = 1
    routes = []
    for _ in range(R):
        tau, m = int(tok[pos]), int(tok[pos + 1])
        routes.append((tau, [int(x) for x in tok[pos + 2:pos + 2 + m]]))
        pos += 2 + m
    d, t, cust, V, M, C = I['d'], I['t'], I['cust'], I['V'], I['M'], I['C']
    tot = dict(fee=0.0, over=0.0, late=0.0)
    cd = []  # per car-day records
    for ri, (tau, seq) in enumerate(routes):
        for q, dem in enumerate(I['days']):
            act = [c for c in seq if c in dem]
            if not act:
                continue
            k = 1 if any(cust[c][0] == 1 for c in act) else 0
            load = sum(dem[c][0] for c in act)
            maxload = load
            prev, now, dist, wait, late, nlate = 0, tau, 0, 0, 0.0, 0
            for c in act:
                now += t[prev][c]
                dist += d[prev][c]
                a, b, w = cust[c][1], cust[c][2], cust[c][3]
                if now < a:
                    wait += a - now
                    now = a
                if now > b:
                    late += w * (now - b)
                    nlate += 1
                now += V
                load += dem[c][1] - dem[c][0]
                maxload = max(maxload, load)
                prev = c
            now += t[prev][0]
            dist += d[prev][0]
            dur = now - tau
            over = I['P'][k] * max(0, dist - I['D'][k])
            tot['fee'] += I['S'][k]
            tot['over'] += over
            tot['late'] += late
            cd.append(dict(r=ri, q=q, k=k, n=len(act), dist=dist, dur=dur, wait=wait, late=late, nlate=nlate,
                           load=maxload, over=over))
    X = tot['fee'] + tot['over'] + tot['late']
    print(f"cost {X:.0f}  G {I['G']:.0f}  G/X {I['G'] / X if I['G'] else 0:.4f}  routes {R}  car-days {len(cd)}")
    for key in ('fee', 'over', 'late'):
        print(f"  {key:5s} {tot[key]:14.0f}  {100 * tot[key] / X:5.1f}%")
    n = len(cd)
    for k in (0, 1):
        sub = [c for c in cd if c['k'] == k]
        if sub:
            print(f"  tariff {k}: {len(sub)} car-days, mean stops {sum(c['n'] for c in sub) / len(sub):.1f}, "
                  f"mean dist {sum(c['dist'] for c in sub) / len(sub):.0f} (D{k} {I['D'][k]}), "
                  f"over>0 {sum(c['over'] > 0 for c in sub)}, fees {I['S'][k] * len(sub)}, "
                  f"overtime {sum(c['over'] for c in sub):.0f}, waiting {sum(c['wait'] for c in sub) / len(sub):.0f} s")
    print(f"  duration/M: mean {sum(c['dur'] for c in cd) / n / M:.2f}, >0.9: {sum(c['dur'] > 0.9 * M for c in cd)}, "
          f">0.99: {sum(c['dur'] > 0.99 * M for c in cd)}")
    print(f"  load/C: mean {sum(c['load'] for c in cd) / n / C:.2f}, >0.9: {sum(c['load'] > 0.9 * C for c in cd)}")
    tw = sum(c['wait'] for c in cd)
    print(f"  waiting: {tw / n:.0f} s per car-day ({100 * tw / sum(c['dur'] for c in cd):.1f}% of duration)")
    print(f"  late stops: {sum(c['nlate'] for c in cd)} of {sum(c['n'] for c in cd)}")
    hist = {}
    for c in cd:
        b = min(c['n'], 20)
        hist[b] = hist.get(b, 0) + 1
    print("  stops per car-day: " + " ".join(f"{b}:{hist[b]}" for b in sorted(hist)))
    rd = {}
    for c in cd:
        rd[c['r']] = rd.get(c['r'], 0) + 1
    print(f"  days per route: mean {sum(rd.values()) / R:.1f} of {I['Q']}, "
          f"routes on all days {sum(v == I['Q'] for v in rd.values())}")


main()
