#!/usr/bin/env python3
"""Summarise tools/compare.sh output.  Usage: python3 tools/score.py FILE
Per (binary, test): mean cost, seed sd %, mean score (local tests with a real G, read from task/<test>.in),
mean cost relative to the first binary in %. Plus the score sum over the local tests."""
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
for l in open(sys.argv[1]):
    p = l.split()
    if len(p) < 4 or not p[2].startswith('seed='): continue
    c = p[3].split('=')[1]
    if not c: continue
    b = p[0].replace('build/', ''); t = p[1]
    if b not in bins: bins.append(b)
    if t not in tests: tests.append(t)
    co[(b, t)].append(int(c))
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
