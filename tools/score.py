#!/usr/bin/env python3
"""Summarise tools/compare.sh output.  Usage: python3 tools/score.py FILE [--ref BIN] [--pairs]
Per (binary, test): mean cost, seed sd %, mean score (local tests with a real G, read from task/<test>.in),
mean cost relative to the first binary in %. Plus the score sum over the local tests.
Then the paired comparison against the first binary (same test and seed): mean of the per-seed cost change in %
with its standard error, t = mean / se, the iteration ratio and the worst seed; a pooled row per binary (mean of
the per-test changes, with the best and worst per-test t). --ref picks the reference binary, --pairs also compares
every variant with every other one. |t| >= 2 is a signal, below that it is noise."""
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
def paired(b0, b):
    """Per test: list of per-seed % changes of b vs b0, and the iteration ratio."""
    out = {}
    for t in tests:
        d = []; ib = ia = 0
        for (bb, tt, sd), (c, it) in bySeed.items():
            if bb != b or tt != t or (b0, t, sd) not in bySeed: continue
            c0, it0 = bySeed[(b0, t, sd)]
            d.append((c / c0 - 1) * 100); ib += it; ia += it0
        if len(d) >= 2: out[t] = (d, ib / ia if ia else 0)
    return out
def stat(d):
    n = len(d); m = sum(d) / n; se = math.sqrt(sum((x - m) ** 2 for x in d) / (n - 1) / n)
    return n, m, se, (m / se if se > 0 else 0.0)
def report(b0, others):
    print('\npaired vs %s:' % b0)
    print('%-24s %-24s %4s %9s %7s %6s %7s %8s' % ('binary', 'test', 'n', 'change%', 'se%', 't', 'iters', 'worst%'))
    pooled = {}
    for t in tests:
        for b in others:
            r = paired(b0, b).get(t)
            if not r: continue
            n, m, se, tv = stat(r[0])
            print('%-24s %-24s %4d %+9.2f %7.2f %+6.1f %7s %+8.2f' % (b, t, n, m, se, tv,
                  'x%.2f' % r[1] if r[1] else '-', max(r[0])))
            pooled.setdefault(b, []).append((m, se, tv))
    # pooled over tests: mean of the per-test mean changes, se from the per-test se (independent tests)
    print('%-24s %5s %9s %7s %6s %8s %8s' % ('pooled', 'tests', 'change%', 'se%', 't', 'best t', 'worst t'))
    for b in others:
        v = pooled.get(b)
        if not v: continue
        T = len(v); m = sum(x[0] for x in v) / T; se = math.sqrt(sum(x[1] ** 2 for x in v)) / T
        print('%-24s %5d %+9.2f %7.2f %+6.1f %+8.1f %+8.1f' % (b, T, m, se, m / se if se > 0 else 0.0,
              min(x[2] for x in v), max(x[2] for x in v)))
args = sys.argv[2:]
ref = bins[0]
if '--ref' in args: ref = args[args.index('--ref') + 1].replace('build/', '')
if len(bins) > 1:
    report(ref, [b for b in bins if b != ref])
    if '--pairs' in args:  # every variant against every other one (same seeds), not only against the reference
        rest = [b for b in bins if b != ref]
        for i, b0 in enumerate(rest[:-1]):
            report(b0, rest[i + 1:])
