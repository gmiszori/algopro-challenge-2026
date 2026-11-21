#!/usr/bin/env python3
"""Write a sub-instance with only the rural (r=0) or urban (r=1) customers, renumbered (diagnosis tool).

usage: subinst.py IN OUT rural|urban [K]
The id map (new -> old) goes to OUT.map, one old id per line.
"""
import sys

src, dst, which = sys.argv[1], sys.argv[2], sys.argv[3]
kOverride = int(sys.argv[4]) if len(sys.argv) > 4 else None
tok = open(src).read().split()
p = 0


def nxt(n=1):
    global p
    r = tok[p:p + n]
    p += n
    return r


N, Q, K, C, M, V, T = map(int, nxt(7))
s0 = nxt(3)
s1 = nxt(3)
G = nxt(1)
cust = [nxt(6) for _ in range(N)]
want = '0' if which == 'rural' else '1'
keep = [i + 1 for i in range(N) if cust[i][0] == want]
idx = [0] + keep
newId = {old: new for new, old in enumerate(idx)}
d = [nxt(N + 1) for _ in range(N + 1)]
t = [nxt(N + 1) for _ in range(N + 1)]
days = []
for _ in range(Q):
    L = int(nxt(1)[0])
    rows = [nxt(3) for _ in range(L)]
    days.append([r for r in rows if int(r[0]) in newId])
n = len(keep)
k = kOverride if kOverride else (n if K == N else K)
with open(dst, 'w') as f:
    f.write(f"{n} {Q} {k} {C} {M} {V} {T}\n{' '.join(s0)}\n{' '.join(s1)}\n{G[0]}\n")
    for i in keep:
        f.write(' '.join(cust[i - 1]) + '\n')
    for m in (d, t):
        for i in idx:
            row = m[i]
            f.write(' '.join(row[j] for j in idx) + '\n')
    for rows in days:
        f.write(f"{len(rows)}\n")
        for r in rows:
            f.write(f"{newId[int(r[0])]} {r[1]} {r[2]}\n")
with open(dst + '.map', 'w') as f:
    f.write('\n'.join(map(str, keep)) + '\n')
print(f"{dst}: {n} customers, K {k}, days with demand {sum(1 for r in days if r)} of {Q}")
