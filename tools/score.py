#!/usr/bin/env python3
"""Summarise tools/compare.sh output.  Usage: python3 tools/score.py FILE
Per (binary, test): mean cost, seed sd %, mean score (local tests with a real G, read from task/<test>.in),
mean cost relative to the first binary in %. Plus the score sum over the local tests.
Then the paired comparison against the first binary (same test and seed): mean of the per-seed cost change in %
with its standard error, t = mean / se, and the iteration ratio. |t| >= 2 is a signal, below that it is noise."""
import sys, os, math, collections
root = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
def G(t):
    p = os.path.join(root, 'task', t + '.in')
    if not os.path.exists(p): return None
    with open(p) as f:
        for _ in range(4): l = f.readline()
    g = int(l)
    return g if g > 1 else None
co = collections.defaultdict(list); bins = []; tests = []
bySeed = {}  # (binary, test, seed) -> (cost, iterations)
for l in open(sys.argv[1]):
    p = l.split()
    if len(p) < 4 or not p[2].startswith('seed='): continue
    c = p[3].split('=')[1]
    if not c: continue
    b = p[0].replace('build/', ''); t = p[1]
    if b not in bins: bins.append(b)
    if t not in tests: tests.append(t)
    co[(b, t)].append(int(c))
    it = p[4].split('=')[1] if len(p) > 4 and p[4].startswith('iters=') else ''
    bySeed[(b, t, p[2])] = (int(c), int(it) if it else 0)
print('%-24s %-24s %14s %6s %8s %8s' % ('binary', 'test', 'mean cost', 'sd%', 'score', 'rel%'))
tot = collections.defaultdict(float); anyG = False
for t in tests:
    g = G(t)
    for b in bins:
        cs = co.get((b, t))
        if not cs: continue
        m = sum(cs) / len(cs); sd = math.sqrt(sum((x - m) ** 2 for x in cs) / len(cs)) / m * 100
        sc = sum(min(1, (g / x) ** 3) for x in cs) / len(cs) if g else None
        if sc is not None: tot[b] += sc; anyG = True
        base = co.get((bins[0], t)); rel = (m / (sum(base) / len(base)) - 1) * 100 if base else float('nan')
        print('%-24s %-24s %14.0f %6.2f %8s %+8.2f' % (b, t, m, sd, '%.4f' % sc if sc is not None else '-', rel))
if anyG:
    for b in bins: print('score sum %-24s %.4f' % (b, tot[b]))
if len(bins) > 1:
    print('\npaired vs %s:' % bins[0])
    print('%-24s %-24s %4s %9s %7s %6s %7s' % ('binary', 'test', 'n', 'change%', 'se%', 't', 'iters'))
    for t in tests:
        for b in bins[1:]:
            d = []; ib = ia = 0
            for (bb, tt, sd), (c, it) in bySeed.items():
                if bb != b or tt != t or (bins[0], t, sd) not in bySeed: continue
                c0, it0 = bySeed[(bins[0], t, sd)]
                d.append((c / c0 - 1) * 100); ib += it; ia += it0
            n = len(d)
            if n < 2: continue
            m = sum(d) / n; se = math.sqrt(sum((x - m) ** 2 for x in d) / (n - 1) / n)
            print('%-24s %-24s %4d %+9.2f %7.2f %+6.1f %7s' % (b, t, n, m, se, m / se if se > 0 else 0.0,
                                                           'x%.2f' % (ib / ia) if ia else '-'))
