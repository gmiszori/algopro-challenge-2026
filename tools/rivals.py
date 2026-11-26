#!/usr/bin/env python3
# Means of the last N submissions of the top teams from the public ranking server (CMS RWS: /scores, /users/,
# /sublist/<user>), total and per test, and our gap per test to the best other mean. Reading only.
# Usage: python3 tools/rivals.py [N=10] [TOP=6]      (needs the host ranking.cms.algopro.hu)
import json, statistics as st, subprocess, sys
BASE = 'https://ranking.cms.algopro.hu/'
US = 'claud8597'
n = int(sys.argv[1]) if len(sys.argv) > 1 else 10
top = int(sys.argv[2]) if len(sys.argv) > 2 else 6
get = lambda p: json.loads(subprocess.run(['curl', '-sf', '-m', '30', BASE + p], capture_output=True, check=True).stdout)  # curl: proxies
scores, users = get('scores'), get('users/')
ranked = sorted(scores, key=lambda k: -scores[k].get('utvonal', 0))[:top]
if US not in ranked:
    ranked.append(US)
M = {}
for k in ranked:
    subs = sorted(get('sublist/' + k), key=lambda x: x['time'])[-n:]
    tot = [x['score'] for x in subs]
    ex = [[float(v) for v in x['extra']] for x in subs]
    M[k] = [st.mean(e[t] for e in ex) for t in range(len(ex[0]))]
    sd = st.stdev(tot) if len(tot) > 1 else 0.0
    print(f"{users[k]['f_name'][:14]:14s} best {scores[k]['utvonal']:6.2f} | last {len(tot)}: mean {st.mean(tot):.3f} sd {sd:.3f} "
          f"median {st.median(tot):.2f} min {min(tot):.2f} max {max(tot):.2f}")
others = [k for k in ranked if k != US]
print('\ntest   us     best other  gap   (per-test means of the last submissions, 4 points each)')
for t in range(1, len(M[US])):
    bo = max(M[k][t] for k in others)
    who = users[max(others, key=lambda k: M[k][t])]['f_name'][:12]
    print(f"{t:4d} {M[US][t]:6.3f}  {bo:6.3f} {who:12s} {M[US][t] - bo:+.3f}")
