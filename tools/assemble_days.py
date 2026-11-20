#!/usr/bin/env python3
# Idea 041 pre-test: assemble one consistent solution from per-day solutions (tools/split_days.py + solver).
# Usage: python3 tools/assemble_days.py INPUT DAYDIR OUT
#   DAYDIR/dQQ.out, dQQ.map: the day solutions and the original customer ids.
# Cars of each day are matched to slots (the consistent routes) greedily by shared multi-day customers, then
# by nearness; a customer goes to its most frequent slot; a slot's sequence = mean service start time order.
# The result may be infeasible: the solver repairs it (INIT=OUT INIT_REPAIR=1).
import sys
from collections import Counter, defaultdict
sys.path.insert(0, 'tools')
from analyze import read

def main():
    I = read(sys.argv[1]); Q, T, V = I['Q'], I['T'], I['V']; t, d = I['t'], I['d']
    days = []  # per day: list of cars, each a list of (customer, service start)
    for q in range(Q):
        ids = [int(x) for x in open(f"{sys.argv[2]}/d{q:02d}.map").read().split()]
        tok = open(f"{sys.argv[2]}/d{q:02d}.out").read().split(); p = 0
        cars = []
        R = int(tok[0]); p = 1
        for _ in range(R):
            tau, m = int(tok[p]), int(tok[p + 1]); p += 2
            seq = [ids[int(x) - 1] for x in tok[p:p + m]]; p += m
            tm, prev, car = tau, 0, []
            for c in seq:
                tm = max(tm + t[prev][c], I['a'][c]); car.append((c, tm)); tm += V; prev = c
            cars.append(car)
        days.append(cars)
    multi = {c for c, n in Counter(c for cars in days for car in cars for c, _ in car).items() if n > 1}
    slot_of = defaultdict(Counter)  # customer -> slot counts
    slot_members = []  # slot -> set of customers assigned so far
    for q in sorted(range(Q), key=lambda q: -len(days[q])):
        cars = days[q]
        free = set(range(len(slot_members)))
        scored = []
        for ci, car in enumerate(cars):
            for s in range(len(slot_members)):
                shared = sum(1 for c, _ in car if c in multi and c in slot_members[s])
                near = min((d[c][x] for c, _ in car for x in list(slot_members[s])[:200]), default=10**12)
                scored.append((-shared, near, ci, s))
        scored.sort()
        done = set(); assign = {}
        for _, _, ci, s in scored:
            if ci in done or s not in free: continue
            assign[ci] = s; done.add(ci); free.discard(s)
        for ci in range(len(cars)):
            if ci not in assign:
                slot_members.append(set()); assign[ci] = len(slot_members) - 1
        for ci, car in enumerate(cars):
            for c, _ in car:
                slot_members[assign[ci]].add(c); slot_of[c][assign[ci]] += 1
    times = defaultdict(list)
    for cars in days:
        for car in cars:
            for c, s in car: times[c].append(s)
    routes = defaultdict(list)
    for c, cnt in slot_of.items():
        routes[cnt.most_common(1)[0][0]].append(c)
    out = [str(len(routes))]
    for s, cs in sorted(routes.items()):
        cs.sort(key=lambda c: sum(times[c]) / len(times[c]))
        out.append(f"{T} {len(cs)} " + " ".join(map(str, cs)))
    open(sys.argv[3], "w").write("\n".join(out) + "\n")
    print(f"{len(routes)} slots, {len(multi)} multi-day customers, "
          f"{sum(1 for c in multi if len(slot_of[c]) > 1)} split over several slots")

main()
