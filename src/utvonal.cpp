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
static const double SEARCH_END = 9.95;  // the search stops here; the judge limit is 10 s (user's decision)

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

// A real number (the tariffs P, at most 3 decimals), read as double like the judge does.
static double readReal() {
    skipSpace();
    size_t s = bufPos;
    while (bufPos < bufLen && !isspace((unsigned char)buf[bufPos])) bufPos++;
    string tok(buf + s, buf + bufPos);
    return strtod(tok.c_str(), nullptr);
}

// ---------------------------------------------------------------- instance

static int N, Q, K, C, M, V, T;
static long long S[2], Dfree[2];
static double P[2];
static long long G;
static vector<int> rcat, A, B, W;           // index 0 = depot
static vector<long long> CX, CY;            // coordinates (informational; only the sweep tours of idea 021)
// Distance and time in one interleaved matrix {d, t}, (N+1)^2, row-major (idea 015: one cache line serves both
// lookups; -6.5% time on t18/t24 under 4 concurrent runs, not slower alone).
struct DT { int d, t; };
static vector<DT> mat;
static int n1;                              // N + 1
static vector<vector<int>> E, F;            // E[q][i], F[q][i]
static vector<uint64_t> activeMask;         // bit q set if customer i has demand on day q
static vector<vector<int>> daysOf;          // daysOf[i] = days where i is active

static inline int D(int i, int j) { return mat[(size_t)i * n1 + j].d; }
static inline int TT(int i, int j) { return mat[(size_t)i * n1 + j].t; }

static void readInput() {
    readAll();
    N = readInt(); Q = readInt(); K = readInt(); C = readInt(); M = readInt(); V = readInt(); T = readInt();
    for (int k = 0; k < 2; k++) {
        S[k] = readInt();
        Dfree[k] = readInt();
        P[k] = readReal();
    }
    G = readInt();
    rcat.assign(N + 1, 0); A.assign(N + 1, 0); B.assign(N + 1, 0); W.assign(N + 1, 0);
    CX.assign(N + 1, 0); CY.assign(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        rcat[i] = readInt(); A[i] = readInt(); B[i] = readInt(); W[i] = readInt();
        CX[i] = readInt(); CY[i] = readInt();
    }
    n1 = N + 1;
    mat.resize((size_t)n1 * n1);
    for (auto &x : mat) x.d = (int)readInt();  // the d matrix, then the t matrix
    for (auto &x : mat) x.t = (int)readInt();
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

#ifndef PENALTY
#define PENALTY 0  // 1: route duration and capacity are soft in the ruin and recreate, penalised (idea 027)
#endif
#ifndef PENALTY_CAP
#define PENALTY_CAP 0  // with PENALTY: 1 = capacity soft as well (idea 027), 0 = duration only (idea 029)
#endif
#if PENALTY
// Idea 027: during the ruin and recreate (softMode) a route may exceed the duration limit M and the capacity C.
// Per route and day the excesses are excM = max(0, dnw - M) (exact at the route's tau rule: the waiting-induced
// overrun is removed by tau >= Eq - M, so only the no-wait duration can exceed M) and excC = max(0, max load - C).
// The search works on the penalised value total + lamM * sum excM + lamC * sum excC; the weights adapt.
// Outside the ruin and recreate (construction, split, final report) everything stays hard.
static bool softMode = false;
static double lamM = 0, lamC = 0;
#endif

// Pass 1 of a day evaluation, independent of tau. With waiting, the return time is max(tau + Dq, Eq):
// every leg is x -> max(x + t, a) + V, and compositions keep this form. Checks capacity and Dq <= M.
// Returns false if the day is infeasible for every tau; otherwise sets Eq (NEG for an empty day).
// SOFT (idea 027): capacity and duration are not checked (always true, Eq set).
template <bool SOFT = false>
static bool dayPass1(const int *seq, int len, int q, long long &Eq) {
    Eq = NEG;
    if (len == 0) return true;
    const vector<int> &e = E[q], &f = F[q];
    long long load = 0;
    for (int k = 0; k < len; k++) load += e[seq[k]];
    if ((!SOFT || !PENALTY_CAP) && load > C) return false;
    long long c1 = 0, c2 = NEG;
    int prev = 0;
    for (int k = 0; k < len; k++) {
        int j = seq[k];
        int t = TT(prev, j);
        c1 += t;
        c2 = max(c2 + t, (long long)A[j]) + V;
        c1 += V;
        load += f[j] - e[j];
        if ((!SOFT || !PENALTY_CAP) && load > C) return false;
        prev = j;
    }
    c1 += TT(prev, 0);
    c2 += TT(prev, 0);
    if (!SOFT && c1 > M) return false;
    Eq = c2;
    return true;
}

// dayPass1 in the current mode: soft during the ruin and recreate with PENALTY (idea 027), else hard.
static inline bool dayPass1Mode(const int *seq, int len, int q, long long &Eq) {
#if PENALTY
    if (softMode) return dayPass1<true>(seq, len, q, Eq);
#endif
    return dayPass1(seq, len, q, Eq);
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
#if PENALTY
    vector<long long> excM, excC;  // per day: duration and capacity excess (idea 027), set by simulateDay
    long long sumExcM, sumExcC;    // their sums over the days, set where total is summed
#endif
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
#if PENALTY
    r.excM[q] = max(0LL, r.dnw[q] - M);
    r.excC[q] = max(0LL, r.preMax[b + L] - C);  // preMax[b + L] = max of the departure load and every load after
#endif
}

#if PENALTY
// Sums of the per-day excesses of route r (idea 027).
static void sumExcess(GRoute &r) {
    r.sumExcM = r.sumExcC = 0;
    for (int q = 0; q < Q; q++) {
        r.sumExcM += r.excM[q];
        r.sumExcC += r.excC[q];
    }
}

// Penalised value of route r (idea 027).
static inline double pval(const GRoute &r) { return r.total + lamM * (double)r.sumExcM + lamC * (double)r.sumExcC; }

// Duration and capacity excess of a day sequence, computed directly (reference for the CHECK builds).
[[maybe_unused]] static void directExcess(const int *seq, int len, int q, long long &exM, long long &exC) {
    long long load = 0, mx, nw = 0;
    for (int k = 0; k < len; k++) load += E[q][seq[k]];
    mx = load;
    int prev = 0;
    for (int k = 0; k < len; k++) {
        int c = seq[k];
        nw += TT(prev, c) + V;
        load += F[q][c] - E[q][c];
        mx = max(mx, load);
        prev = c;
    }
    if (len > 0) nw += TT(prev, 0);
    exM = max(0LL, nw - M);
    exC = max(0LL, mx - C);
}
#endif

#ifdef CHECK_PENALTY
// Debug check: the stored excesses of route r must equal the directly computed ones.
static void checkExcess(const GRoute &r) {
    long long sM = 0, sC = 0;
    for (int q = 0; q < Q; q++) {
        long long exM, exC;
        directExcess(day(r, q), dayLen(r, q), q, exM, exC);
        if (exM != r.excM[q] || exC != r.excC[q]) {
            fprintf(stderr, "CHECK_PENALTY: day %d excess %lld/%lld, direct %lld/%lld\n", q, r.excM[q], r.excC[q],
                    exM, exC);
            abort();
        }
        sM += exM;
        sC += exC;
    }
    if (sM != r.sumExcM || sC != r.sumExcC) {
        fprintf(stderr, "CHECK_PENALTY: sums %lld/%lld, direct %lld/%lld\n", r.sumExcM, r.sumExcC, sM, sC);
        abort();
    }
}
#endif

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
#if PENALTY
    r.excM.assign(Q, 0);
    r.excC.assign(Q, 0);
#endif
    r.total = 0;
    for (int q = 0; q < Q; q++) {
        simulateDay(r, q);
        r.total += r.dcost[q];
    }
#if PENALTY
    sumExcess(r);
#endif
#ifdef CHECK_PENALTY
    checkExcess(r);
#endif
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
        if (!dayPass1Mode(day(r, q), dayLen(r, q), q, r.Eq[q])) return false;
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
// PENALTY (idea 027): excM/excC = the day's duration and capacity excess with c (O(1), independent of tau). In
// softMode they never make the slot infeasible; a slot whose no-wait duration exceeds M has ret - tau > M at
// every tau and so returns FAST_LATER_TAU (the slow path computes the tau rule from slotEq).
static int fastSlot(const GRoute &r, int q, int k, int c, double &cost, long long &pen
#if PENALTY
                    , long long &excM, long long &excC
#endif
) {
    const int *ds = day(r, q);
    int L = dayLen(r, q), v = r.offV[q], b = r.offS[q];
    long long e = E[q][c], f = F[q][c];
#if PENALTY
    int prev = k == 0 ? 0 : ds[k - 1];
    int next = k == L ? 0 : ds[k];
    // new max load: c's delivery is on board before the slot, its pickup from the slot on
    long long ld = max({r.preMax[b + k] + e, (k == 0 ? r.load0[q] : r.loadAfter[v + k - 1]) + f, r.sufMax[b + k] + f});
    excC = max(0LL, ld - C);
    excM = max(0LL, r.dnw[q] + TT(prev, c) + V + TT(c, next) - (L == 0 ? 0 : TT(prev, next)) - M);
    if ((!softMode || !PENALTY_CAP) && excC > 0) return FAST_INFEASIBLE;
    if (!softMode && excM > 0) return FAST_INFEASIBLE;
#else
    if (r.preMax[b + k] + e > C) return FAST_INFEASIBLE;
    if ((k == 0 ? r.load0[q] : r.loadAfter[v + k - 1]) + f > C) return FAST_INFEASIBLE;
    if (r.sufMax[b + k] + f > C) return FAST_INFEASIBLE;
    int prev = k == 0 ? 0 : ds[k - 1];
    int next = k == L ? 0 : ds[k];
    if (r.dnw[q] + TT(prev, c) + V + TT(c, next) - (L == 0 ? 0 : TT(prev, next)) > M) return FAST_INFEASIBLE;
#endif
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
#if PENALTY
    same = same && r.excM == ref.excM && r.excC == ref.excC && r.sumExcM == ref.sumExcM && r.sumExcC == ref.sumExcC;
#endif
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
#if PENALTY
        sumExcess(r);
#endif
#ifdef CHECK_PENALTY
        checkExcess(r);
#endif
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
// PENALTY (idea 027): each day of c adds its penalty increase pk = lamM * (new - old duration excess) + lamC *
// (new - old capacity excess) to the total and to `run`, so the returned increase is penalised. pk >= 0 (an
// insertion never shortens the no-wait duration, by the triangle inequality, and never lowers a load), so every
// lower bound stays valid. Without softMode every evaluated slot has pk = 0.
template <bool REF>
static double bestInsertImpl(const GRoute &r, int c, double bound, int &bestP) {
    static vector<int> cnt, off;
    static vector<long long> slotTau, fastPen;
    static vector<double> slotCost, fastCost;
    static vector<char> fastState;  // 0 unknown, else the fastSlot result
    static vector<pair<long long, double>> restMemo;  // (tau, cost of the days where c is inactive)
    static vector<double> lbAbs;
#if PENALTY
    static vector<long long> fastExcM, fastExcC;  // the slot's day excesses with c (independent of tau)
    static vector<double> fastPk;                 // the slot's penalty increase pk
#endif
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
#if PENALTY
    fastExcM.resize(off[nd]);
    fastExcC.resize(off[nd]);
    fastPk.resize(off[nd]);
#endif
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
#if defined(CHECK_FAST) || defined(CHECK_PENALTY)
    // the day sequence of c's k-th day with c inserted at the given slot, for the slow reference evaluation
    static vector<int> tmp;
    auto build = [&](int k, int slot) {
        const int *ds = day(r, cd[k]);
        tmp.assign(ds, ds + slot);
        tmp.push_back(c);
        tmp.insert(tmp.end(), ds + slot, ds + dayLen(r, cd[k]));
    };
#endif
#ifdef CHECK_PENALTY
    // the slot's excesses and its penalised day value at tau (pure cost `pure` from the fast or slow path) against
    // the day built with c and evaluated directly
    auto checkPen = [&](int k, int idx, long long tau, double pure) {
        int q = cd[k];
        build(k, cnt[q]);
        long long exM, exC;
        directExcess(tmp.data(), (int)tmp.size(), q, exM, exC);
        double ref = dayCost(tau, tmp.data(), (int)tmp.size(), q) + lamM * (double)exM + lamC * (double)exC;
        double got = pure + fastPk[idx] + lamM * (double)r.excM[q] + lamC * (double)r.excC[q];
        if (exM != fastExcM[idx] || exC != fastExcC[idx] || fabs(ref - got) > 1e-9 * max(1.0, fabs(ref))) {
            fprintf(stderr, "CHECK_PENALTY: slot excess %lld/%lld value %.6f, direct %lld/%lld value %.6f\n",
                    fastExcM[idx], fastExcC[idx], got, exM, exC, ref);
            abort();
        }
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
    for (int p = 0; p <= m; p++) {
        if (p > 0) {
            int prevC = r.seq[p - 1];
            for (int q : daysOf[prevC]) cnt[q]++;
            if ((activeMask[prevC] & activeMask[c]) == 0) continue;  // same day sequences as position p - 1
        }
        double lim = min(bound, best);
        const double limP = lim + 1e-9 * max(1.0, fabs(lim));  // prune only above this (rounding safety)
        // fast path: every day of c feasible at the current tau -> tau stays optimal
        {
            double total = restCur, run = sumLB;
            bool fastOk = true, pruned = false, infeasible = false;
            for (int k = 0; k < nd; k++) {
                int idx = off[k] + cnt[cd[k]];
#if PENALTY
                if (fastState[idx] == 0) {
                    fastState[idx] = (char)fastSlot(r, cd[k], cnt[cd[k]], c, fastCost[idx], fastPen[idx], fastExcM[idx],
                                                    fastExcC[idx]);
                    fastPk[idx] = lamM * (double)(fastExcM[idx] - r.excM[cd[k]]) +
                                  lamC * (double)(fastExcC[idx] - r.excC[cd[k]]);
#ifdef CHECK_PENALTY
                    if (fastState[idx] != FAST_INFEASIBLE) checkPen(k, idx, r.tau, fastCost[idx]);
#endif
                }
#else
                if (fastState[idx] == 0) fastState[idx] = (char)fastSlot(r, cd[k], cnt[cd[k]], c, fastCost[idx], fastPen[idx]);
#endif
                if (fastState[idx] == FAST_INFEASIBLE) {
#ifdef CHECK_FAST
                    build(k, cnt[cd[k]]);
                    long long Eq;
                    if (dayPass1Mode(tmp.data(), (int)tmp.size(), cd[k], Eq)) {
                        fprintf(stderr, "CHECK_FAST: infeasible claimed for a feasible slot\n");
                        abort();
                    }
#endif
                    infeasible = true;
                    break;
                }
                if (fastState[idx] == FAST_LATER_TAU) fastOk = false;
#if PENALTY
                total += fastCost[idx] + fastPk[idx];
                // costs at the current tau are lower bounds of the costs at any later tau; pk does not depend on tau
                run += fastCost[idx] + fastPk[idx] - lbAbs[k];
#else
                total += fastCost[idx];
                // costs at the current tau are lower bounds of the costs at any later tau
                run += fastCost[idx] - lbAbs[k];
#endif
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
                    if (!dayPass1Mode(tmp.data(), (int)tmp.size(), cd[k], Eq) || tauLow(Eq) > r.tau) abort();
                    slow += dayCost(r.tau, tmp.data(), (int)tmp.size(), cd[k]);
#if PENALTY
                    long long exM, exC;
                    directExcess(tmp.data(), (int)tmp.size(), cd[k], exM, exC);
                    slow += lamM * (double)(exM - r.excM[cd[k]]) + lamC * (double)(exC - r.excC[cd[k]]);
#endif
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
            if (!dayPass1Mode(tmp.data(), (int)tmp.size(), cd[k], refEq) || refEq != Eq) {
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
#ifdef CHECK_PENALTY
                checkPen(k, idx, tau, slotCost[idx]);
#endif
            }
#if PENALTY
            total += slotCost[idx] + fastPk[idx];
            run += slotCost[idx] + fastPk[idx] - lbAbs[k];
#else
            total += slotCost[idx];
            run += slotCost[idx] - lbAbs[k];
#endif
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

static double bestInsertInRoute(const GRoute &r, int c, double bound, int &bestP) {
#ifdef CHECK_PRUNE
    int refP;
    double ref = bestInsertImpl<true>(r, c, bound, refP);
    double got = bestInsertImpl<false>(r, c, bound, bestP);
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
    return bestInsertImpl<false>(r, c, bound, bestP);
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

#if PENALTY
// Penalised cost of a solution (idea 027).
static double penCost(const vector<GRoute> &routes) {
    double t = 0;
    for (auto &r : routes) t += pval(r);
    return t;
}
#endif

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
#ifndef CAND_ROUTES
#define CAND_ROUTES 20  // reinsert scans at most this many routes of the neighbours (idea 007)
#endif
#ifndef ROUTE_REMOVE_MAX
#define ROUTE_REMOVE_MAX 40  // whole-route ruin only for routes of at most this many customers (idea 007)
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
    int k = 1 + irand(min(N, RUIN_MAX));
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
        if ((int)cur[ri].seq.size() <= ROUTE_REMOVE_MAX) {
            k = N;
            for (int c : cur[ri].seq) take(c);
        } else {  // too big: a single random customer instead
            urand();  // unused draw (left from idea 009), kept so that the random stream stays the same
            take(1 + irand(N));
        }
    }
}

// Candidate routes of reinsert: the distinct live routes of c's neighbours, in neighbour order, at most
// CAND_ROUTES (idea 007). The dedupe mark of a route is stamped with the customer id and never cleared (only
// when the array grows), so a route that was a candidate of c in an earlier call is skipped in a later call
// for c. Measured in idea 013: practically harmless (other customers overwrite the stamps in between); kept
// because changing it would change every decision.
static vector<int> candMark;

static void candRoutes(int c, vector<int> &cand) {
    cand.clear();
    if (candMark.size() != cur.size() + N + 1) candMark.assign(cur.size() + N + 1, -1);
    for (int j : nbr[c]) {
        int ri = routeOf[j];
        if (ri >= 0 && candMark[ri] != c) {
            candMark[ri] = c;
            cand.push_back(ri);
        }
        if ((int)cand.size() >= CAND_ROUTES) break;
    }
}

// Puts c into a new route nr (the singleton {c}, already rebuilt): an empty slot if there is one, else a new
// slot at the end.
static void openRoute(int c, GRoute &nr) {
    int slot = -1;
    for (int ri = 0; ri < (int)cur.size() && slot < 0; ri++)
        if (cur[ri].seq.empty()) slot = ri;
    if (slot < 0) {
        slot = (int)cur.size();
        cur.push_back(GRoute());
        if (candMark.size() < cur.size() + N + 1) candMark.resize(cur.size() + N + 1, -1);
    }
    touch(slot);
    cur[slot] = move(nr);
    routeOf[c] = slot;
}

// Reinserts c into the cheapest place among the routes of its neighbours (all routes if none is feasible),
// or a new route. Returns false if c fits nowhere.
static bool reinsert(int c) {
    static vector<int> cand;
    candRoutes(c, cand);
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
#if PENALTY
        if (rebuild(nr) && pval(nr) < bestDelta) {  // penalised, like the insertion deltas (idea 027)
#else
        if (rebuild(nr) && nr.total < bestDelta) {
#endif
            openRoute(c, nr);
            return true;
        }
    }
    if (bestR < 0) return false;
    touch(bestR);
    insertCustomer(cur[bestR], c, bestP);
    routeOf[c] = bestR;
    return true;
}

static void ruinAndRecreate(vector<GRoute> &start, double endTime, vector<Route> &bestOut) {
    cur = start;
    routeOf.assign(N + 1, -1);
    compact();
    if ((int)nbr.size() != N + 1) buildNeighbors();  // the split starts may have built them (idea 021)
#if PENALTY
    // idea 027: duration and capacity become soft. Start weights from instance quantities: lamM = the cost of one
    // second of rural driving (P0 times the median speed from the depot), lamC = the rural fee per unit of capacity.
    softMode = true;
    vector<double> speed;
    for (int i = 1; i <= N; i++)
        if (TT(0, i) > 0) speed.push_back((double)D(0, i) / TT(0, i));
    double v = 1;
    if (!speed.empty()) {
        nth_element(speed.begin(), speed.begin() + speed.size() / 2, speed.end());
        v = speed[speed.size() / 2];
    }
    const double lamM0 = P[0] * v, lamC0 = (double)S[0] / C;
    lamM = lamM0;
    lamC = lamC0;
    // the start is feasible (built in hard mode), so its penalised cost is its cost
    double curCost = penCost(cur), bestCost = totalCost(cur);
    long long winAcc = 0, winM = 0, winC = 0;  // acceptances in the current 100-iteration window, with excess
    long long accM = 0, accC = 0, accInf = 0, lastImp = 0;
    long long infStreak = 0, escalations = 0;  // iterations with a current duration excess (idea 029)
    bool curInfM = false;
#else
    double curCost = totalCost(cur), bestCost = curCost;
#endif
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
        if (urand() < 0.5) {  // random order, or the customers with the most active days first
            shuffle(removed.begin(), removed.end(), rng);
        } else {
            sort(removed.begin(), removed.end(), [](int x, int y) { return daysOf[x].size() > daysOf[y].size(); });
        }
        bool ok = true;
        for (int c : removed)
            if (!(ok = reinsert(c))) break;
#if PENALTY
        double newCost = ok ? penCost(cur) : INF;
#else
        double newCost = ok ? totalCost(cur) : INF;
#endif
        if (ok && newCost < curCost - temp * log(max(1e-300, urand()))) {
            accepted++;
            curCost = newCost;
            compact();
#if PENALTY
            // only feasible solutions are saved; their penalised cost is their cost
            long long exM = 0, exC = 0;
            for (auto &r : cur) {
                exM += r.sumExcM;
                exC += r.sumExcC;
            }
            curInfM = exM > 0;
            winAcc++;
            winM += exM > 0;
            winC += exC > 0;
            accM += exM > 0;
            accC += exC > 0;
            accInf += exM > 0 || exC > 0;
            if (exM == 0 && exC == 0 && curCost < bestCost - 1e-6) {
                improved++;
                lastImp = iter;
                bestCost = curCost;
                bestOut = toRoutes(cur);
            }
#else
            if (curCost < bestCost - 1e-6) {
                improved++;
                bestCost = curCost;
                bestOut = toRoutes(cur);
            }
#endif
        } else {  // undo
            cur.resize(sizeBefore);
            for (size_t x = 0; x < touchedIdx.size(); x++) cur[touchedIdx[x]] = move(touchedBak[x]);
            for (int c : removed) routeOf[c] = -1;
            for (int ri : touchedIdx)
                for (int c : cur[ri].seq) routeOf[c] = ri;
        }
#if PENALTY
        // every 100 iterations the weights steer the share of accepted solutions with an excess towards 15-25%
        infStreak = curInfM ? infStreak + 1 : 0;
        if (iter % 100 == 0) {
            if (infStreak > 200) {  // idea 029: stuck in the infeasible region, force the way back
                lamM = min(lamM * 2, lamM0 * 1e6);
                escalations++;
                curCost = penCost(cur);
            } else if (winAcc > 0) {
                auto adapt = [&](double &lam, double lam0, long long n) {
                    double fr = (double)n / winAcc;
                    if (fr > 0.25) lam *= 1.2;
                    else if (fr < 0.15) lam *= 0.85;
                    lam = min(max(lam, lam0 / 100), lam0 * 1000);
                };
                double oldM = lamM, oldC = lamC;
                adapt(lamM, lamM0, winM);
                adapt(lamC, lamC0, winC);
                if (lamM != oldM || lamC != oldC) curCost = penCost(cur);
            }
            winAcc = winM = winC = 0;
        }
#endif
    }
    DBG("R&R: %lld iterations, %lld accepted, %lld improvements, best %.0f, routes %zu\n", iter, accepted,
        improved, bestCost, bestOut.size());
#if PENALTY
    softMode = false;
    DBG("PENALTY: lamM %.4g (start %.4g), lamC %.4g (start %.4g); accepted with excess %.1f%% (duration %.1f%%, "
        "capacity %.1f%%); feasible-best updates %lld, last at iteration %lld of %lld; escalations %lld\n",
        lamM, lamM0, lamC, lamC0, 100.0 * accInf / max(1LL, accepted), 100.0 * accM / max(1LL, accepted),
        100.0 * accC / max(1LL, accepted), improved, lastImp, iter, escalations);
#endif
}

// ---------------------------------------------------------------- start: giant tour + optimal split (idea 021)

#ifndef SPLIT_START
#define SPLIT_START 1  // 1: split starts compete with the insertion starts when K < N (ideas 021, 022); 0: never
#endif
#if SPLIT_START
#ifndef SPLIT_MAXLEN
#define SPLIT_MAXLEN 250  // the split considers routes of at most this many customers
#endif
#ifndef SPLIT_END
#define SPLIT_END 0.5  // no giant tour is split after this many (scaled) seconds; the insertion starts get the rest
#endif

// Nearest-neighbour tour from the depot (so it starts at the customer nearest to the depot), then 2-opt on the
// asymmetric d with the depot at both ends. A move reverses p[i..j]; its gain is O(1) from prefix sums of the
// arc lengths in both directions. Candidate moves come from the neighbour lists. Stops at endTime.
static vector<int> nnTwoOptTour(double endTime) {
    vector<char> used(N + 1, 0);
    vector<int> p = {0};
    for (int k = 0; k < N; k++) {
        int prev = p.back(), best = -1;
        for (int j = 1; j <= N; j++)
            if (!used[j] && (best < 0 || D(prev, j) < D(prev, best))) best = j;
        used[best] = 1;
        p.push_back(best);
    }
    p.push_back(0);  // p[0] = p[N + 1] = depot
    vector<long long> fw(N + 2, 0), bw(N + 2, 0);  // fw[k] = sum of d(p[m], p[m + 1]) for m < k; bw reversed
    vector<int> pos(N + 1);
    auto prep = [&]() {
        for (int k = 0; k <= N; k++) {
            fw[k + 1] = fw[k] + D(p[k], p[k + 1]);
            bw[k + 1] = bw[k] + D(p[k + 1], p[k]);
        }
        for (int k = 1; k <= N; k++) pos[p[k]] = k;
    };
    auto gain = [&](int i, int j) {  // length decrease if p[i..j] is reversed (1 <= i < j <= N)
        return (long long)D(p[i - 1], p[i]) + D(p[j], p[j + 1]) - D(p[i - 1], p[j]) - D(p[i], p[j + 1]) +
               (fw[j] - fw[i]) - (bw[j] - bw[i]);
    };
    prep();
    for (bool improved = true; improved;) {
        improved = false;
        for (int i = 1; i <= N; i++) {
#ifndef FIXED_ITERS
            if (elapsed() > endTime) return vector<int>(p.begin() + 1, p.end() - 1);
#endif
            // first improving move with a new arc p[i - 1] -> p[j] or p[i] -> p[j + 1] to a neighbour
            int j = -1;
            for (int b : nbr[p[i - 1]])
                if (pos[b] > i && gain(i, pos[b]) > 0) {
                    j = pos[b];
                    break;
                }
            if (j < 0)
                for (int e : nbr[p[i]])
                    if (pos[e] - 1 > i && gain(i, pos[e] - 1) > 0) {
                        j = pos[e] - 1;
                        break;
                    }
            if (j > 0) {
                reverse(p.begin() + i, p.begin() + j + 1);
                prep();
                improved = true;
            }
        }
    }
    return vector<int>(p.begin() + 1, p.end() - 1);
}

// Angle sweeps around the depot: customers sorted by angle (ties by distance from the depot), one tour per
// start angle k * 45 degrees (rotations of the sorted list; a rotation equal to the previous one is skipped).
static vector<vector<int>> sweepTours() {
    vector<pair<pair<double, int>, int>> key;
    for (int i = 1; i <= N; i++) {
        double a = atan2((double)CY[i], (double)CX[i]);
        if (a < 0) a += 2 * M_PI;
        key.push_back({{a, D(0, i)}, i});
    }
    sort(key.begin(), key.end());
    vector<vector<int>> tours;
    int lastStart = -1;
    for (int k = 0; k < 8; k++) {
        int s = 0;
        while (s < N && key[s].first.first < k * M_PI / 4) s++;
        if (s == N) s = 0;
        if (s == lastStart) continue;
        lastStart = s;
        vector<int> t;
        for (int x = 0; x < N; x++) t.push_back(key[(s + x) % N].second);
        tours.push_back(t);
    }
    return tours;
}

// One day of the route being extended in splitTour: the time map tau -> departure from the last stop (pa, pb as
// in GRoute; pa is the duration without waiting), distance without the return leg, lateness at the current tau,
// max load over the departure and all stops, pickup sum, urban flag, day cost at the current tau.
struct SplitDay {
    int len, last;
    long long pa, pb, d, pen, maxLoad, sumF;
    bool urban;
    double cost;
};

// Optimal split of a giant tour into routes of consecutive customers (Prins 2004): dp[k][j] = cheapest cost of
// the first j customers in k routes (K < N), or dp[0][j] for any number of routes (K >= N). For every start i the
// route i+1..j is extended one customer at a time with its exact cost (all days, optimal tau, = routeCost()).
// Appending touches only the customer's days; a later tau re-simulates the route's days. Feasibility is
// monotone in j (the no-wait duration and the max load only grow), so the extension stops at the first
// infeasible j. Returns false if no feasible split exists.
static bool splitTour(const vector<int> &tour, vector<GRoute> &routes) {
    const bool byCount = K < N;  // the route count is a DP dimension only if K limits it
    const int rows = byCount ? K + 1 : 1;
    vector<vector<double>> dp(rows, vector<double>(N + 1, INF));
    vector<vector<int>> pred(rows, vector<int>(N + 1, -1));
    dp[0][0] = 0;
    vector<SplitDay> sd(Q);
    vector<vector<int>> stops(Q);  // the route's stops per day, for the re-simulation
    auto costOf = [](const SplitDay &s) {  // the formula of dayCost()
        int k = s.urban ? 1 : 0;
        return (double)S[k] + P[k] * (double)max(0LL, s.d + D(s.last, 0) - Dfree[k]) + (double)s.pen;
    };
    for (int i = 0; i < N; i++) {
        bool reach = false;
        for (int k = 0; k < rows; k++) reach |= dp[k][i] < INF;
        if (!reach) continue;
        for (int q = 0; q < Q; q++) {
            sd[q] = {0, 0, 0, NEG, 0, 0, 0, 0, false, 0.0};
            stops[q].clear();
        }
        long long tau = T;
        double total = 0;
        for (int j = i + 1; j <= min(N, i + SPLIT_MAXLEN); j++) {
            int c = tour[j - 1];
            bool ok = true;
            long long tau2 = tau;
            for (int q : daysOf[c]) {
                SplitDay &s = sd[q];
                int prev = s.len ? s.last : 0;
                long long st = max(max(tau + s.pa, s.pb) + TT(prev, c), (long long)A[c]);  // service start
                if (st > B[c]) s.pen += (long long)W[c] * (st - B[c]);
                compose(s.pa, s.pb, TT(prev, c) + V, A[c] + V);
                s.d += D(prev, c);
                s.maxLoad = max(s.maxLoad + E[q][c], s.sumF + F[q][c]);  // c's delivery is on board until c
                s.sumF += F[q][c];
                s.urban |= rcat[c] == 1;
                s.last = c;
                s.len++;
                stops[q].push_back(c);
                if (s.pa + TT(c, 0) > M || s.maxLoad > C) ok = false;
                tau2 = max(tau2, s.pb + TT(c, 0) - M);  // tauLow() of the day: Eq = pb + return leg
            }
#ifdef CHECK_SPLIT
            vector<int> seg(tour.begin() + i, tour.begin() + j);
            int tauRef = 0;
            double ref = routeCost(seg, tauRef);
            if ((ref >= INF) != !ok) {
                fprintf(stderr, "CHECK_SPLIT: i=%d j=%d feasible %d vs routeCost %.6f\n", i, j, (int)ok, ref);
                abort();
            }
#endif
            if (!ok) break;  // monotone: no longer route from i is feasible either
            if (tau2 > tau) {  // later departure: the lateness of every day changes
                tau = tau2;
                total = 0;
                for (int q = 0; q < Q; q++) {
                    SplitDay &s = sd[q];
                    if (!s.len) continue;
                    long long tm = tau, pen = 0;
                    int prev = 0;
                    for (int x : stops[q]) {
                        tm = max(tm + TT(prev, x), (long long)A[x]);
                        if (tm > B[x]) pen += (long long)W[x] * (tm - B[x]);
                        tm += V;
                        prev = x;
                    }
                    s.pen = pen;
                    s.cost = costOf(s);
                    total += s.cost;
                }
            } else {
                for (int q : daysOf[c]) {
                    double nc = costOf(sd[q]);
                    total += nc - sd[q].cost;
                    sd[q].cost = nc;
                }
            }
#ifdef CHECK_SPLIT
            if (tauRef != tau || fabs(ref - total) > 1e-6 * max(1.0, fabs(ref))) {
                fprintf(stderr, "CHECK_SPLIT: i=%d j=%d cost %.6f vs %.6f, tau %lld vs %d\n", i, j, total, ref, tau,
                        tauRef);
                abort();
            }
#endif
            if (!byCount) {
                if (dp[0][i] + total < dp[0][j]) {
                    dp[0][j] = dp[0][i] + total;
                    pred[0][j] = i;
                }
            } else {
                for (int k = 0; k < K; k++)
                    if (dp[k][i] < INF && dp[k][i] + total < dp[k + 1][j]) {
                        dp[k + 1][j] = dp[k][i] + total;
                        pred[k + 1][j] = i;
                    }
            }
        }
    }
    int bk = -1;
    for (int k = 0; k < rows; k++)
        if (dp[k][N] < INF && (bk < 0 || dp[k][N] < dp[bk][N])) bk = k;
    if (bk < 0) return false;
    routes.clear();
    for (int j = N, k = bk; j > 0; k -= byCount ? 1 : 0) {  // back-track the cuts
        int i = pred[k][j];
        GRoute r;
        r.seq.assign(tour.begin() + i, tour.begin() + j);
        rebuild(r);
        routes.push_back(move(r));
        j = i;
    }
    reverse(routes.begin(), routes.end());
#ifdef CHECK_SPLIT
    if (fabs(totalCost(routes) - dp[bk][N]) > 1e-6 * dp[bk][N]) {
        fprintf(stderr, "CHECK_SPLIT: split %.6f vs routes %.6f\n", dp[bk][N], totalCost(routes));
        abort();
    }
#endif
    return true;
}

// Split starts (idea 021): the giant tours (nearest neighbour + 2-opt, then the angle sweeps, each also
// reversed) are split optimally until SPLIT_END; the cheapest split solution goes to best.
static void splitStarts(vector<GRoute> &best, double &bestCost) {
    double t0 = elapsed();
    buildNeighbors();  // for the 2-opt; ruinAndRecreate reuses them
    vector<vector<int>> base = {nnTwoOptTour(t0 + 0.5 * (SPLIT_END - t0))};  // 2-opt gets half of the budget
    double t2opt = elapsed() - t0;
    for (auto &t : sweepTours()) base.push_back(t);
    vector<vector<int>> tours;
    for (auto &t : base) {
        tours.push_back(t);
        tours.push_back(vector<int>(t.rbegin(), t.rend()));
    }
    int done = 0;
    double lastDur = 0;
    for (auto &t : tours) {
#ifndef FIXED_ITERS
        if (done > 0 && elapsed() + 1.2 * lastDur > SPLIT_END) break;
#endif
        double t1 = elapsed();
        vector<GRoute> routes;
        bool ok = splitTour(t, routes);
        lastDur = elapsed() - t1;
        if (ok) DBG("split tour %d: %zu routes, cost %.0f (%.3fs)\n", done, routes.size(), totalCost(routes), lastDur);
        else DBG("split tour %d: no feasible split (%.3fs)\n", done, lastDur);
        done++;
        if (ok && totalCost(routes) < bestCost) {
            bestCost = totalCost(routes);
            best = move(routes);
        }
    }
    DBG("split: %d of %zu tours, best %.0f, 2-opt %.3fs, total %.3fs (scaled), at %.2fs\n", done, tours.size(),
        bestCost, t2opt, elapsed() - t0, elapsed());
}
#endif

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
#ifndef EVAL
    if (getenv("INIT")) {  // idea 025: warm start from a solution file, no construction
        FILE *f = fopen(getenv("INIT"), "r");
        int R = 0;
        if (!f || fscanf(f, "%d", &R) != 1) {
            fprintf(stderr, "INIT: cannot read %s\n", getenv("INIT"));
            exit(1);
        }
        vector<GRoute> start(R);
        vector<char> seen(N + 1, 0);
        int count = 0;
        for (auto &r : start) {
            int m = 0;
            if (fscanf(f, "%lld %d", &r.tau, &m) != 2) {
                fprintf(stderr, "INIT: bad route line\n");
                exit(1);
            }
            r.seq.resize(m);
            for (int &c : r.seq) {
                if (fscanf(f, "%d", &c) != 1 || c < 1 || c > N || seen[c]) {
                    fprintf(stderr, "INIT: bad or duplicated customer\n");
                    exit(1);
                }
                seen[c] = 1;
                count++;
            }
            if (!rebuild(r)) {
                fprintf(stderr, "INIT: infeasible route\n");
                exit(1);
            }
        }
        fclose(f);
        if (count != N) {
            fprintf(stderr, "INIT: %d of %d customers present\n", count, N);
            exit(1);
        }
        DBG("INIT: %d routes, cost %.0f (%.2fs)\n", R, totalCost(start), elapsed());
        vector<Route> out;
        ruinAndRecreate(start, searchEnd, out);
        return out;
    }
#endif
    vector<GRoute> best;
    double bestCost = INF;
    double lastDur = 0;
#if SPLIT_START
    // idea 021: the split starts first, the insertion starts compete with them. Only when the number of routes
    // is limited (idea 022): with K = N the split cuts the tour into too many routes and only costs time.
    if (K < N) splitStarts(best, bestCost);
    double splitBest = bestCost, insBest = INF;
#endif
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
#if SPLIT_START
        insBest = min(insBest, cost);
#endif
        if (cost < bestCost) {
            bestCost = cost;
            best = routes;
        }
    }
#if SPLIT_START
    DBG("starts: split best %.0f, insertion best %.0f\n", splitBest, insBest);
#endif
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
