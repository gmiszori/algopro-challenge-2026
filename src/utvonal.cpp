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

// Cost of one route on one day, given the customers active that day in visiting order.
// Returns INF if a hard constraint (duration or capacity) is violated, 0 if the list is empty.
static double dayCost(int tau, const int *seq, int len, int q) {
    if (len == 0) return 0.0;
    const vector<int> &e = E[q], &f = F[q];
    long long load = 0;
    bool urban = false;
    for (int k = 0; k < len; k++) {
        load += e[seq[k]];
        urban |= rcat[seq[k]] == 1;
    }
    if (load > C) return INF;
    long long tm = tau, d = 0, pen = 0;
    int prev = 0;
    for (int k = 0; k < len; k++) {
        int j = seq[k];
        tm += TT(prev, j);
        d += D(prev, j);
        if (tm < A[j]) tm = A[j];
        if (tm > B[j]) pen += (long long)W[j] * (tm - B[j]);
        tm += V;
        load += f[j] - e[j];
        if (load > C) return INF;
        prev = j;
    }
    tm += TT(prev, 0);
    d += D(prev, 0);
    if (tm - tau > M) return INF;
    int k = urban ? 1 : 0;
    return (double)S[k] + P[k] * (double)max(0LL, d - Dfree[k]) + (double)pen;
}

// Total cost of a route over all days (INF if infeasible on any day).
static double routeCost(int tau, const vector<int> &seq) {
    static vector<int> tmp;
    double total = 0;
    for (int q = 0; q < Q; q++) {
        tmp.clear();
        for (int c : seq)
            if (activeMask[c] >> q & 1) tmp.push_back(c);
        double c = dayCost(tau, tmp.data(), (int)tmp.size(), q);
        if (c >= INF) return INF;
        total += c;
    }
    return total;
}

struct Route {
    int tau;
    vector<int> seq;
};

static double solutionCost(const vector<Route> &routes) {
    double total = 0;
    for (auto &r : routes) {
        double c = routeCost(r.tau, r.seq);
        if (c >= INF) return INF;
        total += c;
    }
    return total;
}

// ---------------------------------------------------------------- baseline: singletons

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

// ---------------------------------------------------------------- baseline: greedy insertion

// Per-route state kept during the greedy: the customer sequence, the departure time and, for every day,
// the sequence restricted to that day's active customers (dayseq[q]) with its cost (dcost[q]).
struct GRoute {
    int tau;
    vector<int> seq;
    vector<vector<int>> dayseq;
    vector<double> dcost;
};

static void rebuildDays(GRoute &r) {
    r.dayseq.assign(Q, {});
    r.dcost.assign(Q, 0.0);
    for (int c : r.seq)
        for (int q : daysOf[c]) r.dayseq[q].push_back(c);
    for (int q = 0; q < Q; q++) r.dcost[q] = dayCost(r.tau, r.dayseq[q].data(), (int)r.dayseq[q].size(), q);
}

// Inserts the customers in the given order; each one goes to the cheapest feasible (route, position, tau).
// A new route is opened only if no existing route can take the customer and fewer than K routes exist.
// Returns false if some customer could not be placed.
static bool greedyInsertion(const vector<int> &order, vector<Route> &out) {
    vector<GRoute> routes;
    vector<int> tmp;
    vector<int> cnt(Q);
    for (int c : order) {
        if (elapsed() > TIME_LIMIT) return false;
        double bestDelta = INF;
        int bestR = -1, bestP = -1, bestTau = 0;
        for (int ri = 0; ri < (int)routes.size(); ri++) {
            GRoute &r = routes[ri];
            int m = (int)r.seq.size();
            double oldTotal = 0;
            for (int q = 0; q < Q; q++) oldTotal += r.dcost[q];
            // Candidate departure times: the current one, T, and a few shifts.
            int first = r.seq[0];
            int cands[] = {r.tau, T, max(T, A[c] - TT(0, c)), max(T, A[first] - TT(0, first)),
                           max(T, r.tau - 1800), r.tau + 1800};
            int nc = 0;
            int uniq[6];
            for (int x : cands) {
                bool seen = false;
                for (int k = 0; k < nc; k++) seen |= uniq[k] == x;
                if (!seen) uniq[nc++] = x;
            }
            for (int ti = 0; ti < nc; ti++) {
                int tau = uniq[ti];
                // Cost of the days on which c is not active (their sequences do not change).
                double rest = 0;
                for (int q = 0; q < Q && rest < INF; q++) {
                    if (activeMask[c] >> q & 1) continue;
                    rest += tau == r.tau ? r.dcost[q]
                                         : dayCost(tau, r.dayseq[q].data(), (int)r.dayseq[q].size(), q);
                }
                if (rest >= INF) continue;
                // Scan positions; cnt[q] = number of day-q customers before position p.
                fill(cnt.begin(), cnt.end(), 0);
                for (int p = 0; p <= m; p++) {
                    if (p > 0)
                        for (int q : daysOf[r.seq[p - 1]]) cnt[q]++;
                    double total = rest;
                    for (int q : daysOf[c]) {
                        const vector<int> &ds = r.dayseq[q];
                        tmp.assign(ds.begin(), ds.begin() + cnt[q]);
                        tmp.push_back(c);
                        tmp.insert(tmp.end(), ds.begin() + cnt[q], ds.end());
                        total += dayCost(tau, tmp.data(), (int)tmp.size(), q);
                        if (total >= INF) break;
                    }
                    if (total >= INF) continue;
                    double delta = total - oldTotal;
                    if (delta < bestDelta) {
                        bestDelta = delta;
                        bestR = ri;
                        bestP = p;
                        bestTau = tau;
                    }
                }
            }
        }
        if (bestR < 0) {
            if ((int)routes.size() >= K) return false;
            GRoute r;
            r.tau = max(T, A[c] - TT(0, c));
            r.seq = {c};
            rebuildDays(r);
            bool ok = true;
            for (double x : r.dcost) ok &= x < INF;
            if (!ok) return false;
            routes.push_back(move(r));
        } else {
            GRoute &r = routes[bestR];
            r.seq.insert(r.seq.begin() + bestP, c);
            r.tau = bestTau;
            rebuildDays(r);
        }
    }
    out.clear();
    for (auto &r : routes) out.push_back({r.tau, r.seq});
    return true;
}

static vector<Route> greedySolve() {
    vector<int> base(N);
    iota(base.begin(), base.end(), 1);
    vector<vector<int>> orders;
    // 1) by time window (a, then b)
    auto o = base;
    sort(o.begin(), o.end(), [](int x, int y) { return make_pair(A[x], B[x]) < make_pair(A[y], B[y]); });
    orders.push_back(o);
    // 2) by deadline (b, then a)
    sort(o.begin(), o.end(), [](int x, int y) { return make_pair(B[x], A[x]) < make_pair(B[y], A[y]); });
    orders.push_back(o);
    // 3) by decreasing travel time from the depot
    sort(o.begin(), o.end(), [](int x, int y) { return TT(0, x) > TT(0, y); });
    orders.push_back(o);
    vector<Route> best;
    double bestCost = INF;
    mt19937 rng(12345);
    for (int attempt = 0; elapsed() < TIME_LIMIT; attempt++) {
        if (attempt >= (int)orders.size()) {
            if (bestCost < INF) break;  // fallback: random orders only while nothing feasible was found
            o = base;
            shuffle(o.begin(), o.end(), rng);
            orders.push_back(o);
        }
        vector<Route> sol;
        if (!greedyInsertion(orders[attempt], sol)) {
            DBG("greedy order %d: failed (%.2fs)\n", attempt, elapsed());
            continue;
        }
        double cost = solutionCost(sol);
        DBG("greedy order %d: %zu routes, cost %.0f (%.2fs)\n", attempt, sol.size(), cost, elapsed());
        if (cost < bestCost) {
            bestCost = cost;
            best = sol;
        }
        if (attempt == 0 && elapsed() > TIME_LIMIT / 3) break;  // no time for the alternatives
    }
    return best;
}

// ---------------------------------------------------------------- main

int main() {
    readInput();
    DBG("N=%d Q=%d K=%d C=%d M=%d V=%d T=%d G=%lld (read %.2fs)\n", N, Q, K, C, M, V, T, G, elapsed());
    vector<Route> routes;
    if (singletonsFeasible()) {
        routes = singletons();
    } else {
        routes = greedySolve();
        if (routes.empty()) {
            DBG("no feasible solution found, writing singletons\n");
            routes = singletons();
            if ((int)routes.size() > K) routes.resize(K);  // invalid anyway; keep the format right
        }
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
