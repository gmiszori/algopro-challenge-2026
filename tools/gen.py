#!/usr/bin/env python3
"""Random instance generator in the statement's input format (idea 017).
Usage: python3 tools/gen.py --n 830 --q 37 --k N --urban 0.9 --spread normal --windows standard \
           --visits frequent --seed 17 -o gen/x.in
Deterministic for a given argument set. G is written as 1 (generated instances: compare costs only).
"""
import argparse, sys
import numpy as np


def speed_kmh(d_m):
    return 35.0 + 50.0 * (1.0 - np.exp(-d_m / 40000.0))


def floyd(m):
    for k in range(m.shape[0]):
        np.minimum(m, m[:, k, None] + m[None, k, :], out=m)
    return m


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--n', type=int, required=True)
    ap.add_argument('--q', type=int, required=True)
    ap.add_argument('--k', default='N')
    ap.add_argument('--urban', type=float, default=0.5)
    ap.add_argument('--spread', choices=['normal', 'scattered', 'grouped'], default='normal')
    ap.add_argument('--windows', choices=['standard', 'many', 'afternoon', 'unique', 'morning', 'nested'], default='standard',
                    help='idea 237: unique = many, but minute-level (every window its own); morning = starts 7-12 h, 2-6 h wide;'
                         ' nested = starts 7:30-9:30, 2-4 h wide (both minute-level, little waiting)')
    ap.add_argument('--visits', choices=['rare', 'frequent'], default='frequent')
    ap.add_argument('--model', choices=['v1', 'real'], default='v1',
                    help='real (idea 089): visits, demands and priorities modelled on t06/t12/t18/t24')
    ap.add_argument('--daily', type=float, default=0.25, help='real model, non-rare visits: share of daily customers')
    ap.add_argument('--villages', type=float, default=0,
                    help='idea 107: mean rural village size (0 = off); rural customers sit within ~300 m of a village')
    ap.add_argument('--city-sd', type=float, default=8000, help='idea 107: urban spread sd (m); the cap scales with it (25 km at 8 km)')
    ap.add_argument('--urban-r', choices=['normal', 'real'], default='normal',
                    help='idea 132: real = log-normal urban radius (median 13 km, sigma 0.84, cap 85 km) like the '
                         'urban customers of t06/t12/t18 (Pest county reaches ~80 km)')
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('-o', '--output')
    a = ap.parse_args()
    rng = np.random.default_rng(a.seed)
    N, Q = a.n, a.q
    K = N if a.k == 'N' else (max(N // 40, 10) if a.k == 'small' else int(a.k))
    C, V, T = 1000, 300, 9000
    M = 36000 if a.windows == 'afternoon' else 46800

    # ---- positions (metres), redraw customers whose singleton route is infeasible
    urban = rng.random(N) < a.urban
    nclu = int(rng.integers(5, 11))
    ang = rng.uniform(0, 2 * np.pi, nclu)
    # grouped (judge tests 14, 19: "the rural customers in groups, closer to the depot"): clusters at 35-90 km
    rad = rng.uniform(35000, 90000, nclu) if a.spread == 'grouped' else rng.uniform(40000, 250000, nclu)
    centers = np.stack([rad * np.cos(ang), rad * np.sin(ang)], 1)
    csd = rng.uniform(5000, 15000, nclu)

    def draw(is_urban):
        if is_urban and a.urban_r == 'real':
            while True:
                rr = rng.lognormal(np.log(13000), 0.84)
                if rr <= 85000:
                    th = rng.uniform(0, 2 * np.pi)
                    return np.array([rr * np.cos(th), rr * np.sin(th)])
        if is_urban:
            while True:
                p = rng.normal(0, a.city_sd, 2)
                if np.hypot(*p) <= 25000 * a.city_sd / 8000:
                    return p
        if a.spread == 'scattered':
            while True:
                p = np.array([rng.uniform(-200000, 200000), rng.uniform(-150000, 150000)])
                if np.hypot(*p) >= 25000:
                    return p
        if a.spread != 'grouped' and rng.random() < 0.1:
            th = rng.uniform(0, 2 * np.pi); r = rng.uniform(30000, 250000)
            return np.array([r * np.cos(th), r * np.sin(th)])
        c = rng.integers(nclu)
        return centers[c] + rng.normal(0, csd[c], 2)

    def feasible(p):
        e = np.hypot(*p)
        dm = 1.26 * 1.15 * e                 # upper bound of the depot leg
        t = dm / (speed_kmh(dm) / 3.6)
        return 2 * t + V <= M

    pos = np.zeros((N + 1, 2))
    if a.villages > 0:  # idea 107: real tests have rural villages (t24: median nearest neighbour 0.33 km)
        nv = max(1, int(round((~urban).sum() / a.villages)))
        vc = []
        for _ in range(nv):
            while True:
                p = draw(False)
                if feasible(p * 1.02 + 1000):
                    break
            vc.append(p)
        vw = rng.lognormal(0, 1.0, nv)
        vw /= vw.sum()
    for i in range(N):
        while True:
            if a.villages > 0 and not urban[i]:
                p = vc[int(rng.choice(nv, p=vw))] + rng.normal(0, 300, 2)
            else:
                p = draw(urban[i])
            if feasible(p):
                break
        pos[i + 1] = p
    pos = np.round(pos)
    ur = np.concatenate([[False], urban])

    # ---- distances
    diff = pos[:, None, :] - pos[None, :, :]
    eu = np.hypot(diff[..., 0], diff[..., 1])
    u = rng.uniform(0.0, 0.15, (N + 1, N + 1))
    d = np.rint(1.26 * eu * (1 + u)).astype(np.int64)
    np.fill_diagonal(d, 0)
    floyd(d)
    # ---- times
    v = speed_kmh(d.astype(np.float64))
    uu = ur[:, None] & ur[None, :]
    v = np.where(uu, rng.uniform(25, 35, (N + 1, N + 1)), v)
    t = np.rint(d / (v / 3.6)).astype(np.int64)
    np.fill_diagonal(t, 0)
    floyd(t)
    assert (t[0, 1:] + V + t[1:, 0] <= M).all()

    # ---- windows
    H = 3600
    if a.windows == 'standard':
        aa = np.where(urban, 8.0, 8.0); bb = np.where(urban, 11.0, 14.0)
        alts = [(5, 7), (6, 7), (7, 8), (7, 9), (8, 9), (8, 10), (7.5, 11), (9, 10)]
        sel = rng.random(N) < 0.08
        ch = rng.integers(len(alts), size=N)
        for i in np.nonzero(sel)[0]:
            aa[i], bb[i] = alts[ch[i]]
    elif a.windows == 'many':
        aa = rng.integers(0, 19, N) * 0.5 + 6.0
        bb = aa + rng.integers(2, 11, N) * 0.5
    elif a.windows == 'unique':
        aa = rng.uniform(6.0, 15.0, N)
        bb = aa + rng.uniform(1.0, 5.5, N)
    elif a.windows == 'morning':
        aa = rng.uniform(7.0, 12.0, N)
        bb = aa + rng.uniform(2.0, 6.0, N)
    elif a.windows == 'nested':
        aa = rng.uniform(7.5, 9.5, N)
        bb = aa + rng.uniform(2.0, 4.0, N)
    else:
        aa = rng.uniform(12, 16, N)
        bb = aa + rng.uniform(2, 4, N)
        aa = np.rint(aa * 2) / 2; bb = np.rint(bb * 2) / 2
    aa = np.rint(aa * H).astype(int); bb = np.rint(bb * H).astype(int)
    w = np.rint(np.exp(rng.uniform(np.log(3), np.log(155), N))).astype(int)

    # ---- visits: act[q] = list of customers (0-based)
    active = np.zeros((Q, N), dtype=bool)
    if a.model == 'real':
        # Real tests (t06/t24 frequent, t12/t18 rare): frequent = 20-28% daily customers (larger, day-varying demand,
        # higher priority) + customers on round(j * Q / 13) random days (j = 1 for ~60%); rare = one visit for ~70%,
        # 2 .. Q/2 random days for the rest. Sparse demands are small and stable; 2-6% of visits pick up 340-480.
        daily = np.zeros(N, dtype=bool)
        if a.visits == 'rare':
            for i in range(N):
                cnt = 1 if rng.random() < 0.7 else int(rng.integers(2, max(3, Q // 2 + 2)))
                active[rng.choice(Q, cnt, replace=False), i] = True
        else:
            daily = rng.random(N) < a.daily
            jp = np.array([0.62, 0.19, 0.08, 0.02, 0.02, 0.012, 0.012, 0.012, 0.012, 0.006, 0.008, 0.01])
            jp = jp / jp.sum()
            for i in range(N):
                if daily[i]:
                    active[:, i] = True
                    continue
                j = int(rng.choice(np.arange(1, 13), p=jp))
                cnt = max(1, min(Q - 1, int(round(j * Q / 13))))
                active[rng.choice(Q, cnt, replace=False), i] = True
        base = np.exp(rng.normal(np.log(2.5), 0.9, N))
        Es = base[None, :] * np.exp(rng.normal(0, 0.2, (Q, N)))
        Ed = np.exp(rng.normal(np.log(8), 1.2, (Q, N)))
        E = np.minimum(300, np.maximum(1, np.rint(np.where(daily[None, :], Ed, Es)))).astype(int)
        F = np.where((rng.random((Q, N)) < 0.03) & ~daily[None, :], rng.integers(340, 481, (Q, N)), 0)
        w = np.maximum(1, np.rint(np.where(daily, np.exp(rng.normal(np.log(35), 0.6, N)),
                                            np.exp(rng.normal(np.log(10), 0.6, N))))).astype(int)
    elif a.visits == 'rare':
        for i in range(N):
            if rng.random() < 0.7:
                cnt = 1
            else:
                cnt = int(rng.integers(2, min(17, Q) + 1))
            active[rng.choice(Q, cnt, replace=False), i] = True
    else:
        per = rng.choice([3, 6, 9, 13], size=N, p=[0.45, 0.25, 0.15, 0.15])
        for i in range(N):
            ph = int(rng.integers(per[i]))
            active[ph::per[i], i] = True
    assert active.any(axis=0).all()
    if a.model != 'real':
        E = np.minimum(300, np.maximum(1, np.rint(rng.lognormal(np.log(15) - 0.5, 1.0, (Q, N))))).astype(int)
        F = np.where(rng.random((Q, N)) < 0.02, rng.integers(50, 481, (Q, N)), 0)

    # ---- tariffs
    S0, D0, P0 = 100000, int(rng.integers(215000, 274001)), round(rng.uniform(0.416, 0.433), 3)
    S1, D1, P1 = int(rng.integers(43700, 53401)), int(rng.integers(87000, 106001)), round(rng.uniform(0.449, 0.473), 3)

    out = open(a.output, 'w') if a.output else sys.stdout
    w_ = out.write
    w_(f"{N} {Q} {K} {C} {M} {V} {T}\n{S0} {D0} {P0:.3f}\n{S1} {D1} {P1:.3f}\n1\n")
    for i in range(N):
        w_(f"{int(urban[i])} {aa[i]} {bb[i]} {w[i]} {int(pos[i+1,0])} {int(pos[i+1,1])}\n")
    np.savetxt(out, d, fmt='%d')
    np.savetxt(out, t, fmt='%d')
    for q in range(Q):
        idx = np.nonzero(active[q])[0]
        w_(f"{len(idx)}\n")
        if len(idx):
            np.savetxt(out, np.stack([idx + 1, E[q, idx], F[q, idx]], 1), fmt='%d')
    if a.output:
        out.close()


if __name__ == '__main__':
    main()
