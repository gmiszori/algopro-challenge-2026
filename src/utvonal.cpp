// AlgoPro Challenge 2026 - utvonal (route planning).
// Single-file submission: reads the instance from stdin, writes the routes to stdout.
// Build (judge): g++ -DEVAL -std=c++20 -xc++ -O2 -pipe -static -s -o utvonal utvonal.cpp -lm
// Without EVAL, debug information goes to stderr.
#include <bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------- timer

static const auto START = chrono::steady_clock::now();
#ifdef EVAL
static const double SLOW_F = 1.0;
#else
// SLOW (environment, default 1): the solver behaves as on a machine SLOW times slower (elapsed() is scaled, so
// every phase gets 1/SLOW of the real compute). Used to emulate the slower judge machine locally.
static const double SLOW_F = getenv("SLOW") ? atof(getenv("SLOW")) : 1.0;
#endif
static double elapsed() { return SLOW_F * chrono::duration<double>(chrono::steady_clock::now() - START).count(); }
#ifndef GRAN
#define GRAN 0  // idea 012: in reinsert, only positions next to one of the GRAN nearest neighbours (0 = all)
#endif
static const double SEARCH_END = 10.0;  // the search stops here; the judge limit is 10 s (experiment, user's decision)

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
// Distance/time matrices (idea 015). MATRIX_LAYOUT: 0 = two separate matrices in id order, 1 = one interleaved
// matrix {d, t} in id order, 2 = interleaved, rows and columns in the order of a Hilbert curve over the customer
// coordinates (customers near each other in space are near each other in memory). Ids are unchanged everywhere
// else; only the matrix index goes through pos[]. All layouts give identical values (decisions bit-identical).
// Default 1: under 4 concurrent runs (cache pressure) it saves 6-7% time on t18/t24 and is not slower alone;
// layout 2 is ~4% slower alone and lowers the iterations on the small tests (extra pos[] lookups).
#ifndef MATRIX_LAYOUT
#define MATRIX_LAYOUT 1
#endif
struct DT { int d, t; };
static vector<int> dist, ttime;             // layout 0: (N+1)^2, row-major
static vector<DT> mat;                      // layouts 1, 2: (N+1)^2, row-major
static vector<int> pos;                     // layout 2: matrix index of customer i (depot = 0)
static int n1;                              // N + 1
static vector<vector<int>> E, F;            // E[q][i], F[q][i]
static vector<uint64_t> activeMask;         // bit q set if customer i has demand on day q
static vector<vector<int>> daysOf;          // daysOf[i] = days where i is active

#if MATRIX_LAYOUT == 0
static inline int D(int i, int j) { return dist[(size_t)i * n1 + j]; }
static inline int TT(int i, int j) { return ttime[(size_t)i * n1 + j]; }
#elif MATRIX_LAYOUT == 1
static inline int D(int i, int j) { return mat[(size_t)i * n1 + j].d; }
static inline int TT(int i, int j) { return mat[(size_t)i * n1 + j].t; }
#else
static inline int D(int i, int j) { return mat[(size_t)pos[i] * n1 + pos[j]].d; }
static inline int TT(int i, int j) { return mat[(size_t)pos[i] * n1 + pos[j]].t; }

// Index of the cell (x, y) on the Hilbert curve over a 2^16 x 2^16 grid (standard iterative xy2d).
static unsigned long long hilbertIndex(unsigned x, unsigned y) {
    unsigned long long d = 0;
    for (unsigned s = 1u << 15; s > 0; s >>= 1) {
        unsigned rx = (x & s) > 0, ry = (y & s) > 0;
        d += (unsigned long long)s * s * ((3 * rx) ^ ry);
        if (ry == 0) {  // rotate the quadrant
            if (rx == 1) { x = (1u << 16) - 1 - x; y = (1u << 16) - 1 - y; }
            swap(x, y);
        }
    }
    return d;
}

// pos[]: depot first, then the customers sorted by Hilbert index of their scaled coordinates (ties by id).
// A wrong hint only costs speed, never correctness (the matrix is read through the same pos[] everywhere).
static void spatialOrder(const vector<long long> &X, const vector<long long> &Y) {
    pos.assign(N + 1, 0);
    long long x0 = LLONG_MAX, x1 = LLONG_MIN, y0 = LLONG_MAX, y1 = LLONG_MIN;
    for (int i = 1; i <= N; i++) {
        x0 = min(x0, X[i]); x1 = max(x1, X[i]); y0 = min(y0, Y[i]); y1 = max(y1, Y[i]);
    }
    double sx = x1 > x0 ? 65535.0 / (double)(x1 - x0) : 0.0, sy = y1 > y0 ? 65535.0 / (double)(y1 - y0) : 0.0;
    vector<pair<unsigned long long, int>> key;
    for (int i = 1; i <= N; i++)
        key.push_back({hilbertIndex((unsigned)((X[i] - x0) * sx), (unsigned)((Y[i] - y0) * sy)), i});
    sort(key.begin(), key.end());  // ties by id
    for (int k = 0; k < N; k++) pos[key[k].second] = k + 1;
}
#endif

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
    vector<long long> X(N + 1, 0), Y(N + 1, 0);  // coordinates: informational, used only as a memory-locality hint
    for (int i = 1; i <= N; i++) {
        rcat[i] = readInt(); A[i] = readInt(); B[i] = readInt(); W[i] = readInt();
        X[i] = readInt(); Y[i] = readInt();
    }
    n1 = N + 1;
#if MATRIX_LAYOUT == 0
    dist.resize((size_t)n1 * n1);
    ttime.resize((size_t)n1 * n1);
    for (auto &x : dist) x = readInt();
    for (auto &x : ttime) x = readInt();
#else
    mat.resize((size_t)n1 * n1);
#if MATRIX_LAYOUT == 2
    spatialOrder(X, Y);
#define MIDX(i) ((size_t)pos[i])
#else
#define MIDX(i) ((size_t)(i))
#endif
    // the input gives the d matrix, then the t matrix (row i, column j) -> cell (MIDX(i), MIDX(j))
    for (size_t i = 0; i < n1; i++)
        for (size_t j = 0; j < n1; j++) mat[MIDX(i) * n1 + MIDX(j)].d = (int)readInt();
    for (size_t i = 0; i < n1; i++)
        for (size_t j = 0; j < n1; j++) mat[MIDX(i) * n1 + MIDX(j)].t = (int)readInt();
#undef MIDX
#endif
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

// Per-route state: the sequence, for every day the subsequence of that day's active customers, its
// return-time constant (Eq[q]) and its cost at the current tau (dcost[q]). The day sequences are stored flat in
// one array: day q is dseq[offV[q] .. offV[q + 1]) (use day() and dayLen()), so that copying a route needs no
// allocation per day.
// For the incremental insertion evaluation, every day is also simulated at the current tau: for stop j of
// day q (flat index offV[q] + j) the service start st and departure dep and the load after it; for slot j
// (insertion before stop j, flat index offS[q] + j, j = 0..len) the max load before the slot (preMax, departure
// load included) and from the slot on (sufMax). Per day: departure load, distance, lateness, urban flag,
// return time and the duration without any waiting (dnw; the duration at any tau is >= dnw).
//
// Time maps (independent of tau, used to get the return-time constant of a day with a customer inserted in O(1)):
// one leg of a day maps the departure time x from a node to the departure time from the next stop v:
// x -> max(x + TT(u, v), A[v]) + V = max(x + TT(u, v) + V, A[v] + V). Every composition of such maps has the form
// x -> max(x + alpha, beta), stored as the pair (alpha, beta): "first (a1, b1), then (a2, b2)" is
// (a1 + a2, max(b1 + a2, b2)) (see compose()). The identity is (0, NEG). For a whole day departing at tau the
// return time is max(tau + alpha, beta): alpha is the duration without waiting, beta is Eq. Per slot j of day q
// (flat index offS[q] + j):
//   (preA, preB)[j]: tau -> departure time from stop j - 1 (j = 0: the identity);
//   (sufA, sufB)[j]: arrival time at stop j (j = len: at the depot) -> return time to the depot.
struct GRoute {
    long long tau;
    vector<int> seq;
    vector<int> dseq;
    vector<long long> Eq;
    vector<double> dcost;
    double total;
    vector<int> offV, offS;
    vector<long long> st, dep, loadAfter, preMax, sufMax;
    vector<long long> preA, preB, sufA, sufB;
    vector<long long> load0, ddist, dpen, ret, dnw;
    vector<char> urban;
};

// Day sequence q of route r: day(r, q)[0 .. dayLen(r, q)).
static inline const int *day(const GRoute &r, int q) { return r.dseq.data() + r.offV[q]; }
static inline int dayLen(const GRoute &r, int q) { return r.offV[q + 1] - r.offV[q]; }

// Time map composition (see GRoute): first x -> max(x + a1, b1), then x -> max(x + a2, b2). NEG + a stays far
// below every real time, so NEG works as "no beta".
static inline void compose(long long &a1, long long &b1, long long a2, long long b2) {
    b1 = max(b1 + a2, b2);
    a1 += a2;
}

// Simulates day q at r.tau: fills dcost[q], the day's per-day values and its stop and slot entries of the
// incremental-evaluation arrays (which must already have their size; offV and offS must be set). Does not
// update total.
static void simulateDay(GRoute &r, int q) {
    const int *ds = day(r, q);
    int L = dayLen(r, q), v = r.offV[q], b = r.offS[q];
    long long load = 0;
    bool urban = false;
    for (int j = 0; j < L; j++) {
        int c = ds[j];
        load += E[q][c];
        urban |= rcat[c] == 1;
    }
    r.load0[q] = load;
    long long pm = load, tm = r.tau, d = 0, pen = 0, nw = 0;
    long long pa = 0, pb = NEG;  // time map tau -> departure from the previous stop
    int prev = 0;
    for (int j = 0; j < L; j++) {
        r.preMax[b + j] = pm;
        r.preA[b + j] = pa;
        r.preB[b + j] = pb;
        int c = ds[j];
        compose(pa, pb, TT(prev, c) + V, A[c] + V);  // travel to c, serve c
        nw += TT(prev, c) + V;
        tm += TT(prev, c);
        d += D(prev, c);
        if (tm < A[c]) tm = A[c];
        if (tm > B[c]) pen += (long long)W[c] * (tm - B[c]);
        r.st[v + j] = tm;
        tm += V;
        r.dep[v + j] = tm;
        load += F[q][c] - E[q][c];
        r.loadAfter[v + j] = load;
        pm = max(pm, load);
        prev = c;
    }
    r.preMax[b + L] = pm;
    r.preA[b + L] = pa;
    r.preB[b + L] = pb;
    long long sm = NEG;
    r.sufMax[b + L] = sm;
    long long sa = 0, sb = NEG;  // time map arrival at stop j -> return time
    r.sufA[b + L] = sa;
    r.sufB[b + L] = sb;
    for (int j = L - 1, nxt = 0; j >= 0; j--) {
        sm = max(sm, r.loadAfter[v + j]);
        r.sufMax[b + j] = sm;
        // serve stop j and travel to the next stop: x -> max(x + V + t, A + V + t), then the rest of the day
        int c = ds[j];
        long long t = TT(c, nxt), a = V + t, bb = A[c] + V + t;
        compose(a, bb, sa, sb);
        sa = a;
        sb = bb;
        r.sufA[b + j] = sa;
        r.sufB[b + j] = sb;
        nxt = c;
    }
    tm += TT(prev, 0);
    d += D(prev, 0);
    r.dnw[q] = L == 0 ? 0 : nw + TT(prev, 0);
    r.ddist[q] = d;
    r.dpen[q] = pen;
    r.ret[q] = tm;
    r.urban[q] = urban;
    int k = urban ? 1 : 0;
    r.dcost[q] = L == 0 ? 0.0 : (double)S[k] + P[k] * (double)max(0LL, d - Dfree[k]) + (double)pen;
}

// Simulates every day at r.tau and fills dcost, total and the incremental-evaluation arrays. Needs dseq, offV.
static void simulateDays(GRoute &r) {
    r.offS.resize(Q + 1);
    for (int q = 0; q <= Q; q++) r.offS[q] = r.offV[q] + q;  // one slot more than stops per day
    r.st.resize(r.offV[Q]);
    r.dep.resize(r.offV[Q]);
    r.loadAfter.resize(r.offV[Q]);
    r.preMax.resize(r.offS[Q]);
    r.sufMax.resize(r.offS[Q]);
    r.preA.resize(r.offS[Q]);
    r.preB.resize(r.offS[Q]);
    r.sufA.resize(r.offS[Q]);
    r.sufB.resize(r.offS[Q]);
    r.load0.assign(Q, 0);
    r.ddist.assign(Q, 0);
    r.dpen.assign(Q, 0);
    r.ret.assign(Q, 0);
    r.dnw.assign(Q, 0);
    r.urban.assign(Q, 0);
    r.total = 0;
    for (int q = 0; q < Q; q++) {
        simulateDay(r, q);
        r.total += r.dcost[q];
    }
}

// Recomputes everything from seq. Returns false if the route is infeasible.
static bool rebuild(GRoute &r) {
    static vector<int> fill;
    r.Eq.assign(Q, NEG);
    r.dcost.assign(Q, 0.0);
    // count pass: offV[q + 1] = number of stops on day q, then prefix sums; fill pass in sequence order
    r.offV.assign(Q + 1, 0);
    for (int c : r.seq)
        for (int q : daysOf[c]) r.offV[q + 1]++;
    for (int q = 0; q < Q; q++) r.offV[q + 1] += r.offV[q];
    r.dseq.resize(r.offV[Q]);
    fill.assign(r.offV.begin(), r.offV.end() - 1);
    for (int c : r.seq)
        for (int q : daysOf[c]) r.dseq[fill[q]++] = c;
    r.tau = T;
    for (int q = 0; q < Q; q++) {
        if (!dayPass1(day(r, q), dayLen(r, q), q, r.Eq[q])) return false;
        r.tau = max(r.tau, tauLow(r.Eq[q]));
    }
    simulateDays(r);
    return true;
}

// Increase of the lateness cost of day q of route r if it departs at r.tau + delta (delta >= 0) instead of
// r.tau. The delay is propagated until waiting absorbs it.
static long long lateIncrease(const GRoute &r, int q, long long delta) {
    const int *ds = day(r, q);
    int L = dayLen(r, q), v = r.offV[q];
    long long inc = 0, tm = r.tau + delta;
    int prev = 0;
    for (int j = 0; j < L; j++) {
        int c = ds[j];
        long long ns = max(tm + TT(prev, c), (long long)A[c]), os = r.st[v + j];
        if (ns == os) break;
        inc += (long long)W[c] * (max(0LL, ns - B[c]) - max(0LL, os - B[c]));
        tm = ns + V;
        prev = c;
    }
    return inc;
}

// Result of fastSlot.
enum { FAST_OK = 1, FAST_LATER_TAU = 2, FAST_INFEASIBLE = 3 };

// Cost of day q of route r after inserting c at slot k, at the route's current tau. Returns FAST_OK (cost
// set), FAST_INFEASIBLE (capacity, or the duration even without waiting exceeds M: infeasible for every tau)
// or FAST_LATER_TAU (the duration limit is violated at the current tau, a later tau might work; cost is then
// set to the cost at the current tau, a lower bound of the cost at any later tau). pen = the day's lateness
// cost at the current tau (with c), set together with cost.
static int fastSlot(const GRoute &r, int q, int k, int c, double &cost, long long &pen) {
    const int *ds = day(r, q);
    int L = dayLen(r, q), v = r.offV[q], b = r.offS[q];
    long long e = E[q][c], f = F[q][c];
    if (r.preMax[b + k] + e > C) return FAST_INFEASIBLE;
    if ((k == 0 ? r.load0[q] : r.loadAfter[v + k - 1]) + f > C) return FAST_INFEASIBLE;
    if (r.sufMax[b + k] + f > C) return FAST_INFEASIBLE;
    int prev = k == 0 ? 0 : ds[k - 1];
    int next = k == L ? 0 : ds[k];
    if (r.dnw[q] + TT(prev, c) + V + TT(c, next) - (L == 0 ? 0 : TT(prev, next)) > M) return FAST_INFEASIBLE;
    long long tm = (k == 0 ? r.tau : r.dep[v + k - 1]) + TT(prev, c);
    if (tm < A[c]) tm = A[c];
    long long dpen = tm > B[c] ? (long long)W[c] * (tm - B[c]) : 0;
    long long arr = tm + V + TT(c, next);
    // propagate the delay until a service start is unchanged
    int j = k;
    for (; j < L; j++) {
        int sj = ds[j];
        long long ns = max(arr, (long long)A[sj]), os = r.st[v + j];
        if (ns == os) break;
        dpen += (long long)W[sj] * (max(0LL, ns - B[sj]) - max(0LL, os - B[sj]));
        arr = ns + V + TT(sj, j + 1 < L ? ds[j + 1] : 0);
    }
    long long ret = j == L ? arr : r.ret[q];
    long long d = r.ddist[q] + D(prev, c) + D(c, next) - D(prev, next);
    int kk = (r.urban[q] || rcat[c] == 1) ? 1 : 0;
    pen = r.dpen[q] + dpen;
    cost = (double)S[kk] + P[kk] * (double)max(0LL, d - Dfree[kk]) + (double)pen;
    return ret - r.tau > M ? FAST_LATER_TAU : FAST_OK;
}

// Return-time constant (Eq) of day q of route r after inserting c at slot k, from the time maps in O(1):
// pre[k], then travel to c and serve c, then travel to the next stop (or the depot), then suf[k].
// Only for slots that fastSlot did not call infeasible (capacity and duration are not checked here).
static long long slotEq(const GRoute &r, int q, int k, int c) {
    const int *ds = day(r, q);
    int L = dayLen(r, q), b = r.offS[q];
    int prev = k == 0 ? 0 : ds[k - 1];
    int next = k == L ? 0 : ds[k];
    long long a = r.preA[b + k], bb = r.preB[b + k];
    compose(a, bb, TT(prev, c) + V, A[c] + V);
    compose(a, bb, TT(c, next), NEG);
    compose(a, bb, r.sufA[b + k], r.sufB[b + k]);
    return bb;
}

// Cost of day q of route r after inserting c at slot k, at a departure time tau2 >= r.tau. fastCost/fastPen are
// the cost and lateness of the same day at r.tau (from fastSlot). The delay is propagated through the stops
// before the slot (compared with the schedule at r.tau, which they share with the day with c inserted); if a
// service start there is unchanged, the rest equals the schedule with c at r.tau. Otherwise c and the stops after
// it are compared with the schedule at r.tau without c, until a service start is unchanged (as in fastSlot).
static double laterSlotCost(const GRoute &r, int q, int k, int c, long long tau2, double fastCost, long long fastPen) {
    const int *ds = day(r, q);
    int L = dayLen(r, q), v = r.offV[q];
    int prev = k == 0 ? 0 : ds[k - 1];
    int next = k == L ? 0 : ds[k];
    long long d = r.ddist[q] + D(prev, c) + D(c, next) - D(prev, next);
    int kk = (r.urban[q] || rcat[c] == 1) ? 1 : 0;
    long long dpen = 0, tm = tau2;  // lateness change of the stops before the slot; departure from the last one
    int u = 0;
    for (int j = 0; j < k; j++) {
        int sj = ds[j];
        long long ns = max(tm + TT(u, sj), (long long)A[sj]), os = r.st[v + j];
        if (ns == os) {  // from here on the schedule with c at r.tau
            if (dpen == 0) return fastCost;
            return (double)S[kk] + P[kk] * (double)max(0LL, d - Dfree[kk]) + (double)(fastPen + dpen);
        }
        dpen += (long long)W[sj] * (max(0LL, ns - B[sj]) - max(0LL, os - B[sj]));
        tm = ns + V;
        u = sj;
    }
    // c, then the stops from the slot on, compared with the schedule at r.tau without c
    tm = max(tm + TT(prev, c), (long long)A[c]);
    if (tm > B[c]) dpen += (long long)W[c] * (tm - B[c]);
    long long arr = tm + V + TT(c, next);
    for (int j = k; j < L; j++) {
        int sj = ds[j];
        long long ns = max(arr, (long long)A[sj]), os = r.st[v + j];
        if (ns == os) break;
        dpen += (long long)W[sj] * (max(0LL, ns - B[sj]) - max(0LL, os - B[sj]));
        arr = ns + V + TT(sj, j + 1 < L ? ds[j + 1] : 0);
    }
    return (double)S[kk] + P[kk] * (double)max(0LL, d - Dfree[kk]) + (double)(r.dpen[q] + dpen);
}

// Moves the per-day segments of a flat array from the offsets oldOff to newOff (newOff[q] >= oldOff[q], no
// segment shrinks). Days are moved from the last to the first, so no segment is overwritten before it has moved.
// The extra elements of grown segments are left for the caller to fill.
template <class X> static void moveDays(vector<X> &a, const vector<int> &oldOff, const vector<int> &newOff) {
    a.resize(newOff[Q]);
    for (int q = Q - 1; q >= 0; q--)
        if (newOff[q] != oldOff[q])
            memmove(a.data() + newOff[q], a.data() + oldOff[q], sizeof(X) * (oldOff[q + 1] - oldOff[q]));
}

#ifdef CHECK_REBUILD
// Debug check: route r (updated incrementally) must equal a fresh rebuild of its sequence, element by element.
static void checkRebuild(const GRoute &r) {
    GRoute ref;
    ref.seq = r.seq;
    bool ok = rebuild(ref);
    auto rel = [](double x, double y) { return fabs(x - y) <= 1e-9 * max(1.0, fabs(y)); };
    bool same = ok && r.tau == ref.tau && r.dseq == ref.dseq && r.offV == ref.offV && r.offS == ref.offS &&
                r.Eq == ref.Eq && r.st == ref.st && r.dep == ref.dep && r.loadAfter == ref.loadAfter &&
                r.preMax == ref.preMax && r.sufMax == ref.sufMax && r.preA == ref.preA && r.preB == ref.preB &&
                r.sufA == ref.sufA && r.sufB == ref.sufB && r.load0 == ref.load0 && r.ddist == ref.ddist &&
                r.dpen == ref.dpen && r.ret == ref.ret && r.dnw == ref.dnw && r.urban == ref.urban &&
                rel(r.total, ref.total) && r.dcost.size() == ref.dcost.size();
    for (size_t q = 0; same && q < r.dcost.size(); q++) same = rel(r.dcost[q], ref.dcost[q]);
    if (!same) {
        fprintf(stderr, "CHECK_REBUILD: incremental update differs from rebuild (ok=%d, total %.6f vs %.6f)\n",
                (int)ok, r.total, ref.total);
        abort();
    }
}
#endif

// Inserts c at position pos of route r (the position must be feasible, as found by the insertion search) and
// updates r like rebuild() would, but incrementally: the new return-time constants of c's days come from the
// time maps in O(1); if tau does not change, the other days keep their schedule (their stop and slot data only
// move to the new offsets) and only c's days are simulated again.
static void insertCustomer(GRoute &r, int c, int pos) {
    static vector<int> slot, oldOff;
    const vector<int> &cd = daysOf[c];
    // slot of c on each day = number of customers before pos that are active that day
    slot.assign(Q, 0);
    for (int p = 0; p < pos; p++)
        for (int q : daysOf[r.seq[p]]) slot[q]++;
    // new Eq of c's days (from the old route's time maps, so before anything moves) and the new tau
    for (int q : cd) r.Eq[q] = slotEq(r, q, slot[q], c);
    long long tau = T;
    for (int q = 0; q < Q; q++) tau = max(tau, tauLow(r.Eq[q]));
    r.seq.insert(r.seq.begin() + pos, c);
    // new day offsets: every day of c gets one stop more
    oldOff = r.offV;
    for (int q = 0, add = 0; q <= Q; q++) {
        r.offV[q] = oldOff[q] + add;
        if (q < Q && (activeMask[c] >> q & 1)) add++;
    }
    moveDays(r.dseq, oldOff, r.offV);
    for (int q : cd) {
        int *ds = r.dseq.data() + r.offV[q], L = r.offV[q + 1] - r.offV[q];  // new length (with c)
        memmove(ds + slot[q] + 1, ds + slot[q], sizeof(int) * (L - 1 - slot[q]));
        ds[slot[q]] = c;
    }
    if (tau != r.tau) {  // every day changes
        r.tau = tau;
        simulateDays(r);
    } else {
        moveDays(r.st, oldOff, r.offV);
        moveDays(r.dep, oldOff, r.offV);
        moveDays(r.loadAfter, oldOff, r.offV);
        // slot offsets: offS[q] = offV[q] + q
        for (int q = 0; q <= Q; q++) oldOff[q] += q;
        for (int q = 0; q <= Q; q++) r.offS[q] = r.offV[q] + q;
        moveDays(r.preMax, oldOff, r.offS);
        moveDays(r.sufMax, oldOff, r.offS);
        moveDays(r.preA, oldOff, r.offS);
        moveDays(r.preB, oldOff, r.offS);
        moveDays(r.sufA, oldOff, r.offS);
        moveDays(r.sufB, oldOff, r.offS);
        for (int q : cd) simulateDay(r, q);
        r.total = 0;  // summed in day order, exactly as in simulateDays
        for (int q = 0; q < Q; q++) r.total += r.dcost[q];
    }
#ifdef CHECK_REBUILD
    checkRebuild(r);
#endif
}

// Cheapest insertion of customer c into route r. Returns the cost increase (INF if no feasible position or
// nothing below `bound`) and the position in bestP.
// Inserting at position p of the full sequence means inserting at slot cnt[q] of each day q of c. Each
// (day, slot) is simulated at most once for pass 1 and once per tau for pass 2 (slot cache).
// Pruning: lbAbs[k] is a lower bound of the new cost of c's k-th day (any position, any tau), and the running
// sum `run` = sum over c's days of (new cost - old cost), with the days not yet evaluated taken at their lower
// bound, is a lower bound of the final cost increase at every step (idea 010). REF = reference mode for
// CHECK_PRUNE: no pruning at all, so that the exact minimum over all positions is returned.
// nearMark (idea 012, granular insertion): null = all positions; otherwise only the positions next to a customer x
// with nearMark[x] == 1, and the first and last position, are evaluated. Positions form classes of identical
// positions (see the duplicate skip below); a class is evaluated iff any of its positions is allowed.
template <bool REF>
static double bestInsertImpl(const GRoute &r, int c, double bound, int &bestP, const char *nearMark) {
    static vector<int> cnt, off;
    static vector<long long> slotTau, fastPen;
    static vector<double> slotCost, fastCost;
    static vector<char> fastState;  // 0 unknown, else the fastSlot result
    static vector<pair<long long, double>> restMemo;  // (tau, cost of the days where c is inactive)
    static vector<double> lbAbs;
    const vector<int> &cd = daysOf[c];
    const int nd = (int)cd.size();
    cnt.assign(Q, 0);
    off.resize(nd + 1);
    off[0] = 0;
    for (int k = 0; k < nd; k++) off[k + 1] = off[k] + dayLen(r, cd[k]) + 1;
    slotTau.assign(off[nd], -1);
    slotCost.resize(off[nd]);
    fastState.assign(off[nd], 0);
    fastCost.resize(off[nd]);
    fastPen.resize(off[nd]);
    restMemo.clear();
    // lower bounds of the new cost of each day of c (lateness >= 0, distance and tau never decrease)
    lbAbs.resize(nd);
    double sumLB = 0;
    for (int k = 0; k < nd; k++) {
        int q = cd[k];
        int t = rcat[c];
        if (dayLen(r, q) == 0)  // c alone on that day
            lbAbs[k] = (double)S[t] + P[t] * (double)max(0LL, (long long)D(0, c) + D(c, 0) - Dfree[t]);
        else if (rcat[c] == 0 || r.urban[q])  // no tariff switch possible
            lbAbs[k] = r.dcost[q];
        else  // rural day, urban c: the urban tariff at the current distance and lateness
            lbAbs[k] = (double)S[1] + P[1] * (double)max(0LL, r.ddist[q] - Dfree[1]) + (double)r.dpen[q];
        sumLB += lbAbs[k] - r.dcost[q];
    }
#ifdef CHECK_FAST
    // the day sequence of c's k-th day with c inserted at the given slot, for the slow reference evaluation
    static vector<int> tmp;
    auto build = [&](int k, int slot) {
        const int *ds = day(r, cd[k]);
        tmp.assign(ds, ds + slot);
        tmp.push_back(c);
        tmp.insert(tmp.end(), ds + slot, ds + dayLen(r, cd[k]));
    };
#endif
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
    if (!REF && sumLB >= bound + 1e-9 * max(1.0, fabs(bound))) return INF;  // no position can win
    static vector<char> clsOk;  // clsOk[p] (p = first position of a class): the class has an allowed position
    if (nearMark) {
        clsOk.assign(m + 1, 0);
        int startP = 0;
        for (int p = 0; p <= m; p++) {
            if (p > 0 && (activeMask[r.seq[p - 1]] & activeMask[c])) startP = p;
            if (p == 0 || p == m || nearMark[r.seq[p - 1]] || nearMark[r.seq[p]]) clsOk[startP] = 1;
        }
    }
    for (int p = 0; p <= m; p++) {
        if (p > 0) {
            int prevC = r.seq[p - 1];
            for (int q : daysOf[prevC]) cnt[q]++;
            if ((activeMask[prevC] & activeMask[c]) == 0) continue;  // same day sequences as position p - 1
        }
        if (nearMark && !clsOk[p]) continue;
        double lim = min(bound, best);
        const double limP = lim + 1e-9 * max(1.0, fabs(lim));  // prune only above this (rounding safety)
        // fast path: every day of c feasible at the current tau -> tau stays optimal
        {
            double total = restCur, run = sumLB;
            bool fastOk = true, pruned = false, infeasible = false;
            for (int k = 0; k < nd; k++) {
                int idx = off[k] + cnt[cd[k]];
                if (fastState[idx] == 0) fastState[idx] = (char)fastSlot(r, cd[k], cnt[cd[k]], c, fastCost[idx], fastPen[idx]);
                if (fastState[idx] == FAST_INFEASIBLE) {
#ifdef CHECK_FAST
                    build(k, cnt[cd[k]]);
                    long long Eq;
                    if (dayPass1(tmp.data(), (int)tmp.size(), cd[k], Eq)) {
                        fprintf(stderr, "CHECK_FAST: infeasible claimed for a feasible slot\n");
                        abort();
                    }
#endif
                    infeasible = true;
                    break;
                }
                if (fastState[idx] == FAST_LATER_TAU) fastOk = false;
                total += fastCost[idx];
                // costs at the current tau are lower bounds of the costs at any later tau
                run += fastCost[idx] - lbAbs[k];
                if (!REF && run >= limP) {
                    pruned = true;
                    break;
                }
            }
            if (pruned || infeasible) continue;
            if (fastOk) {
#ifdef CHECK_FAST
                double slow = restCur;
                for (int k = 0; k < nd; k++) {
                    build(k, cnt[cd[k]]);
                    long long Eq;
                    if (!dayPass1(tmp.data(), (int)tmp.size(), cd[k], Eq) || tauLow(Eq) > r.tau) abort();
                    slow += dayCost(r.tau, tmp.data(), (int)tmp.size(), cd[k]);
                }
                if (fabs(slow - total) > 1e-6 * max(1.0, fabs(slow))) {
                    fprintf(stderr, "CHECK_FAST mismatch: fast %.6f slow %.6f\n", total, slow);
                    abort();
                }
#endif
                double delta = total - r.total;
                if (delta < best) {
                    best = delta;
                    bestP = p;
                }
                continue;
            }
        }
        // slow path (the duration limit forces a later tau). The fast path above has evaluated every day of c at
        // this position (none infeasible), so the new tau follows from the days' return-time constants.
        long long tau = tauRest;
        for (int k = 0; k < nd; k++) {
            long long Eq = slotEq(r, cd[k], cnt[cd[k]], c);
#ifdef CHECK_FAST
            build(k, cnt[cd[k]]);
            long long refEq;
            if (!dayPass1(tmp.data(), (int)tmp.size(), cd[k], refEq) || refEq != Eq) {
                fprintf(stderr, "CHECK_FAST: slotEq %lld, pass 1 %lld\n", Eq, refEq);
                abort();
            }
#endif
            tau = max(tau, tauLow(Eq));
        }
        // cost of the other days at the new tau (tau never decreases on insertion)
        double rest;
        if (tau == r.tau) {
            rest = restCur;
        } else {
            rest = -1;
            for (auto &pm : restMemo)
                if (pm.first == tau) rest = pm.second;
            if (rest < 0) {
                long long inc = 0;
                for (int q = 0; q < Q; q++)
                    if (!(activeMask[c] >> q & 1) && dayLen(r, q) > 0) inc += lateIncrease(r, q, tau - r.tau);
                rest = restCur + (double)inc;
#ifdef CHECK_FAST
                double slowRest = 0;
                for (int q = 0; q < Q; q++)
                    if (!(activeMask[c] >> q & 1))
                        slowRest += dayCost(tau, day(r, q), dayLen(r, q), q);
                if (fabs(slowRest - rest) > 1e-6 * max(1.0, fabs(slowRest))) {
                    fprintf(stderr, "CHECK_FAST rest mismatch: %.6f vs %.6f\n", rest, slowRest);
                    abort();
                }
#endif
                restMemo.push_back({tau, rest});
            }
        }
        double total = rest, run = sumLB + (rest - restCur);
        bool pruned = false;
        for (int k = 0; k < nd; k++) {
            int idx = off[k] + cnt[cd[k]];
            if (slotTau[idx] != tau) {
                slotCost[idx] = laterSlotCost(r, cd[k], cnt[cd[k]], c, tau, fastCost[idx], fastPen[idx]);
                slotTau[idx] = tau;
#ifdef CHECK_FAST
                build(k, cnt[cd[k]]);
                double ref = dayCost(tau, tmp.data(), (int)tmp.size(), cd[k]);
                if (fabs(ref - slotCost[idx]) > 1e-9 * max(1.0, fabs(ref))) {
                    fprintf(stderr, "CHECK_FAST: later-tau cost %.6f, simulated %.6f\n", slotCost[idx], ref);
                    abort();
                }
#endif
            }
            total += slotCost[idx];
            run += slotCost[idx] - lbAbs[k];
            if (!REF && run >= limP) {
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

static double bestInsertInRoute(const GRoute &r, int c, double bound, int &bestP, const char *nearMark = nullptr) {
#ifdef CHECK_PRUNE
    int refP;
    double ref = bestInsertImpl<true>(r, c, bound, refP, nearMark);
    double got = bestInsertImpl<false>(r, c, bound, bestP, nearMark);
    // a result at or above `bound` is never used by the callers, anything below it must be the exact minimum
    double tol = 1e-9 * max(1.0, fabs(ref));
    bool bad;
    if (ref < bound - tol) bad = !(fabs(got - ref) <= tol && bestP == refP);
    else bad = got < bound - tol;
    if (bad) {
        fprintf(stderr, "CHECK_PRUNE mismatch: c=%d bound=%.6f ref=%.6f (p=%d) got=%.6f (p=%d)\n", c, bound, ref,
                refP, got, bestP);
        abort();
    }
    return got;
#else
    return bestInsertImpl<false>(r, c, bound, bestP, nearMark);
#endif
}

// Inserts the customers in the given order; each one goes to the cheapest feasible position of any route.
// If openWhenCheaper, a new singleton route is also a candidate (while fewer than K routes exist); otherwise a
// route is opened only if the customer fits nowhere. Returns false if some customer could not be placed.
static bool construct(const vector<int> &order, bool openWhenCheaper, vector<GRoute> &routes) {
    routes.clear();
    for (int c : order) {
#ifndef FIXED_ITERS
        if (elapsed() > SEARCH_END) return false;
#endif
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
#define TEMP_FACTOR 6.0  // start temperature = TEMP_FACTOR * cost / N (5-seed sweep, idea 006)
#endif
#ifndef TEMP_END
#define TEMP_END 1e-3  // end temperature = TEMP_END * start temperature (1e-2, 1e-4 not better)
#endif
#ifndef RUIN_MAX
#define RUIN_MAX 40  // ruin removes 1 .. min(N, RUIN_MAX) customers (5-seed test, idea 007)
#endif
#ifndef RUIN_DIV
#define RUIN_DIV 0  // ruin cap is max(RUIN_MAX, N / RUIN_DIV), 0 = RUIN_MAX only (10 not better, idea 008)
#endif
#ifndef CAND_ROUTES
#define CAND_ROUTES 20  // reinsert scans at most this many routes of the neighbours (idea 007)
#endif
#ifndef ROUTE_REMOVE_MAX
#define ROUTE_REMOVE_MAX 40  // whole-route ruin only for routes of at most this many customers (idea 007)
#endif
#ifndef BIG_ROUTE_P
#define BIG_ROUTE_P 0.0  // probability that a route above ROUTE_REMOVE_MAX is removed whole anyway (idea 009)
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
    static const int cap = RUIN_DIV > 0 ? max(RUIN_MAX, N / RUIN_DIV) : RUIN_MAX;
    int k = 1 + irand(min(N, cap));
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
        if ((int)cur[ri].seq.size() <= ROUTE_REMOVE_MAX || urand() < BIG_ROUTE_P) {
            k = N;
            for (int c : cur[ri].seq) take(c);
        } else {
            int s = 1 + irand(N);
            take(s);
        }
    }
}

// ---- insertion helpers (shared by reinsert and the regret recreate)

// Dedupe marks for candRoutes. legacyMark keeps the behaviour of reinsert since idea 007: it is stamped with the
// customer id and never cleared between calls (only when the array is resized), so a route that was a candidate
// of c in an earlier call is skipped in the next call for c. The regret recreate needs correct candidate lists
// (it asks for the same customer repeatedly), so it uses stampMark, which is stamped with a fresh counter value
// on every call.
static vector<int> legacyMark, stampMark;
static int stampCounter = 0;

// The candidate routes of c: the distinct live routes of its neighbours, in neighbour order, at most
// CAND_ROUTES (idea 007). `legacy` selects the quirky dedupe of reinsert (see above).
static void candRoutes(int c, vector<int> &cand, bool legacy) {
    cand.clear();
    if (legacy) {
        if (legacyMark.size() != cur.size() + N + 1) legacyMark.assign(cur.size() + N + 1, -1);
    } else {
        stampCounter++;
        if (stampMark.size() < cur.size()) stampMark.resize(cur.size() + N + 1, 0);
    }
    for (int j : nbr[c]) {
        int ri = routeOf[j];
        if (ri >= 0) {
            int &m = legacy ? legacyMark[ri] : stampMark[ri];
            int stamp = legacy ? c : stampCounter;
            if (m != stamp) {
                m = stamp;
                cand.push_back(ri);
            }
        }
        if ((int)cand.size() >= CAND_ROUTES) break;
    }
}

// Puts c into a new route nr (the singleton {c}, already rebuilt): an empty slot if there is one, else a new
// slot at the end. Returns the slot.
static int openRoute(int c, GRoute &nr) {
    int slot = -1;
    for (int ri = 0; ri < (int)cur.size() && slot < 0; ri++)
        if (cur[ri].seq.empty()) slot = ri;
    if (slot < 0) {
        slot = (int)cur.size();
        cur.push_back(GRoute());
        if (legacyMark.size() < cur.size() + N + 1) legacyMark.resize(cur.size() + N + 1, -1);
    }
    touch(slot);
    cur[slot] = move(nr);
    routeOf[c] = slot;
    return slot;
}

// Inserts c at position pos of route ri.
static void insertAt(int c, int ri, int pos) {
    touch(ri);
    insertCustomer(cur[ri], c, pos);
    routeOf[c] = ri;
}

// Reinserts c into the cheapest place among the routes of its neighbours (all routes if none is feasible),
// or a new route. Returns false if c fits nowhere.
static bool reinsert(int c) {
    static vector<int> cand;
    candRoutes(c, cand, true);
    double bestDelta = INF;
    int bestR = -1, bestP = -1;
#if GRAN > 0
    static vector<char> nearMark;
    if ((int)nearMark.size() != N + 1) nearMark.assign(N + 1, 0);
    {
        int k = 0;
        for (int j : nbr[c]) {
            if (k++ >= GRAN) break;
            nearMark[j] = 1;
        }
    }
#endif
    auto scan = [&](int ri, bool granular) {
        if (cur[ri].seq.empty()) return;
        int p;
#if GRAN > 0
        double delta = bestInsertInRoute(cur[ri], c, bestDelta, p, granular ? nearMark.data() : nullptr);
#else
        (void)granular;
        double delta = bestInsertInRoute(cur[ri], c, bestDelta, p);
#endif
        if (delta < bestDelta) {
            bestDelta = delta;
            bestR = ri;
            bestP = p;
        }
    };
    for (int ri : cand) scan(ri, true);
    if (bestR < 0)
        for (int ri = 0; ri < (int)cur.size(); ri++) scan(ri, false);
#if GRAN > 0
    {
        int k = 0;
        for (int j : nbr[c]) {
            if (k++ >= GRAN) break;
            nearMark[j] = 0;
        }
    }
#endif
    if (liveRoutes() < K) {
        GRoute nr;
        nr.seq = {c};
        if (rebuild(nr) && nr.total < bestDelta) {
            openRoute(c, nr);
            return true;
        }
    }
    if (bestR < 0) return false;
    insertAt(c, bestR, bestP);
    return true;
}

// ---- regret recreate (idea 013)

#ifndef REGRET_P
#define REGRET_P 0.0  // probability that an iteration recreates with regret insertion instead of the fixed orders
#endif

// Regret-2 insertion: instead of inserting the removed customers in a fixed order, always insert next the
// pending customer that loses most if it waits, regret = (second-best option) - (best option), where an option
// is "insert into candidate route ri at its cheapest position" or "open a new route". Each pending customer
// keeps a row of options. After an insertion only the changed route is re-evaluated in the other rows.
//
// An entry is EXACT (val = exact cheapest insertion delta in the route, pos valid) or not (the search found
// nothing below the bound it was given, so the true value is >= that bound, or infeasible). The bound of an
// entry is the second-best value of its row at that moment, so a non-exact entry can never be among the best
// two of its row, as long as the best two do not get worse. When one of the best two gets worse (or becomes
// non-exact) the whole row is recomputed.
struct RegretEntry {
    int ri;        // route index
    double val;    // exact cheapest insertion delta (valid only if exact)
    int pos;       // position of the cheapest insertion (valid only if exact)
    bool exact;
};

struct RegretRow {
    int c;                       // the pending customer
    bool done;                   // already inserted
    vector<RegretEntry> e;       // options in the candidate routes
    double newCost;              // cost of the singleton route {c}; INF if no new route may be opened
};

// The two best options of a row among the exact entries and the new route (entry `skip` is ignored): values
// b1 <= b2 (INF if missing) and their indices i1, i2 (an entry index, -1 = the new route, -2 = none).
// Ties go to the earlier entry, the new route only wins if strictly cheaper.
static void rowTop2(const RegretRow &row, int skip, double &b1, double &b2, int &i1, int &i2) {
    b1 = b2 = INF;
    i1 = i2 = -2;
    auto offer = [&](double v, int i) {
        if (v < b1) {
            b2 = b1; i2 = i1;
            b1 = v; i1 = i;
        } else if (v < b2) {
            b2 = v; i2 = i;
        }
    };
    for (int k = 0; k < (int)row.e.size(); k++)
        if (k != skip && row.e[k].exact) offer(row.e[k].val, k);
    offer(row.newCost, -1);
}

// Evaluates inserting row.c into route ri, looking only for results below `bound`.
static RegretEntry regretEntry(const RegretRow &row, int ri, double bound) {
    RegretEntry en{ri, INF, -1, false};
    int pos;
    double v = bestInsertInRoute(cur[ri], row.c, bound, pos);
    if (v < bound) {
        en.val = v;
        en.pos = pos;
        en.exact = true;
    }
    return en;
}

// (Re)computes the whole row: the candidate routes in neighbour order, each with the current second-best
// value of the row as bound.
static void regretRow(RegretRow &row) {
    static vector<int> cand;
    candRoutes(row.c, cand, false);
    row.e.clear();
    for (int ri : cand) {
        if (cur[ri].seq.empty()) continue;
        double b1, b2;
        int i1, i2;
        rowTop2(row, -3, b1, b2, i1, i2);
        row.e.push_back(regretEntry(row, ri, b2));
    }
}

// Route ri changed (a customer was inserted, or ri is a newly opened route for customer `changedC`): update
// the row of a pending customer.
static void regretUpdate(RegretRow &row, int ri, bool opened, int changedC) {
    int k = -1;
    for (int x = 0; x < (int)row.e.size(); x++)
        if (row.e[x].ri == ri) k = x;
    double b1, b2;
    int i1, i2;
    if (k >= 0) {
        rowTop2(row, -3, b1, b2, i1, i2);
        bool wasTop = (i1 == k || i2 == k);
        double oldVal = row.e[k].val;
        rowTop2(row, k, b1, b2, i1, i2);  // second-best without this route = the bound for the new value
        RegretEntry en = regretEntry(row, ri, b2);
        if (wasTop && (!en.exact || en.val > oldVal)) regretRow(row);  // a best option got worse
        else row.e[k] = en;
    } else if (opened && (int)row.e.size() < CAND_ROUTES &&
               find(nbr[row.c].begin(), nbr[row.c].end(), changedC) != nbr[row.c].end()) {
        rowTop2(row, -3, b1, b2, i1, i2);
        row.e.push_back(regretEntry(row, ri, b2));
    }
}

#ifdef CHECK_REGRET
// Debug check after a regret recreate: every customer in exactly one route, routeOf consistent, and the total
// of every touched or new route equal to a fresh rebuild of a copy.
static void checkRegret() {
    vector<int> count(N + 1, 0);
    for (int ri = 0; ri < (int)cur.size(); ri++)
        for (int c : cur[ri].seq) {
            count[c]++;
            if (routeOf[c] != ri) {
                fprintf(stderr, "CHECK_REGRET: routeOf[%d] = %d but the customer is in route %d\n", c, routeOf[c], ri);
                abort();
            }
        }
    for (int c = 1; c <= N; c++)
        if (count[c] != 1) {
            fprintf(stderr, "CHECK_REGRET: customer %d is in %d routes\n", c, count[c]);
            abort();
        }
    vector<int> idx = touchedIdx;
    for (int ri = (int)sizeBefore; ri < (int)cur.size(); ri++) idx.push_back(ri);
    for (int ri : idx) {
        GRoute copy = cur[ri];
        bool ok = rebuild(copy);
        if (!ok || fabs(copy.total - cur[ri].total) > 1e-9 * max(1.0, fabs(copy.total))) {
            fprintf(stderr, "CHECK_REGRET: route %d total %.6f vs rebuilt %.6f (ok=%d)\n", ri, cur[ri].total,
                    copy.total, (int)ok);
            abort();
        }
    }
}
#endif

// Recreates with regret insertion. Returns false if some customer fits nowhere (like reinsert).
static bool regretRecreate(const vector<int> &removed) {
    static vector<RegretRow> rows;
    int n = (int)removed.size();
    rows.resize(n);
    int live = liveRoutes();
    for (int i = 0; i < n; i++) {
        RegretRow &row = rows[i];
        row.c = removed[i];
        row.done = false;
        row.newCost = INF;
        if (live < K) {
            GRoute nr;
            nr.seq = {row.c};
            if (rebuild(nr)) row.newCost = nr.total;
        }
        regretRow(row);
    }
    for (int left = n; left > 0; left--) {
        // pick the pending customer with the largest regret (infinite if it has only one option); ties go to
        // the smaller best value; a customer without any option is handled first by the full scan of reinsert
        int pick = -1, pickOpt = -2;
        bool stuck = false;
        double pickReg = -1, pickB1 = INF;
        for (int i = 0; i < n; i++) {
            if (rows[i].done) continue;
            double b1, b2;
            int i1, i2;
            rowTop2(rows[i], -3, b1, b2, i1, i2);
            if (b1 >= INF) {
                pick = i;
                stuck = true;
                break;
            }
            double reg = b2 >= INF ? INF : b2 - b1;
            if (pick < 0 || reg > pickReg || (reg == pickReg && b1 < pickB1)) {
                pick = i;
                pickOpt = i1;
                pickReg = reg;
                pickB1 = b1;
            }
        }
        RegretRow &row = rows[pick];
        int c = row.c, ri;
        bool opened;
        if (stuck) {
            if (!reinsert(c)) return false;
            ri = routeOf[c];
            opened = cur[ri].seq.size() == 1;  // a live route has at least one customer before the insertion
        } else if (pickOpt == -1) {
            GRoute nr;
            nr.seq = {c};
            rebuild(nr);
            ri = openRoute(c, nr);
            opened = true;
        } else {
            ri = row.e[pickOpt].ri;
#ifdef CHECK_REGRET
            double before = cur[ri].total;
#endif
            insertAt(c, ri, row.e[pickOpt].pos);
#ifdef CHECK_REGRET
            if (fabs(cur[ri].total - before - row.e[pickOpt].val) > 1e-6 * max(1.0, fabs(row.e[pickOpt].val))) {
                fprintf(stderr, "CHECK_REGRET: insertion delta %.6f but the entry said %.6f\n",
                        cur[ri].total - before, row.e[pickOpt].val);
                abort();
            }
#endif
            opened = false;
        }
        row.done = true;
        if (opened) live++;
        for (int i = 0; i < n; i++)
            if (!rows[i].done) regretUpdate(rows[i], ri, opened, c);
        if (opened && live == K) {  // no new route may be opened any more
            for (int i = 0; i < n; i++) {
                RegretRow &o = rows[i];
                if (o.done || o.newCost >= INF) continue;
                double b1, b2;
                int i1, i2;
                rowTop2(o, -3, b1, b2, i1, i2);
                bool newWasTop = (i1 == -1 || i2 == -1);
                o.newCost = INF;
                if (newWasTop) regretRow(o);
            }
        }
    }
#ifdef CHECK_REGRET
    checkRegret();
#endif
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
    double temp0 = TEMP_FACTOR * curCost / N, tempEnd = temp0 * TEMP_END;
    vector<int> removed;
    vector<char> isRem(N + 1, 0);
    long long iter = 0, accepted = 0, improved = 0;
    double temp = temp0;
    while (true) {
#ifdef FIXED_ITERS
        // deterministic mode for exactness tests: a fixed iteration count, temperature by iteration fraction
        if (iter >= FIXED_ITERS) break;
        if ((iter & 15) == 0) temp = temp0 * pow(tempEnd / temp0, (double)iter / FIXED_ITERS);
#else
        // the clock is read every iteration so that the search ends close to endTime (9.95 s leaves little room)
        double now = elapsed();
        if (now >= endTime) break;
        if ((iter & 15) == 0) {
            double frac = (now - t0) / max(1e-9, endTime - t0);
            temp = temp0 * pow(tempEnd / temp0, frac);
        }
#endif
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
        bool ok = true;
        if (REGRET_P > 0 && removed.size() > 1 && urand() < REGRET_P) {
            ok = regretRecreate(removed);  // idea 013
        } else {
            if (urand() < 0.5) {
                shuffle(removed.begin(), removed.end(), rng);
            } else {
                sort(removed.begin(), removed.end(),
                     [](int x, int y) { return daysOf[x].size() > daysOf[y].size(); });
            }
            for (int c : removed)
                if (!(ok = reinsert(c))) break;
        }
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

#ifndef CONSTRUCT_END
#define CONSTRUCT_END 1.0  // multi-start construction stops after this many seconds (idea 011)
#endif

// Multi-start construction until CONSTRUCT_END, then ruin and recreate until the time limit.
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

    const double constructEnd = CONSTRUCT_END, searchEnd = SEARCH_END;
    vector<GRoute> best;
    double bestCost = INF;
    double lastDur = 0;
    for (int attempt = 0;; attempt++) {
        double limit = bestCost < INF ? constructEnd : searchEnd;
#ifdef FIXED_ITERS
        if (attempt >= 5) break;  // the 3 fixed orders + 2 noisy ones, regardless of time
#else
        if (attempt > 0 && elapsed() + 1.2 * lastDur > limit) break;
#endif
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
