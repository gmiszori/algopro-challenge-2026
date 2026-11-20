#!/usr/bin/env python3
# Cuts an instance into Q single-day instances (idea 039, the per-day relaxation of the consistency constraint).
# Usage: python3 tools/split_days.py INPUT OUTDIR   -> OUTDIR/dQQ.in (only that day's customers, renumbered;
# K = min(K, n); everything else copied) and OUTDIR/dQQ.map (the original ids, one per line)
import os
import sys

def main():
    tok = open(sys.argv[1]).read().split()
    out = sys.argv[2]
    os.makedirs(out, exist_ok=True)
    p = 0
    def take(k):
        nonlocal p
        v = tok[p:p + k]; p += k
        return v
    N, Q, K, C, M, V, T = (int(x) for x in take(7))
    tar0, tar1, G = take(3), take(3), take(1)[0]
    cust = [take(6) for _ in range(N)]
    n1 = N + 1
    d = take(n1 * n1)
    t = take(n1 * n1)
    for q in range(Q):
        L = int(take(1)[0])
        rows = [take(3) for _ in range(L)]
        ids = [0] + [int(r[0]) for r in rows]
        n = L
        lines = [f"{n} 1 {min(K, n)} {C} {M} {V} {T}", " ".join(tar0), " ".join(tar1), G]
        lines += [" ".join(cust[i - 1]) for i in ids[1:]]
        for mat in (d, t):
            for i in ids:
                lines.append(" ".join(mat[i * n1 + j] for j in ids))
        lines.append(str(L))
        lines += [f"{k + 1} {r[1]} {r[2]}" for k, r in enumerate(rows)]
        open(f"{out}/d{q:02d}.in", "w").write("\n".join(lines) + "\n")
        open(f"{out}/d{q:02d}.map", "w").write("\n".join(map(str, ids[1:])) + "\n")

main()
