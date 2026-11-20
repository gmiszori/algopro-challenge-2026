// AlgoPro Challenge 2026 - utvonal (route planning).
// Single-file submission: reads the instance from stdin, writes the routes to stdout.
// Build (judge): g++ -DEVAL -std=c++20 -xc++ -O2 -pipe -static -s -o utvonal utvonal.cpp -lm
// Without EVAL, debug information goes to stderr.
#include <bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------- timer

static const auto START = chrono::steady_clock::now();
static double elapsed() { return chrono::duration<double>(chrono::steady_clock::now() - START).count(); }
static const double TIME_LIMIT = 9.0;  // the judge limit is 10 s

#ifdef EVAL
#define DBG(...) ((void)0)
#else
#define DBG(...) fprintf(stderr, __VA_ARGS__)
#endif

// ---------------------------------------------------------------- input

static char *buf;
static size_t bufLen, bufPos;

static void readAll() {
    size_t cap = 1 << 25;
    buf = (char *)malloc(cap);
    bufLen = 0;
    size_t r;
    while ((r = fread(buf + bufLen, 1, cap - bufLen, stdin)) > 0) {
        bufLen += r;
        if (bufLen == cap) {
            cap *= 2;
            buf = (char *)realloc(buf, cap);
        }
    }
    bufPos = 0;
}

static void skipSpace() {
    while (bufPos < bufLen && isspace((unsigned char)buf[bufPos])) bufPos++;
}

static long long readInt() {
    skipSpace();
    bool neg = false;
    if (bufPos < bufLen && (buf[bufPos] == '-' || buf[bufPos] == '+')) neg = buf[bufPos++] == '-';
    long long v = 0;
    while (bufPos < bufLen && isdigit((unsigned char)buf[bufPos])) v = v * 10 + (buf[bufPos++] - '0');
    return neg ? -v : v;
}

// P is given as a 32-bit float: parse it with strtof, then use it as a double.
static double readFloat() {
    skipSpace();
    size_t s = bufPos;
    while (bufPos < bufLen && !isspace((unsigned char)buf[bufPos])) bufPos++;
    string tok(buf + s, buf + bufPos);
    return (double)strtof(tok.c_str(), nullptr);
}

// ---------------------------------------------------------------- instance

static int N, Q, K, C, M, V, T;
static long long S[2], Dfree[2];
static double P[2];
static long long G;
static vector<int> rcat, A, B, W;           // index 0 = depot
static vector<int> dist, ttime;             // (N+1)^2, row-major
static vector<vector<int>> E, F;            // E[q][i], F[q][i]
static vector<uint64_t> activeMask;         // bit q set if customer i has demand on day q
static vector<vector<int>> daysOf;          // daysOf[i] = days where i is active

static inline int D(int i, int j) { return dist[(size_t)i * (N + 1) + j]; }
static inline int TT(int i, int j) { return ttime[(size_t)i * (N + 1) + j]; }

static void readInput() {
    readAll();
    N = readInt(); Q = readInt(); K = readInt(); C = readInt(); M = readInt(); V = readInt(); T = readInt();
    for (int k = 0; k < 2; k++) {
        S[k] = readInt();
        Dfree[k] = readInt();
        P[k] = readFloat();
    }
    G = readInt();
    rcat.assign(N + 1, 0); A.assign(N + 1, 0); B.assign(N + 1, 0); W.assign(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        rcat[i] = readInt(); A[i] = readInt(); B[i] = readInt(); W[i] = readInt();
        readInt(); readInt();  // coordinates: informational only
    }
    size_t n1 = N + 1;
    dist.resize(n1 * n1);
    ttime.resize(n1 * n1);
    for (auto &x : dist) x = readInt();
    for (auto &x : ttime) x = readInt();
    E.assign(Q, vector<int>(N + 1, 0));
    F.assign(Q, vector<int>(N + 1, 0));
    activeMask.assign(N + 1, 0);
    daysOf.assign(N + 1, {});
    for (int q = 0; q < Q; q++) {
        int L = readInt();
        for (int k = 0; k < L; k++) {
            int i = readInt();
            E[q][i] = readInt();
            F[q][i] = readInt();
            if (E[q][i] + F[q][i] > 0) activeMask[i] |= 1ULL << q;
        }
    }
    for (int i = 1; i <= N; i++)
        for (int q = 0; q < Q; q++)
            if (activeMask[i] >> q & 1) daysOf[i].push_back(q);
    free(buf);
}

// ---------------------------------------------------------------- route evaluator

static const double INF = 1e30;
static const long long NEG = LLONG_MIN / 4;

// Pass 1 of a day evaluation, independent of tau. With waiting, the return time is max(tau + Dq, Eq):
// every leg is x -> max(x + t, a) + V, and compositions keep this form. Checks capacity and Dq <= M.
// Returns false if the day is infeasible for every tau; otherwise sets Eq (NEG for an empty day).
static bool dayPass1(const int *seq, int len, int q, long long &Eq) {
    Eq = NEG;
    if (len == 0) return true;
    const vector<int> &e = E[q], &f = F[q];
    long long load = 0;
    for (int k = 0; k < len; k++) load += e[seq[k]];
    if (load > C) return false;
    long long c1 = 0, c2 = NEG;
    int prev = 0;
    for (int k = 0; k < len; k++) {
        int j = seq[k];
        int t = TT(prev, j);
        c1 += t;
        c2 = max(c2 + t, (long long)A[j]) + V;
        c1 += V;
        load += f[j] - e[j];
        if (load > C) return false;
        prev = j;
    }
    c1 += TT(prev, 0);
    c2 += TT(prev, 0);
    if (c1 > M) return false;
    Eq = c2;
    return true;
}

// Smallest feasible tau for a day with return-time constant Eq.
static inline long long tauLow(long long Eq) { return Eq == NEG ? T : max((long long)T, Eq - M); }

// Pass 2: cost of one route on one day at departure time tau (0 for an empty day). Assumes pass 1 succeeded
// and tau >= tauLow(Eq), so no constraint is checked here.
static double dayCost(long long tau, const int *seq, int len, int q) {
    if (len == 0) return 0.0;
    bool urban = false;
    long long tm = tau, d = 0, pen = 0;
    int prev = 0;
    for (int k = 0; k < len; k++) {
        int j = seq[k];
        urban |= rcat[j] == 1;
        tm += TT(prev, j);
        d += D(prev, j);
        if (tm < A[j]) tm = A[j];
        if (tm > B[j]) pen += (long long)W[j] * (tm - B[j]);
        tm += V;
        prev = j;
    }
    d += D(prev, 0);
    int k = urban ? 1 : 0;
    return (double)S[k] + P[k] * (double)max(0LL, d - Dfree[k]) + (double)pen;
}

struct Route {
    int tau;
    vector<int> seq;
};

// Optimal tau and total cost of a sequence over all days; cost INF if infeasible.
static double routeCost(const vector<int> &seq, int &tauOut) {
    vector<vector<int>> ds(Q);
    for (int c : seq)
        for (int q : daysOf[c]) ds[q].push_back(c);
    long long tau = T;
    for (int q = 0; q < Q; q++) {
        long long Eq;
        if (!dayPass1(ds[q].data(), (int)ds[q].size(), q, Eq)) return INF;
        tau = max(tau, tauLow(Eq));
    }
    double total = 0;
    for (int q = 0; q < Q; q++) total += dayCost(tau, ds[q].data(), (int)ds[q].size(), q);
    tauOut = (int)tau;
    return total;
}

// Cost of a solution at the given taus (used for the final report); INF if infeasible.
static double solutionCost(const vector<Route> &routes) {
    double total = 0;
    for (auto &r : routes) {
        int tau = 0;
        double c = routeCost(r.seq, tau);
        if (c >= INF || tau > r.tau) return INF;
        vector<vector<int>> ds(Q);
        for (int x : r.seq)
            for (int q : daysOf[x]) ds[q].push_back(x);
        for (int q = 0; q < Q; q++) total += dayCost(r.tau, ds[q].data(), (int)ds[q].size(), q);
    }
    return total;
}

// ---------------------------------------------------------------- fallback: singletons

static bool singletonsFeasible() {
    if (K < N) return false;
    for (int i = 1; i <= N; i++)
        if (TT(0, i) + V + TT(i, 0) > M) return false;
    return true;
}

static vector<Route> singletons() {
    vector<Route> routes;
    for (int i = 1; i <= N; i++) routes.push_back({max(T, A[i] - TT(0, i)), {i}});
    return routes;
}

// ---------------------------------------------------------------- construction: cheapest insertion

// Per-route state: the sequence, for every day the subsequence of that day's active customers (dayseq[q]),
// its return-time constant (Eq[q]) and its cost at the current tau (dcost[q]).
struct GRoute {
    long long tau;
    vector<int> seq;
    vector<vector<int>> dayseq;
    vector<long long> Eq;
    vector<double> dcost;
    double total;
};

// Recomputes everything from seq. Returns false if the route is infeasible.
static bool rebuild(GRoute &r) {
    r.dayseq.assign(Q, {});
    r.Eq.assign(Q, NEG);
    r.dcost.assign(Q, 0.0);
    for (int c : r.seq)
        for (int q : daysOf[c]) r.dayseq[q].push_back(c);
    r.tau = T;
    for (int q = 0; q < Q; q++) {
        if (!dayPass1(r.dayseq[q].data(), (int)r.dayseq[q].size(), q, r.Eq[q])) return false;
        r.tau = max(r.tau, tauLow(r.Eq[q]));
    }
    r.total = 0;
    for (int q = 0; q < Q; q++) {
        r.dcost[q] = dayCost(r.tau, r.dayseq[q].data(), (int)r.dayseq[q].size(), q);
        r.total += r.dcost[q];
    }
    return true;
}

// Cheapest insertion of customer c into route r. Returns the cost increase (INF if no feasible position or
// nothing below `bound`) and the position in bestP.
// Inserting at position p of the full sequence means inserting at slot cnt[q] of each day q of c. Each
// (day, slot) is simulated at most once for pass 1 and once per tau for pass 2 (slot cache).
static double bestInsertInRoute(const GRoute &r, int c, double bound, int &bestP) {
    static vector<int> tmp, cnt, off;
    static vector<char> slotState;  // 0 unknown, 1 feasible, 2 infeasible
    static vector<long long> slotE, slotTau;
    static vector<double> slotCost;
    static vector<pair<long long, double>> restMemo;  // (tau, cost of the days where c is inactive)
    const vector<int> &cd = daysOf[c];
    const int nd = (int)cd.size();
    cnt.assign(Q, 0);
    off.resize(nd + 1);
    off[0] = 0;
    for (int k = 0; k < nd; k++) off[k + 1] = off[k] + (int)r.dayseq[cd[k]].size() + 1;
    slotState.assign(off[nd], 0);
    slotE.resize(off[nd]);
    slotTau.assign(off[nd], -1);
    slotCost.resize(off[nd]);
    restMemo.clear();
    auto build = [&](int k, int slot) {
        const vector<int> &ds = r.dayseq[cd[k]];
        tmp.assign(ds.begin(), ds.begin() + slot);
        tmp.push_back(c);
        tmp.insert(tmp.end(), ds.begin() + slot, ds.end());
    };
    int m = (int)r.seq.size();
    double best = INF;
    bestP = -1;
    // tau lower bound from the days on which c is inactive, and their cost at the current tau
    long long tauRest = T;
    double restCur = 0;
    for (int q = 0; q < Q; q++) {
        if (activeMask[c] >> q & 1) continue;
        tauRest = max(tauRest, tauLow(r.Eq[q]));
        restCur += r.dcost[q];
    }
    for (int p = 0; p <= m; p++) {
        if (p > 0) {
            int prevC = r.seq[p - 1];
            for (int q : daysOf[prevC]) cnt[q]++;
            if ((activeMask[prevC] & activeMask[c]) == 0) continue;  // same day sequences as position p - 1
        }
        double lim = min(bound, best);
        // pass 1 on c's days
        long long tau = tauRest;
        bool ok = true;
        for (int k = 0; k < nd; k++) {
            int idx = off[k] + cnt[cd[k]];
            if (slotState[idx] == 0) {
                build(k, cnt[cd[k]]);
                slotState[idx] = dayPass1(tmp.data(), (int)tmp.size(), cd[k], slotE[idx]) ? 1 : 2;
            }
            if (slotState[idx] == 2) {
                ok = false;
                break;
            }
            tau = max(tau, tauLow(slotE[idx]));
        }
        if (!ok) continue;
        // cost of the other days at the new tau (tau never decreases on insertion)
        double rest;
        if (tau == r.tau) {
            rest = restCur;
        } else {
            rest = -1;
            for (auto &pm : restMemo)
                if (pm.first == tau) rest = pm.second;
            if (rest < 0) {
                rest = 0;
                for (int q = 0; q < Q; q++)
                    if (!(activeMask[c] >> q & 1))
                        rest += dayCost(tau, r.dayseq[q].data(), (int)r.dayseq[q].size(), q);
                restMemo.push_back({tau, rest});
            }
        }
        double total = rest;
        bool pruned = false;
        for (int k = 0; k < nd; k++) {
            int idx = off[k] + cnt[cd[k]];
            if (slotTau[idx] != tau) {
                build(k, cnt[cd[k]]);
                slotCost[idx] = dayCost(tau, tmp.data(), (int)tmp.size(), cd[k]);
                slotTau[idx] = tau;
            }
            total += slotCost[idx];
            if (total - r.total >= lim) {
                pruned = true;
                break;
            }
        }
        if (pruned) continue;
        double delta = total - r.total;
        if (delta < best) {
            best = delta;
            bestP = p;
        }
    }
    return best;
}

// Inserts the customers in the given order; each one goes to the cheapest feasible position of any route.
// If openWhenCheaper, a new singleton route is also a candidate (while fewer than K routes exist); otherwise a
// route is opened only if the customer fits nowhere. Returns false if some customer could not be placed.
static bool construct(const vector<int> &order, bool openWhenCheaper, vector<GRoute> &routes) {
    routes.clear();
    for (int c : order) {
        if (elapsed() > TIME_LIMIT) return false;
        double bestDelta = INF;
        int bestR = -1, bestP = -1;
        for (int ri = 0; ri < (int)routes.size(); ri++) {
            int p;
            double delta = bestInsertInRoute(routes[ri], c, bestDelta, p);
            if (delta < bestDelta) {
                bestDelta = delta;
                bestR = ri;
                bestP = p;
            }
        }
        bool canOpen = (int)routes.size() < K;
        GRoute nr;
        bool openOk = false;
        if (canOpen && (openWhenCheaper || bestR < 0)) {
            nr.seq = {c};
            openOk = rebuild(nr) && (bestR < 0 || nr.total < bestDelta);
        }
        if (openOk) {
            routes.push_back(move(nr));
        } else if (bestR >= 0) {
            GRoute &r = routes[bestR];
            r.seq.insert(r.seq.begin() + bestP, c);
            rebuild(r);
        } else {
            return false;
        }
    }
    return true;
}

static double totalCost(const vector<GRoute> &routes) {
    double t = 0;
    for (auto &r : routes) t += r.total;
    return t;
}

static vector<Route> toRoutes(const vector<GRoute> &routes) {
    vector<Route> out;
    for (auto &r : routes)
        if (!r.seq.empty()) out.push_back({(int)r.tau, r.seq});
    return out;
}

// ---------------------------------------------------------------- improvement: ruin and recreate

static mt19937 rng(12345);
static double urand() { return uniform_real_distribution<double>(0.0, 1.0)(rng); }
static int irand(int n) { return (int)(rng() % (unsigned)n); }  // 0 .. n-1

#ifndef TEMP_FACTOR
#define TEMP_FACTOR 0.002  // start temperature = TEMP_FACTOR * cost / N
#endif
static const int NBR = 40;
static vector<vector<int>> nbr;  // nbr[i] = the NBR nearest customers by d[i][j] + d[j][i]

static void buildNeighbors() {
    nbr.assign(N + 1, {});
    vector<pair<int, int>> v;
    for (int i = 1; i <= N; i++) {
        v.clear();
        for (int j = 1; j <= N; j++)
            if (j != i) v.push_back({D(i, j) + D(j, i), j});
        int L = min(NBR, (int)v.size());
        partial_sort(v.begin(), v.begin() + L, v.end());
        for (int k = 0; k < L; k++) nbr[i].push_back(v[k].second);
    }
}

// Current solution of the search. Empty routes may exist during an iteration; they are removed on acceptance.
static vector<GRoute> cur;
static vector<int> routeOf;  // route index of each customer, -1 while removed
static vector<int> touchedIdx;
static vector<GRoute> touchedBak;
static vector<char> isTouched;
static size_t sizeBefore;

static void touch(int ri) {
    if (ri >= (int)sizeBefore || isTouched[ri]) return;
    isTouched[ri] = 1;
    touchedIdx.push_back(ri);
    touchedBak.push_back(cur[ri]);
}

static void reindex() {
    for (int ri = 0; ri < (int)cur.size(); ri++)
        for (int c : cur[ri].seq) routeOf[c] = ri;
}

static void compact() {
    vector<GRoute> nxt;
    for (auto &r : cur)
        if (!r.seq.empty()) nxt.push_back(move(r));
    cur = move(nxt);
    reindex();
}

static int liveRoutes() {
    int n = 0;
    for (auto &r : cur) n += !r.seq.empty();
    return n;
}

// Picks the customers to remove (they are only marked here).
static void ruin(vector<int> &removed, vector<char> &isRem) {
    int k = 1 + irand(min(N, 20));
    auto take = [&](int c) {
        if (!isRem[c] && (int)removed.size() < k) {
            isRem[c] = 1;
            removed.push_back(c);
        }
    };
    double u = urand();
    if (u < 0.40) {  // related: seed + nearest neighbours
        int s = 1 + irand(N);
        take(s);
        for (int j : nbr[s]) {
            if ((int)removed.size() >= k) break;
            if (urand() < 0.7) take(j);
        }
    } else if (u < 0.65) {  // strings around the seed and its neighbours, in up to 3 routes
        int s = 1 + irand(N);
        vector<int> rts = {routeOf[s]};
        vector<int> centers = {s};
        for (int j : nbr[s]) {
            if ((int)rts.size() >= 3) break;
            if (find(rts.begin(), rts.end(), routeOf[j]) == rts.end()) {
                rts.push_back(routeOf[j]);
                centers.push_back(j);
            }
        }
        int per = max(1, k / (int)rts.size());
        for (size_t x = 0; x < rts.size(); x++) {
            const vector<int> &seq = cur[rts[x]].seq;
            int m = (int)seq.size();
            int pos = (int)(find(seq.begin(), seq.end(), centers[x]) - seq.begin());
            int len = min(per, m);
            int start = max(0, min(m - len, pos - irand(len)));
            for (int i = start; i < start + len; i++) take(seq[i]);
        }
    } else if (u < 0.80) {  // random
        while ((int)removed.size() < k) take(1 + irand(N));
    } else {  // a whole route
        int ri = irand((int)cur.size());
        if (cur[ri].seq.size() <= 40) {
            k = N;
            for (int c : cur[ri].seq) take(c);
        } else {
            int s = 1 + irand(N);
            take(s);
        }
    }
}

// Reinserts c into the cheapest place among the routes of its neighbours (all routes if none is feasible),
// or a new route. Returns false if c fits nowhere.
static bool reinsert(int c) {
    static vector<int> cand;
    static vector<int> mark;
    if (mark.size() != cur.size() + N + 1) mark.assign(cur.size() + N + 1, -1);
    cand.clear();
    for (int j : nbr[c]) {
        int ri = routeOf[j];
        if (ri >= 0 && mark[ri] != c) {
            mark[ri] = c;
            cand.push_back(ri);
        }
        if (cand.size() >= 20) break;
    }
    double bestDelta = INF;
    int bestR = -1, bestP = -1;
    auto scan = [&](int ri) {
        if (cur[ri].seq.empty()) return;
        int p;
        double delta = bestInsertInRoute(cur[ri], c, bestDelta, p);
        if (delta < bestDelta) {
            bestDelta = delta;
            bestR = ri;
            bestP = p;
        }
    };
    for (int ri : cand) scan(ri);
    if (bestR < 0)
        for (int ri = 0; ri < (int)cur.size(); ri++) scan(ri);
    if (liveRoutes() < K) {
        GRoute nr;
        nr.seq = {c};
        if (rebuild(nr) && nr.total < bestDelta) {
            int slot = -1;
            for (int ri = 0; ri < (int)cur.size() && slot < 0; ri++)
                if (cur[ri].seq.empty()) slot = ri;
            if (slot < 0) {
                slot = (int)cur.size();
                cur.push_back(GRoute());
                if (mark.size() < cur.size() + N + 1) mark.resize(cur.size() + N + 1, -1);
            }
            touch(slot);
            cur[slot] = move(nr);
            routeOf[c] = slot;
            return true;
        }
    }
    if (bestR < 0) return false;
    touch(bestR);
    GRoute &r = cur[bestR];
    r.seq.insert(r.seq.begin() + bestP, c);
    rebuild(r);
    routeOf[c] = bestR;
    return true;
}

static void ruinAndRecreate(vector<GRoute> &start, double endTime, vector<Route> &bestOut) {
    cur = start;
    routeOf.assign(N + 1, -1);
    compact();
    buildNeighbors();
    double curCost = totalCost(cur), bestCost = curCost;
    bestOut = toRoutes(cur);
    double t0 = elapsed();
    double temp0 = TEMP_FACTOR * curCost / N, tempEnd = temp0 / 1000;
    vector<int> removed;
    vector<char> isRem(N + 1, 0);
    long long iter = 0, accepted = 0, improved = 0;
    double temp = temp0;
    while (true) {
        if ((iter & 15) == 0) {
            double now = elapsed();
            if (now >= endTime) break;
            double frac = (now - t0) / max(1e-9, endTime - t0);
            temp = temp0 * pow(tempEnd / temp0, frac);
        }
        iter++;
        sizeBefore = cur.size();
        isTouched.assign(sizeBefore, 0);
        touchedIdx.clear();
        touchedBak.clear();
        removed.clear();
        ruin(removed, isRem);
        // remove them from their routes
        for (int c : removed) touch(routeOf[c]);
        for (int ri : touchedIdx) {
            GRoute &r = cur[ri];
            vector<int> keep;
            for (int c : r.seq)
                if (!isRem[c]) keep.push_back(c);
            r.seq = move(keep);
            rebuild(r);
        }
        for (int c : removed) {
            routeOf[c] = -1;
            isRem[c] = 0;
        }
        // recreate
        if (urand() < 0.5) {
            shuffle(removed.begin(), removed.end(), rng);
        } else {
            sort(removed.begin(), removed.end(), [](int x, int y) { return daysOf[x].size() > daysOf[y].size(); });
        }
        bool ok = true;
        for (int c : removed)
            if (!(ok = reinsert(c))) break;
        double newCost = ok ? totalCost(cur) : INF;
        if (ok && newCost < curCost - temp * log(max(1e-300, urand()))) {
            accepted++;
            curCost = newCost;
            compact();
            if (curCost < bestCost - 1e-6) {
                improved++;
                bestCost = curCost;
                bestOut = toRoutes(cur);
            }
        } else {  // undo
            cur.resize(sizeBefore);
            for (size_t x = 0; x < touchedIdx.size(); x++) cur[touchedIdx[x]] = move(touchedBak[x]);
            for (int c : removed) routeOf[c] = -1;
            for (int ri : touchedIdx)
                for (int c : cur[ri].seq) routeOf[c] = ri;
        }
    }
    DBG("R&R: %lld iterations, %lld accepted, %lld improvements, best %.0f, routes %zu\n", iter, accepted,
        improved, bestCost, bestOut.size());
}

// Multi-start construction for about a second, then ruin and recreate until the time limit.
// Returns an empty vector if nothing feasible was found.
static vector<Route> solve() {
    vector<int> base(N);
    iota(base.begin(), base.end(), 1);
    vector<vector<int>> orders;
    auto o = base;
    sort(o.begin(), o.end(), [](int x, int y) { return TT(0, x) > TT(0, y); });  // farthest first
    orders.push_back(o);
    sort(o.begin(), o.end(), [](int x, int y) { return make_pair(A[x], B[x]) < make_pair(A[y], B[y]); });
    orders.push_back(o);
    sort(o.begin(), o.end(), [](int x, int y) { return make_pair(B[x], A[x]) < make_pair(B[y], A[y]); });
    orders.push_back(o);

    const double constructEnd = 1.0, searchEnd = TIME_LIMIT - 0.5;
    vector<GRoute> best;
    double bestCost = INF;
    double lastDur = 0;
    for (int attempt = 0;; attempt++) {
        double limit = bestCost < INF ? constructEnd : searchEnd;
        if (attempt > 0 && elapsed() + 1.2 * lastDur > limit) break;
        double t0 = elapsed();
        vector<int> order;
        if (attempt < (int)orders.size()) {
            order = orders[attempt];
        } else {
            // farthest first with multiplicative noise
            vector<pair<double, int>> key;
            uniform_real_distribution<double> noise(0.7, 1.3);
            for (int i = 1; i <= N; i++) key.push_back({-TT(0, i) * noise(rng), i});
            sort(key.begin(), key.end());
            for (auto &kv : key) order.push_back(kv.second);
        }
        vector<GRoute> routes;
        bool ok = construct(order, true, routes);
        if (!ok && bestCost >= INF) ok = construct(order, false, routes);
        lastDur = elapsed() - t0;
        if (!ok) {
            DBG("start %d: failed (%.2fs)\n", attempt, elapsed());
            continue;
        }
        double cost = totalCost(routes);
        DBG("start %d: %zu routes, cost %.0f (%.2fs)\n", attempt, routes.size(), cost, elapsed());
        if (cost < bestCost) {
            bestCost = cost;
            best = routes;
        }
    }
    if (bestCost >= INF) return {};
    vector<Route> out;
    ruinAndRecreate(best, searchEnd, out);
    return out;
}

// ---------------------------------------------------------------- main

int main() {
#ifndef EVAL
    if (getenv("SEED")) rng.seed((unsigned)atoi(getenv("SEED")));  // for comparisons over several runs
#endif
    readInput();
    DBG("N=%d Q=%d K=%d C=%d M=%d V=%d T=%d G=%lld (read %.2fs)\n", N, Q, K, C, M, V, T, G, elapsed());
    vector<Route> routes = solve();
    if (singletonsFeasible()) {
        vector<Route> s = singletons();
        if (routes.empty() || solutionCost(s) < solutionCost(routes)) routes = s;
    }
    if (routes.empty()) {
        DBG("no feasible solution found, writing singletons\n");
        routes = singletons();
        if ((int)routes.size() > K) routes.resize(K);  // invalid anyway; keep the format right
    }
    double cost = solutionCost(routes);
    DBG("routes=%zu cost=%.0f G/X=%.4f score=%.6f time=%.2fs\n", routes.size(), cost, (double)G / cost,
        min(1.0, pow((double)G / cost, 3)), elapsed());
    string out = to_string(routes.size()) + "\n";
    for (auto &r : routes) {
        out += to_string(r.tau) + " " + to_string(r.seq.size());
        for (int c : r.seq) out += " " + to_string(c);
        out += "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
