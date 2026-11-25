// AlgoPro Challenge 2026 - utvonal (route planning).
// Single-file submission: reads the instance from stdin, writes the routes to stdout.
// Build (judge): g++ -DEVAL -std=c++20 -xc++ -O2 -pipe -static -s -o utvonal utvonal.cpp -lm
// Without EVAL, debug information goes to stderr.
#include <bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------- timer

static const auto START = chrono::steady_clock::now();
#ifdef EVAL
#define WORK(i, n) ((void)0)
static double elapsed() { return chrono::duration<double>(chrono::steady_clock::now() - START).count(); }
#else
// Fixed-work benchmark mode (idea 057, non-EVAL builds only): with WORK_RATE set, elapsed() = WORK_T0 + (weighted
// work done) / WORK_RATE, so a run is deterministic for a seed. WORK_W overrides the 6 weights.
enum { W_CALL, W_POS, W_FAST, W_PROP, W_SIM, W_COPY, W_N };
static long long workCnt[W_N];
static double workW[W_N] = {1, 1, 1, 1, 1, 1};
static double fwT0 = 0, fwRate = 0;
#define WORK(i, n) (workCnt[i] += (n))
static double workDone() {
	double w = 0;
	for (int i = 0; i < W_N; i++) w += workW[i] * (double)workCnt[i];
	return w;
}
static double elapsed() {
	if (fwRate > 0) return fwT0 + workDone() / fwRate;
	return chrono::duration<double>(chrono::steady_clock::now() - START).count();
}
static void initFixedWork() {
	if (getenv("WORK_W"))
		sscanf(getenv("WORK_W"), "%lf,%lf,%lf,%lf,%lf,%lf", &workW[0], &workW[1], &workW[2], &workW[3], &workW[4],
			   &workW[5]);
	if (getenv("WORK_RATE")) fwRate = atof(getenv("WORK_RATE"));
	if (getenv("WORK_T0")) fwT0 = atof(getenv("WORK_T0"));
}
#endif
static const double SEARCH_END = 9.9;  // the judge limit is 10 s; 9.9 after judge timeouts at 10.0 (user, 2026-11-23)

#ifdef EVAL
#define DBG(...) ((void)0)
#else
#define DBG(...) fprintf(stderr, __VA_ARGS__)
#endif

// ---------------------------------------------------------------- parameters (override with -DNAME=value)

// start
#ifndef SPLIT_MAXLEN
#define SPLIT_MAXLEN 250  // the split considers routes of at most this many customers
#endif
#ifndef SPLIT_END
#define SPLIT_END 0.5  // no giant tour is split after this many seconds; the insertion starts get the rest
#endif
#ifndef CONSTRUCT_END
#define CONSTRUCT_END 0.15  // multi-start construction stops after this many seconds (ideas 011, 044)
#endif
// ruin
#ifndef RUIN_MAX
#define RUIN_MAX 55  // ruin removes 1 .. min(N, RUIN_MAX) customers (idea 007: 40; idea 133: 55)
#endif
#ifndef RUIN_CW
#define RUIN_CW 0.8  // idea 058: probability that a ruin seed (or the whole route) is chosen by route cost
#endif
#ifndef R_REL
#define R_REL 0.20  // probability of the related ruin (idea 072)
#endif
#ifndef R_STR
#define R_STR 0.75  // cumulative: strings up to here, the rest removes a whole route (idea 072)
#endif
#ifndef REL_P
#define REL_P 0.7  // the related ruin takes each neighbour of the seed with this probability
#endif
#ifndef STR_ROUTES
#define STR_ROUTES 3  // the string ruin cuts strings from up to this many routes
#endif
#ifndef ROUTE_REMOVE_MAX
#define ROUTE_REMOVE_MAX 40  // whole-route ruin only for routes of at most this many customers (idea 007)
#endif
// recreate
#ifndef CAND_ROUTES
#define CAND_ROUTES 20  // reinsert scans at most this many routes of the neighbours (idea 007)
#endif
#ifndef EXTRA_R
#define EXTRA_R 1  // idea 114: extra candidate routes from random neighbours NBR .. NBR_C
#endif
#ifndef NBR_C
#define NBR_C 100  // idea 114: the extra candidate routes come from neighbours NBR .. NBR_C
#endif
#ifndef SLACK_F
#define SLACK_F 1.0  // idea 055: weight of the added no-wait duration in the insertion key, see LAM_F
#endif
// acceptance
#ifndef TEMP_FACTOR
#define TEMP_FACTOR 18.0  // start temperature = TEMP_FACTOR * cost / N (idea 065: judge-level screen; was 6, idea 006)
#endif
#ifndef TEMP_END
#define TEMP_END 1e-3  // end temperature = TEMP_END * start temperature (1e-2, 1e-4 not better)
#endif
#ifndef ACC_C
#define ACC_C 2.0  // idea 139: threshold accepting: a move is accepted below current cost + ACC_C * temp
#endif
#ifndef RESTART_N
#define RESTART_N 700  // idea 193: instances of at most this size run RESTARTS shorter searches, the best is kept
#endif
#ifndef RESTARTS
#define RESTARTS 3
#endif
#ifndef STALL_F
#define STALL_F 0.2  // idea 132: reset to the best after this share of the search without a new best
#endif
#ifndef STALL_GAP
#define STALL_GAP 0.01  // idea 132: ... if the current solution is more than this share above the best
#endif
// fleet minimisation
#ifndef FM_AT
#define FM_AT 0.4  // idea 050: one fleet-minimisation attempt at this fraction of the search time
#endif
#ifndef FM_BUDGET
#define FM_BUDGET 0.5  // idea 050: seconds for that attempt
#endif
#ifndef FM_TRIAL
#define FM_TRIAL 1.5  // idea 050: back to the old solution unless this many seconds find a new best
#endif
#ifndef FM_MARGIN
#define FM_MARGIN 0.05  // idea 125: a route of less relative load is removed instead of the smallest, if below by this
#endif
#ifndef FM_CHOICE
#define FM_CHOICE 3  // idea 153: number of routes tried for the removal, the cheapest repair is kept
#endif
// squeeze (K < N and no start fits K routes)
#ifndef SQ_STEP
#define SQ_STEP 0.02  // idea 156: one route removal attempt per this share of the search
#endif
#ifndef SQ_FM_T
#define SQ_FM_T 0.1  // idea 156: repair budget of one removal attempt (s)
#endif
static const int NBR = 40;           // neighbour lists: the NBR nearest customers
#ifndef BOUND_STOP
#define BOUND_STOP 0.1  // idea 179: a slot this close to the day's lower bound (share of the missing sum) ends the day
#endif
static const int HINT_MIN_DAYS = 3;  // idea 165: the scan starts at the neighbour for customers on at least this many days
static const int FEW_DAYS = 3;       // idea 165: up to this many days the slots are advanced day by day, not by vectors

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

// customers, days, max routes, capacity, max duration of a day, service time, earliest departure
static int N, Q, K, C, M, V, T;
// tariffs (0 = rural, 1 = urban): fixed cost S of a route-day, free distance, price P per distance above it
static long long S[2], Dfree[2];
static double P[2];
static long long G;                         // reference cost of the score
// per customer (index 0 = depot): tariff category, time window A .. B, lateness price W
static vector<int> rcat, A, B, W;
static vector<long long> CX, CY;            // coordinates (informational; only the sweep tours of idea 021)
// Distance and time in one interleaved matrix {d, t}, (N+1)^2, row-major (idea 015: one cache line serves both
// lookups; -6.5% time on t18/t24 under 4 concurrent runs, not slower alone).
struct DT { int d, t; };
static vector<DT> mat;
static int n1;                              // N + 1
static vector<vector<int>> E, F;            // E[q][i], F[q][i]: delivery, pickup (reading and the split)
struct EFp { short e, f; };                 // one day's demand of a customer (both <= C <= 10000)
static vector<EFp> efm;                     // efm[q * n1 + i], after the renumbering
// The active days of a customer as 0/1 bytes: the day slots of a position are running sums of these (3 vector
// additions per customer, no loop over the shared days). Needs at most 250 stops per route-day (see fastSlot).
typedef unsigned char VB __attribute__((vector_size(16)));
struct DayBytes { VB v[3]; };
static vector<DayBytes> dayBytes;
struct Cust { int a, b, w, r; };            // time window, priority, tariff category of a customer
static vector<Cust> cust;
static vector<uint64_t> activeMask;         // bit q set if customer i has demand on day q
static vector<vector<int>> daysOf;          // daysOf[i] = days where i is active

static inline int D(int i, int j) { return mat[(size_t)i * n1 + j].d; }
static inline int TT(int i, int j) { return mat[(size_t)i * n1 + j].t; }

// Idea 067: the customers are renumbered along a nearest-neighbour tour, so that the matrix lookups of a route fall
// near the diagonal and share cache lines. The output maps the ids back (origId).
static vector<int> origId;  // origId[internal id] = input id

static void renumber() {
	origId.resize(n1);
	iota(origId.begin(), origId.end(), 0);
	if (N < 3) return;
	vector<char> used(n1, 0);
	vector<int> ord = {0};
	int at = 0;
	for (int s = 0; s < N; s++) {
		int best = -1;
		int bd = INT_MAX;
		const DT *row = mat.data() + (size_t)at * n1;
		for (int j = 1; j <= N; j++)
			if (!used[j] && row[j].d < bd) {
				bd = row[j].d;
				best = j;
			}
		used[best] = 1;
		ord.push_back(best);
		at = best;
	}
	vector<DT> m2((size_t)n1 * n1);
	for (int i = 0; i < n1; i++) {
		const DT *row = mat.data() + (size_t)ord[i] * n1;
		DT *dst = m2.data() + (size_t)i * n1;
		for (int j = 0; j < n1; j++) dst[j] = row[ord[j]];
	}
	mat.swap(m2);
	auto perm = [&](auto &v) {
		auto w = v;
		for (int i = 0; i < n1; i++) v[i] = w[ord[i]];
	};
	perm(rcat); perm(A); perm(B); perm(W); perm(CX); perm(CY); perm(activeMask);
	for (int q = 0; q < Q; q++) {
		perm(E[q]);
		perm(F[q]);
	}
	origId = ord;
}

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
	renumber();
	efm.resize((size_t)Q * n1);
	for (int q = 0; q < Q; q++)
		for (int i = 0; i < n1; i++) efm[(size_t)q * n1 + i] = EFp{(short)E[q][i], (short)F[q][i]};
	cust.resize(n1);
	dayBytes.resize(n1);
	for (int i = 0; i < n1; i++) {
		unsigned char by[48];
		for (int q = 0; q < 48; q++) by[q] = (unsigned char)(activeMask[i] >> q & 1);
		memcpy(&dayBytes[i], by, 48);
	}
	for (int i = 0; i < n1; i++) cust[i] = Cust{A[i], B[i], W[i], rcat[i]};
	for (int i = 1; i <= N; i++)
		for (int q = 0; q < Q; q++)
			if (activeMask[i] >> q & 1) daysOf[i].push_back(q);
	free(buf);
}

// ---------------------------------------------------------------- route evaluator

static const double INF = 1e30;
static const long long NEG = LLONG_MIN / 4;
static const long long NEG32 = -(1LL << 29);  // idea 154: "no beta" in the 32-bit route arrays

// Pass 1 of a day evaluation, independent of tau. With waiting, the return time is max(tau + Dq, Eq):
// every leg is x -> max(x + t, a) + V, and compositions keep this form. Checks capacity and Dq <= M.
// Returns false if the day is infeasible for every tau; otherwise sets Eq (NEG for an empty day).
static bool dayPass1(const int *seq, int len, int q, long long &Eq) {
	Eq = NEG;
	if (len == 0) return true;
	WORK(W_SIM, len);
	const EFp *ef = efm.data() + (size_t)q * n1;
	long long load = 0;
	for (int k = 0; k < len; k++) load += ef[seq[k]].e;
	if (load > C) return false;
	long long c1 = 0, c2 = NEG;
	int prev = 0;
	for (int k = 0; k < len; k++) {
		int j = seq[k];
		int t = TT(prev, j);
		c1 += t;
		c2 = max(c2 + t, (long long)cust[j].a) + V;
		c1 += V;
		load += ef[j].f - ef[j].e;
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
static double dayCost(long long tau, const int *seq, int len) {
	if (len == 0) return 0.0;
	WORK(W_SIM, len);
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
	for (int q = 0; q < Q; q++) total += dayCost(tau, ds[q].data(), (int)ds[q].size());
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
		for (int q = 0; q < Q; q++) total += dayCost(r.tau, ds[q].data(), (int)ds[q].size());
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
// one array: day q owns dseq[offV[q] .. offV[q + 1]) and uses its first lenV[q] entries (use day() and dayLen()),
// so that copying a route needs no allocation per day. The spare capacity of each day lets an insertion change
// only the inserted customer's days (idea 045).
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
struct PS {  // idea 098, see GRoute::ps
	int cw, key, w, pad;
};

struct GRoute {
	long long tau;
	vector<int> seq;
	vector<int> dseq;
	vector<long long> Eq;
	vector<double> dcost;
	double total;
	vector<int> offV, offS, lenV;
	// idea 154: 32-bit per-stop and per-slot arrays (times, loads, day distances fit; NEG is stored as NEG32)
	vector<int> st, dep, loadAfter, preMax, sufMax;
	vector<int> preA, preB, sufA, sufB;
	vector<int> load0, ddist, ret, dnw;
	vector<long long> dpen;
	vector<char> urban;
	// idea 098: per stop (layout of st) the waiting time summed over the day up to and including the stop (cw),
	// cw + the stop's lateness slack max(0, B - st) (key) and its priority (w). A service-start delay that is x
	// more than cw_{j-1} at stop j delays stop i >= j by max(0, x - cw_i) and costs w_i * max(0, x - key_i).
	vector<PS> ps;
};

// Day sequence q of route r: day(r, q)[0 .. dayLen(r, q)).
static inline const int *day(const GRoute &r, int q) { return r.dseq.data() + r.offV[q]; }
static inline int dayLen(const GRoute &r, int q) { return r.lenV[q]; }
// Spare stops per day in a fresh layout (idea 045).
static inline int daySlack(int len) { return 2 + len / 8; }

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
	WORK(W_SIM, 2 * L + 1);
	const EFp *ef = efm.data() + (size_t)q * n1;
	long long load = 0;
	bool urban = false;
	for (int j = 0; j < L; j++) {
		int c = ds[j];
		load += ef[c].e;
		urban |= cust[c].r == 1;
	}
	r.load0[q] = load;
	long long pm = load, tm = r.tau, d = 0, pen = 0, nw = 0;
	long long pa = 0, pb = NEG32;  // time map tau -> departure from the previous stop
	int prev = 0, cw = 0;
	for (int j = 0; j < L; j++) {
		r.preMax[b + j] = pm;
		r.preA[b + j] = pa;
		r.preB[b + j] = pb;
		int c = ds[j];
		const Cust &cu = cust[c];
		const DT leg = mat[(size_t)prev * n1 + c];
		compose(pa, pb, leg.t + V, cu.a + V);  // travel to c, serve c
		nw += leg.t + V;
		tm += leg.t;
		d += leg.d;
		if (tm < cu.a) {
			cw += (int)(cu.a - tm);
			tm = cu.a;
		}
		if (tm > cu.b) pen += (long long)cu.w * (tm - cu.b);
		r.st[v + j] = tm;
		r.ps[v + j] = PS{cw, cw + (int)max(0LL, cu.b - tm), cu.w, 0};
		tm += V;
		r.dep[v + j] = tm;
		load += ef[c].f - ef[c].e;
		r.loadAfter[v + j] = load;
		pm = max(pm, load);
		prev = c;
	}
	r.preMax[b + L] = pm;
	r.preA[b + L] = pa;
	r.preB[b + L] = pb;
	long long sm = NEG32;
	r.sufMax[b + L] = sm;
	long long sa = 0, sb = NEG32;  // time map arrival at stop j -> return time
	r.sufA[b + L] = sa;
	r.sufB[b + L] = sb;
	for (int j = L - 1, nxt = 0; j >= 0; j--) {
		sm = max(sm, (long long)r.loadAfter[v + j]);
		r.sufMax[b + j] = sm;
		// serve stop j and travel to the next stop: x -> max(x + V + t, A + V + t), then the rest of the day
		int c = ds[j];
		long long t = TT(c, nxt), a = V + t, bb = cust[c].a + V + t;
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

// The same result as simulateDay after a change of the day's stops at the same tau, reusing the unchanged ends: the
// first kf stops and the last `tail` stops are those of the old sequence of oldL stops (the arrays still describe it).
// dE / dF = change of the day's total delivery / pickup. Kept from the old state: the schedule of the first kf stops,
// the time maps from the tail stops to the depot (shifted) and, up to a constant, the loads of both ends.
static void simulateDayPart(GRoute &r, int q, int kf, int tail, int oldL, int dE, int dF) {
	const int L = dayLen(r, q);
	if (L == 0 || oldL == 0) {
		simulateDay(r, q);
		return;
	}
	const int *ds = day(r, q);
	const int v = r.offV[q], b = r.offS[q], t0 = L - tail;  // the tail stops are t0 .. L - 1
	WORK(W_SIM, 2 * L + 1 - kf - tail);
	int *st = r.st.data() + v, *dep = r.dep.data() + v, *la = r.loadAfter.data() + v;
	PS *ps = r.ps.data() + v;
	int *pM = r.preMax.data() + b, *sM = r.sufMax.data() + b;
	int *pA = r.preA.data() + b, *pB = r.preB.data() + b, *sA = r.sufA.data() + b, *sB = r.sufB.data() + b;
	const EFp *ef = efm.data() + (size_t)q * n1;
	// lateness of the kept prefix
	long long pen = 0;
	if (r.dpen[q] != 0)
		for (int j = 0; j < kf; j++) pen += (long long)ps[j].w * max(0, st[j] - cust[ds[j]].b);
	// tail: slots t0 .. L are the old slots oldL - tail .. oldL
	const int sh = L - oldL;
	if (sh > 0) {
		for (int j = L; j >= t0; j--) {
			sA[j] = sA[j - sh];
			sB[j] = sB[j - sh];
			sM[j] = sM[j - sh] + dF;
		}
	} else {
		for (int j = t0; j <= L; j++) {
			sA[j] = sA[j - sh];
			sB[j] = sB[j - sh];
			sM[j] = sM[j - sh] + dF;
		}
	}
	sM[L] = (int)NEG32;
	// prefix loads
	r.load0[q] += dE;
	for (int j = 0; j < kf; j++) la[j] += dE;
	for (int j = 0; j <= kf; j++) pM[j] += dE;
	// forward from stop kf
	long long load = kf == 0 ? r.load0[q] : la[kf - 1], pm = pM[kf], tm = kf == 0 ? r.tau : dep[kf - 1];
	long long pa = pA[kf], pb = pB[kf];
	int prev = kf == 0 ? 0 : ds[kf - 1], cw = kf == 0 ? 0 : ps[kf - 1].cw;
	for (int j = kf; j < L; j++) {
		pM[j] = (int)pm;
		pA[j] = (int)pa;
		pB[j] = (int)pb;
		const int c = ds[j];
		const Cust &cu = cust[c];
		const int t = mat[(size_t)prev * n1 + c].t;
		compose(pa, pb, t + V, cu.a + V);
		tm += t;
		if (tm < cu.a) {
			cw += (int)(cu.a - tm);
			tm = cu.a;
		}
		if (tm > cu.b) pen += (long long)cu.w * (tm - cu.b);
		st[j] = (int)tm;
		ps[j] = PS{cw, cw + (int)max(0LL, cu.b - tm), cu.w, 0};
		tm += V;
		dep[j] = (int)tm;
		load += ef[c].f - ef[c].e;
		la[j] = (int)load;
		pm = max(pm, load);
		prev = c;
	}
	pM[L] = (int)pm;
	pA[L] = (int)pa;
	pB[L] = (int)pb;
	// backward from the slot before the tail
	long long sm = sM[t0], sa = sA[t0], sb = sB[t0];
	int nxt = t0 < L ? ds[t0] : 0;
	for (int j = t0 - 1; j >= 0; j--) {
		sm = max(sm, (long long)la[j]);
		sM[j] = (int)sm;
		const int c = ds[j];
		const long long t = TT(c, nxt);
		long long a = V + t, bb = cust[c].a + V + t;
		compose(a, bb, sa, sb);
		sa = a;
		sb = bb;
		sA[j] = (int)sa;
		sB[j] = (int)sb;
		nxt = c;
	}
	r.dpen[q] = pen;
	r.ret[q] = (int)(tm + TT(prev, 0));
}

static inline void setDayCost(GRoute &r, int q) {
	const int k = r.urban[q] ? 1 : 0;
	r.dcost[q] = r.lenV[q] == 0 ? 0.0
								: (double)S[k] + P[k] * (double)max(0LL, (long long)r.ddist[q] - Dfree[k]) + (double)r.dpen[q];
}

// Simulates every day at r.tau and fills dcost, total and the incremental-evaluation arrays. Needs dseq, offV.
static void simulateDays(GRoute &r) {
	r.offS.resize(Q + 1);
	for (int q = 0; q <= Q; q++) r.offS[q] = r.offV[q] + q;  // one slot more than stops per day
	r.st.resize(r.offV[Q]);
	r.ps.resize(r.offV[Q]);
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
	// count pass: lenV[q] = number of stops on day q, offsets with spare capacity; fill pass in sequence order
	r.lenV.assign(Q, 0);
	for (int c : r.seq)
		for (int q : daysOf[c]) r.lenV[q]++;
	r.offV.resize(Q + 1);
	r.offV[0] = 0;
	for (int q = 0; q < Q; q++) r.offV[q + 1] = r.offV[q] + r.lenV[q] + daySlack(r.lenV[q]);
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
	const int L = dayLen(r, q);
	const PS *ps = r.ps.data() + r.offV[q];
	long long inc = 0;
	for (int j = 0; j < L; j++) {  // idea 098: closed form of the delay propagation
		if (delta <= ps[j].cw) break;
		WORK(W_PROP, 1);
		inc += (long long)ps[j].w * max(0LL, delta - ps[j].key);
	}
	return inc;
}

// Idea 055: insertion key = cost change + LAM_F * added no-wait duration (seconds) on the days that stay within
// the free allowance (where the distance cost is flat). The search objective and the reported cost stay exact;
// only the choice of the insertion position (and of a new route) sees the time a customer uses up there.
// LAM_F = SLACK_F * min(S0, S1) / M, set in main (0 = off).
static double LAM_F = 0;

// Idea 055: the insertion-key extra of the singleton route {c} (see fastSlot).
static double singletonExtra(int c) {
	int t = rcat[c];
	long long d = (long long)D(0, c) + D(c, 0);
	return (double)daysOf[c].size() * ((d <= Dfree[t] ? LAM_F : 0.0) * (double)(TT(0, c) + V + TT(c, 0)));
}

// Result of fastSlot.
enum { FAST_OK = 1, FAST_LATER_TAU = 2, FAST_INFEASIBLE = 3, FAST_LB = 4 };  // FAST_LB: pruned, the cost is a lower bound

static bool ownLate;  // set by fastSlot if c itself is late at the slot

// Cost of day q of route r after inserting c at slot k, at the route's current tau. Returns FAST_OK (cost
// set), FAST_INFEASIBLE (capacity, or the duration even without waiting exceeds M: infeasible for every tau)
// or FAST_LATER_TAU (the duration limit is violated at the current tau, a later tau might work; cost is then
// set to the cost at the current tau, a lower bound of the cost at any later tau). pen = the day's lateness
// cost at the current tau (with c), set together with cost.
__attribute__((always_inline)) static inline int fastSlot(const GRoute &r, int q, int k, int c, double &cost, long long &pen, double &extra, double limit) {
	const int v = r.offV[q], b = r.offS[q], L = r.lenV[q];
	const int *ds = r.dseq.data() + v;
	const EFp ef = efm[(size_t)q * n1 + c];
	WORK(W_FAST, 1);
	if (L >= 250) return FAST_INFEASIBLE;  // the slot counters are bytes
	if (r.preMax[b + k] + ef.e > C) return FAST_INFEASIBLE;
	if ((k == 0 ? r.load0[q] : r.loadAfter[v + k - 1]) + ef.f > C) return FAST_INFEASIBLE;
	if (r.sufMax[b + k] + ef.f > C) return FAST_INFEASIBLE;
	const int prev = k == 0 ? 0 : ds[k - 1];
	const int next = k == L ? 0 : ds[k];
	const DT x1 = mat[(size_t)prev * n1 + c], x2 = mat[(size_t)c * n1 + next], x3 = mat[(size_t)prev * n1 + next];
	const int addT = x1.t + V + x2.t - x3.t;  // added no-wait duration (the diagonal is 0: an empty day adds all)
	if (r.dnw[q] + addT > M) return FAST_INFEASIBLE;
	const Cust &cu = cust[c];
	int tm = (k == 0 ? (int)r.tau : r.dep[v + k - 1]) + x1.t;
	if (tm < cu.a) tm = cu.a;
	long long dpen = r.dpen[q];
	if (tm > cu.b) {
		dpen += (long long)cu.w * (tm - cu.b);
		ownLate = true;
	}
	const int d = r.ddist[q] + x1.d + x2.d - x3.d;
	const int kk = (r.urban[q] | cu.r);
	const double over = (double)max(0, d - (int)Dfree[kk]);
	const double base = (double)S[kk] + P[kk] * over;
	extra = d <= Dfree[kk] ? LAM_F * (double)addT : 0.0;  // idea 055: time only where the distance cost is flat
	// the propagation only adds lateness: once dpen reaches room, cost + extra is at least limit (position pruned)
	const long long room = (long long)min(limit - extra - base, 4e15) + 1;
	if (dpen >= room) {
		cost = base + (double)dpen;
		return FAST_LB;
	}
	// propagate the delay until a service start is unchanged
	const int arr = tm + V + x2.t;
	int ret = r.ret[q];
	if (k == L) {
		ret = arr;
	} else {
		const PS *ps = r.ps.data() + v;
		const int cwBefore = k == 0 ? 0 : ps[k - 1].cw;
		const int da = arr - (r.st[v + k] - (ps[k].cw - cwBefore));  // arrival shift at the old stop k
		if (da >= 0) {  // idea 098: closed form (needs a delay; without the triangle inequality it can be < 0)
			const int x = da + cwBefore;
			int j = k;
			for (; j < L; j++) {
				if (x <= ps[j].cw) break;
				WORK(W_PROP, 1);
				if (x > ps[j].key) {
					dpen += (long long)ps[j].w * (x - ps[j].key);
					if (dpen >= room) {
						cost = base + (double)dpen;
						return FAST_LB;
					}
				}
			}
			if (j == L) ret += x - ps[L - 1].cw;
		} else {
			long long ar = arr;
			int j = k;
			for (; j < L; j++) {
				int sj = ds[j];
				long long ns = max(ar, (long long)A[sj]), os = r.st[v + j];
				if (ns == os) break;
				WORK(W_PROP, 1);
				dpen += (long long)W[sj] * (max(0LL, ns - B[sj]) - max(0LL, os - B[sj]));
				ar = ns + V + TT(sj, j + 1 < L ? ds[j + 1] : 0);
			}
			if (j == L) ret = (int)ar;
		}
	}
	pen = dpen;
	cost = base + (double)dpen;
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
// until a service start is unchanged.
static double laterSlotCost(const GRoute &r, int q, int k, int c, long long tau2, double fastCost, long long fastPen) {
	const int *ds = day(r, q);
	int L = dayLen(r, q), v = r.offV[q];
	int prev = k == 0 ? 0 : ds[k - 1];
	int next = k == L ? 0 : ds[k];
	long long d = r.ddist[q] + D(prev, c) + D(c, next) - D(prev, next);
	int kk = (r.urban[q] || rcat[c] == 1) ? 1 : 0;
	long long dpen = 0;  // lateness change of the stops before the slot
	const PS *ps = r.ps.data() + v;
	const long long dl = tau2 - r.tau;
	for (int j = 0; j < k; j++) {  // idea 098: closed form
		if (dl <= ps[j].cw) {  // from here on the schedule with c at r.tau
			if (dpen == 0) return fastCost;
			return (double)S[kk] + P[kk] * (double)max(0LL, d - Dfree[kk]) + (double)(fastPen + dpen);
		}
		WORK(W_PROP, 1);
		dpen += (long long)ps[j].w * max(0LL, dl - ps[j].key);
	}
	const long long dep0 = k == 0 ? tau2 : r.dep[v + k - 1] + dl - ps[k - 1].cw;  // departure before c
	// c, then the stops from the slot on, compared with the schedule at r.tau without c
	long long tm = max(dep0 + TT(prev, c), (long long)A[c]);
	if (tm > B[c]) dpen += (long long)W[c] * (tm - B[c]);
	long long arr = tm + V + TT(c, next);
	const long long cwBefore = k == 0 ? 0 : ps[k - 1].cw;
	const long long da = k == L ? 0 : arr - (r.st[v + k] - (ps[k].cw - cwBefore));
	if (da >= 0) {  // idea 098: closed form, as in fastSlot
		const long long x = da + cwBefore;
		for (int j = k; j < L; j++) {
			if (x <= ps[j].cw) break;
			WORK(W_PROP, 1);
			dpen += (long long)ps[j].w * max(0LL, x - ps[j].key);
		}
	} else {
		for (int j = k; j < L; j++) {
			int sj = ds[j];
			long long ns = max(arr, (long long)A[sj]), os = r.st[v + j];
			if (ns == os) break;
			WORK(W_PROP, 1);
			dpen += (long long)W[sj] * (max(0LL, ns - B[sj]) - max(0LL, os - B[sj]));
			arr = ns + V + TT(sj, j + 1 < L ? ds[j + 1] : 0);
		}
	}
	return (double)S[kk] + P[kk] * (double)max(0LL, d - Dfree[kk]) + (double)(r.dpen[q] + dpen);
}

#ifdef CHECK_REBUILD
// Debug check: route r (updated incrementally) must equal a fresh rebuild of its sequence, element by element.
static void checkRebuild(const GRoute &r) {
	GRoute ref;
	ref.seq = r.seq;
	bool ok = rebuild(ref);
	auto rel = [](double x, double y) { return fabs(x - y) <= 1e-9 * max(1.0, fabs(y)); };
	// the layouts may differ (spare capacity, idea 045): compare the used entries of every day
	bool same = ok && r.tau == ref.tau && r.lenV == ref.lenV && r.Eq == ref.Eq && r.load0 == ref.load0 &&
				r.ddist == ref.ddist && r.dpen == ref.dpen && r.ret == ref.ret && r.dnw == ref.dnw &&
				r.urban == ref.urban && rel(r.total, ref.total) && r.dcost.size() == ref.dcost.size();
	for (int q = 0; same && q < Q; q++) {
		same = rel(r.dcost[q], ref.dcost[q]);
		int L = r.lenV[q], v = r.offV[q], w = ref.offV[q], b = r.offS[q], bw = ref.offS[q];
		for (int j = 0; same && j < L; j++)
			same = r.dseq[v + j] == ref.dseq[w + j] && r.st[v + j] == ref.st[w + j] &&
				   r.ps[v + j].cw == ref.ps[w + j].cw && r.ps[v + j].key == ref.ps[w + j].key &&
				   r.dep[v + j] == ref.dep[w + j] && r.loadAfter[v + j] == ref.loadAfter[w + j];
		for (int j = 0; same && j <= L; j++)
			same = r.preMax[b + j] == ref.preMax[bw + j] && r.sufMax[b + j] == ref.sufMax[bw + j] &&
				   r.preA[b + j] == ref.preA[bw + j] && r.preB[b + j] == ref.preB[bw + j] &&
				   r.sufA[b + j] == ref.sufA[bw + j] && r.sufB[b + j] == ref.sufB[bw + j];
	}
	if (!same) {
		fprintf(stderr, "CHECK_REBUILD: incremental update differs from rebuild (ok=%d, total %.6f vs %.6f)\n",
				(int)ok, r.total, ref.total);
		abort();
	}
}
#endif

// idea 158: the route's tau changes from r.tau to tauNew. The `changed` days and those whose first service start
// moves are simulated again; on the others only the cumulative waiting (cw, key) moves by -dl. The layout must be
// unchanged (no rebuild). Exact: the same arrays as simulateDays.
static void retimeDays(GRoute &r, long long tauNew, uint64_t changed) {
	long long dl = tauNew - r.tau;
	long long oldTau = r.tau;
	r.tau = tauNew;
	r.total = 0;  // summed in day order, exactly as in simulateDays
	for (int q = 0; q < Q; q++) {
		int L = r.lenV[q];
		if (!(changed >> q & 1) && L > 0) {
			int v = r.offV[q], c0 = r.dseq[v];
			long long st0 = r.st[v];
			bool absorbed = dl > 0 ? dl <= st0 - (oldTau + TT(0, c0)) : st0 == A[c0];
			if (absorbed) {
				WORK(W_COPY, L);
				PS *p = r.ps.data() + v;
				int d = (int)dl;
				for (int j = 0; j < L; j++) {
					p[j].cw -= d;
					p[j].key -= d;
				}
				r.total += r.dcost[q];
				continue;
			}
		}
		simulateDay(r, q);
		r.total += r.dcost[q];
	}
}

// What a removal changed on a day, for simulateDayPart: the first kf and the last `tail` stops are kept, the day had
// oldL stops, its deliveries / pickups changed by dE / dF; urban = an urban stop is left.
struct RemInfo { int kf, tail, oldL, dE, dF; bool urban; };
static RemInfo remInfo[64];

// Removes the marked customers (isRem) from route r and updates r like rebuild() would, but incrementally
// (idea 046): only the days on which a removed customer was active change their sequence and Eq; if tau stays,
// only those days are simulated again, the others keep their data in place (gapped layout, idea 045).
static void removeMarked(GRoute &r, const vector<char> &isRem) {
	WORK(W_COPY, r.seq.size());
	uint64_t mask = 0;
	size_t w = 0;
	for (size_t i = 0; i < r.seq.size(); i++) {
		int c = r.seq[i];
		if (isRem[c]) mask |= activeMask[c];
		else r.seq[w++] = c;
	}
	r.seq.resize(w);
	for (uint64_t m = mask; m; m &= m - 1) {
		int q = __builtin_ctzll(m);
		int *ds = r.dseq.data() + r.offV[q], L = r.lenV[q], k = 0;
		const EFp *ef = efm.data() + (size_t)q * n1;
		int kf = -1, kl = -1, dE = 0, dF = 0;
		bool ur = false;
		for (int j = 0; j < L; j++) {
			const int x = ds[j];
			if (!isRem[x]) {
				ds[k++] = x;
				ur |= cust[x].r == 1;
			} else {
				if (kf < 0) kf = j;
				kl = j;
				dE -= ef[x].e;
				dF -= ef[x].f;
			}
		}
		remInfo[q] = RemInfo{kf, L - 1 - kl, L, dE, dF, ur};
		r.lenV[q] = k;
		dayPass1(ds, k, q, r.Eq[q]);  // removal keeps the day feasible
	}
	long long tau = T;
	for (int q = 0; q < Q; q++) tau = max(tau, tauLow(r.Eq[q]));
	if (tau != r.tau) {
		retimeDays(r, tau, mask);  // idea 158
	} else {
		for (uint64_t m = mask; m; m &= m - 1) {
			const int q = __builtin_ctzll(m), L = r.lenV[q];
			const RemInfo &ri = remInfo[q];
			if (L == 0) {
				simulateDay(r, q);
				continue;
			}
			simulateDayPart(r, q, ri.kf, ri.tail, ri.oldL, ri.dE, ri.dF);
			const int *ds = day(r, q);
			int d = 0, t = 0, u = 0;
			for (int j = 0; j < L; j++) {
				const DT x = mat[(size_t)u * n1 + ds[j]];
				d += x.d;
				t += x.t;
				u = ds[j];
			}
			const DT x = mat[(size_t)u * n1];
			r.ddist[q] = d + x.d;
			r.dnw[q] = t + x.t + L * V;
			r.urban[q] = ri.urban;
			setDayCost(r, q);
		}
		r.total = 0;  // summed in day order, exactly as in simulateDays
		for (int q = 0; q < Q; q++) r.total += r.dcost[q];
	}
#ifdef CHECK_REBUILD
	checkRebuild(r);
#endif
}

// Inserts c at position pos of route r (the position must be feasible, as found by the insertion search) and
// updates r like rebuild() would, but incrementally: the new return-time constants of c's days come from the
// time maps in O(1); if tau does not change, the other days keep their schedule and their place in the arrays
// (idea 045: each day has spare capacity) and only c's days are simulated again. If a day of c is full, the
// route is rebuilt (fresh layout). knownSlot = the slot of c on each of its days (daysOf order), from the insertion
// search (idea 087): the number of customers before pos that are active that day.
static void insertCustomer(GRoute &r, int c, int pos, const int *knownSlot) {
	static vector<int> slot;
	const vector<int> &cd = daysOf[c];
	slot.assign(Q, 0);
	WORK(W_COPY, r.seq.size());
	for (size_t k = 0; k < cd.size(); k++) slot[cd[k]] = knownSlot[k];
	r.seq.insert(r.seq.begin() + pos, c);
	for (int q : cd)
		if (r.lenV[q] == r.offV[q + 1] - r.offV[q]) {  // no spare capacity left on a day of c
			rebuild(r);
#ifdef CHECK_REBUILD
			checkRebuild(r);
#endif
			return;
		}
	// new Eq of c's days (from the old day data, so before anything changes) and the new tau
	for (int q : cd) r.Eq[q] = slotEq(r, q, slot[q], c);
	long long tau = T;
	for (int q = 0; q < Q; q++) tau = max(tau, tauLow(r.Eq[q]));
	for (int q : cd) {
		int *ds = r.dseq.data() + r.offV[q], L = r.lenV[q];  // old length (without c)
		memmove(ds + slot[q] + 1, ds + slot[q], sizeof(int) * (L - slot[q]));
		ds[slot[q]] = c;
		r.lenV[q] = L + 1;
	}
	if (tau != r.tau) {
		retimeDays(r, tau, activeMask[c]);  // idea 158
	} else {
		for (int q : cd) {
			const int k = slot[q], L = r.lenV[q];
			if (L == 1) {
				simulateDay(r, q);
				continue;
			}
			const int *ds = day(r, q);
			const int u = k == 0 ? 0 : ds[k - 1], w = k == L - 1 ? 0 : ds[k + 1];
			const DT x = mat[(size_t)u * n1 + c], y = mat[(size_t)c * n1 + w], z = mat[(size_t)u * n1 + w];
			const EFp ef = efm[(size_t)q * n1 + c];
			simulateDayPart(r, q, k, L - 1 - k, L - 1, ef.e, ef.f);
			r.ddist[q] += x.d + y.d - z.d;
			r.dnw[q] += x.t + y.t - z.t + V;
			r.urban[q] = r.urban[q] || cust[c].r == 1;
			setDayCost(r, q);
		}
		r.total = 0;  // summed in day order, exactly as in simulateDays
		for (int q = 0; q < Q; q++) r.total += r.dcost[q];
	}
#ifdef CHECK_REBUILD
	checkRebuild(r);
#endif
}

// idea 087: the day slots (per day of c, in daysOf order) of the last best position found by bestInsertImpl, so
// that insertCustomer does not count them again
static int insSlot[64];
static vector<long long> minIn;  // idea 126: minIn[c] = min over j != c of TT(j, c)

// idea 179: true if no position of route r can insert c below `bound`. lbAbs[x] = lower bound of the new cost of c's x-th
// day, sumLB = the sum of (lbAbs - old cost). Day by day, lbAbs is replaced by the cheapest slot of the day without the delay
// propagation (which only adds lateness), until the sum reaches the bound.
static bool callExcluded(const GRoute &r, int c, const double *lbAbs, double sumLB, double bound) {
	const double lim = bound + 1e-9 * max(1.0, fabs(bound));  // rounding safety
	if (sumLB >= lim) return true;
	const vector<int> &cd = daysOf[c];
	const DT *const rowC = mat.data() + (size_t)c * n1;
	const int ac = cust[c].a, bc = cust[c].b;
	const double wc = cust[c].w;
	double run = sumLB;
	for (size_t x = 0; x < cd.size(); x++) {
		const int q = cd[x], L = r.lenV[q], v = r.offV[q], b = r.offS[q];
		const int *ds = r.dseq.data() + v, *dep = r.dep.data() + v;
		const EFp ef = efm[(size_t)q * n1 + c];
		const int roomE = (int)C - ef.e, roomF = (int)C - ef.f, roomT = (int)M - r.dnw[q] - (int)V;
		const int kk = r.urban[q] | cust[c].r, dFree = (int)Dfree[kk], dist = r.ddist[q];
		const double base = (double)S[kk] + (double)r.dpen[q], pk = P[kk];
		const double enough = lbAbs[x] + BOUND_STOP * (lim - run);
		double mn = INF;  // no feasible slot: no position can win
		int prev = 0, load = r.load0[q], depP = (int)r.tau;
		for (int k = 0; k <= L; k++) {
			WORK(W_POS, 1);
			const int next = k == L ? 0 : ds[k];
			const DT x1 = mat[(size_t)prev * n1 + c], x2 = rowC[next], x3 = mat[(size_t)prev * n1 + next];
			const int addT = x1.t + x2.t - x3.t, d = dist + x1.d + x2.d - x3.d;
			const bool infeasible = (r.preMax[b + k] > roomE) | (load > roomF) | (r.sufMax[b + k] > roomF) | (addT > roomT);
			if (!infeasible) {
				const double z = base + pk * (double)max(0, d - dFree) + wc * (double)max(0, max(depP + x1.t, ac) - bc) +
								 (d <= dFree ? LAM_F * (double)(addT + (int)V) : 0.0);
				mn = min(mn, z);
				if (z <= enough) break;
			}
			if (k < L) {
				prev = next;
				load = r.loadAfter[v + k];
				depP = dep[k];
			}
		}
		if (mn <= enough) continue;  // stopped early: mn is no lower bound, the day keeps lbAbs
		run += mn - lbAbs[x];
		if (run >= lim) return true;
	}
	return false;
}

// Cheapest insertion of customer c into route r. Returns the cost increase (INF if no feasible position or
// nothing below `bound`) and the position in bestP. Position p means slot cnt[q] of each day q of c; each (day, slot)
// is simulated at most once for pass 1 and once per tau for pass 2. Pruning (idea 010): `run` = sum over c's days of
// (new cost - old cost), days not yet evaluated at their lower bound lbAbs. REF = reference mode for CHECK_PRUNE.
template <bool REF>
static double bestInsertImpl(const GRoute &r, int c, double bound, int &bestP, int hint) {
	static int off[65];  // slot-cache index of c's k-th day at a position: off[k] + slot
	static const int *depAt[64];  // depAt[k][cur[k]] = departure of the stop that c's slot moves past
	static vector<long long> slotTauV, fastPenV, slotEqCV;  // idea 099: slotEqC caches slotEq per slot
	static vector<double> fastExtraV, slotCostV, fastCostV;
	static vector<char> fastStateV;  // 0 unknown, else the fastSlot result
	static vector<pair<long long, double>> restMemo;  // (tau, cost of the days where c is inactive)
	static vector<double> lbAbs;
	const vector<int> &cd = daysOf[c];
	const int nd = (int)cd.size();
	WORK(W_CALL, 1);
	bestP = -1;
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
	if (!REF && callExcluded(r, c, lbAbs.data(), sumLB, bound)) return INF;  // no position can win
	off[0] = 0;
	for (int k = 0; k < nd; k++) off[k + 1] = off[k] + dayLen(r, cd[k]) + 1;
	static char dayLen0[64];  // c's k-th day has stops
	for (int k = 0; k < nd; k++) {
		dayLen0[k] = off[k + 1] - off[k] > 1;
		depAt[k] = r.dep.data() + r.offV[cd[k]] - off[k];
	}
	if (off[nd] > (int)fastStateV.size()) {  // grown only; slotTau / slotEqC are set when fastSlot is evaluated
		slotCostV.resize(off[nd]);
		fastStateV.resize(off[nd]);
		fastCostV.resize(off[nd]);
		fastPenV.resize(off[nd]);
		fastExtraV.resize(off[nd]);
		slotTauV.resize(off[nd]);
		slotEqCV.resize(off[nd]);
	}
	char *const fastState = fastStateV.data();
	double *const slotCost = slotCostV.data(), *const fastCost = fastCostV.data(), *const fastExtra = fastExtraV.data();
	long long *const slotTau = slotTauV.data(), *const fastPen = fastPenV.data(), *const slotEqC = slotEqCV.data();
	restMemo.clear();
	memset(fastState, 0, off[nd]);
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
	// tau lower bound from the days on which c is inactive, and their cost at the current tau
	// (idea 177: computed at the first position that survives the pruning, most calls never need them)
	long long tauRest = T;
	double restCur = 0;
	bool restReady = false;
	auto needRest = [&]() {
		if (restReady) return;
		restReady = true;
		for (uint64_t rm = ~activeMask[c] & (Q >= 64 ? ~0ULL : (1ULL << Q) - 1); rm; rm &= rm - 1) {
			const int q = __builtin_ctzll(rm);
			tauRest = max(tauRest, tauLow(r.Eq[q]));
			restCur += r.dcost[q];
		}
	};
	const uint64_t maskC = activeMask[c];
	static int ord[64];  // idea 129
	for (int k = 0; k < nd; k++) ord[k] = k;
	const long long minInC = minIn[c];
	const int lateFrom = (int)(B[c] - minInC);
	// The scan starts next to the route's neighbour of c (hint), where the best position usually is, so that the
	// bound is tight for the rest: positions p0 .. m, then 0 .. p0 - 1. Ties go to the smaller position.
	int p0 = 0;
	if (hint > 0 && nd >= HINT_MIN_DAYS) {
		p0 = (int)(find(r.seq.begin(), r.seq.end(), hint) - r.seq.begin());
		if (p0 >= m) p0 = 0;
	}
	union {
		VB v[3];
		unsigned char by[48];
	} cnt;  // cnt.by[q] = customers before the position that are active on day q
	const int *const sq = r.seq.data();
	const long long tau0 = r.tau;
	const bool few = nd <= FEW_DAYS;
	for (int phase = 0; phase < (p0 > 0 ? 2 : 1); phase++) {
		const int pFrom = phase == 0 ? p0 : 0, pTo = phase == 0 ? m : p0 - 1;
		if (few) {
			cnt.v[0] = cnt.v[1] = cnt.v[2] = VB{};
			for (int i = 0; i < pFrom; i++)
				for (uint64_t sh = activeMask[sq[i]] & maskC; sh; sh &= sh - 1) cnt.by[__builtin_ctzll(sh)]++;
		} else {
			VB x0{}, x1{}, x2{};
			for (int i = 0; i < pFrom; i++) {
				const DayBytes &db = dayBytes[sq[i]];
				x0 += db.v[0];
				x1 += db.v[1];
				x2 += db.v[2];
			}
			cnt.v[0] = x0;
			cnt.v[1] = x1;
			cnt.v[2] = x2;
		}
		ownLate = false;
		for (int p = pFrom; p <= pTo; p++) {
			if (p > pFrom) {
				// only c's days matter: a position after a customer without a common day has the same day sequences
				const int a = sq[p - 1];
				uint64_t sh = activeMask[a] & maskC;
				if (few) {
					if (!sh) continue;
					for (; sh; sh &= sh - 1) cnt.by[__builtin_ctzll(sh)]++;
				} else {
					const DayBytes &db = dayBytes[a];
					cnt.v[0] += db.v[0];
					cnt.v[1] += db.v[1];
					cnt.v[2] += db.v[2];
					if (!sh) continue;
				}
			}
			double lim = min(bound, best);
			const double limP = lim + 1e-9 * max(1.0, fabs(lim));  // prune only above this (rounding safety)
			// idea 126: c's service start at a later position is at least the departure of its predecessor here plus the fastest
			// arrival at c: its lateness plus the day lower bounds bounds this and every later position.
			if (!REF && ownLate) {
				ownLate = false;
				long long lateSum = 0;
				for (int k = 0; k < nd; k++) {
					const int j = cnt.by[cd[k]];
					const int tm = (j == 0 ? (int)(dayLen0[k] ? tau0 : 0) : depAt[k][off[k] + j - 1]) - lateFrom;
					if (tm > 0 && dayLen0[k]) lateSum += tm;
				}
				if (lateSum > 0 && sumLB + (double)W[c] * (double)lateSum >= limP) break;
			}
			// fast path: every day of c feasible at the current tau -> tau stays optimal
			double runFast;
			{
				double run = sumLB;
				bool fastOk = true, pruned = false, infeasible = false;
				for (int t = 0; t < nd; t++) {
					const int k = ord[t];  // idea 129: the day that ruled out the last position first
					int idx = off[k] + cnt.by[cd[k]];
					WORK(W_POS, 1);
					if (fastState[idx] == 0 ||
						(fastState[idx] == FAST_LB && run + fastCost[idx] - lbAbs[k] + fastExtra[idx] < limP)) {
						fastState[idx] = (char)fastSlot(r, cd[k], idx - off[k], c, fastCost[idx], fastPen[idx],
														fastExtra[idx], REF ? INF : limP - run + lbAbs[k]);
						slotTau[idx] = -1;
						slotEqC[idx] = NEG;
					}
					if (fastState[idx] == FAST_INFEASIBLE) {
#ifdef CHECK_FAST
						build(k, (int)cnt.by[cd[k]]);
						long long Eq;
						if (dayPass1(tmp.data(), (int)tmp.size(), cd[k], Eq)) {
							fprintf(stderr, "CHECK_FAST: infeasible claimed for a feasible slot\n");
							abort();
						}
#endif
						infeasible = true;
						if (t > 0) swap(ord[0], ord[t]);
						break;
					}
					if (fastState[idx] == FAST_LATER_TAU) fastOk = false;
					// costs at the current tau are lower bounds of the costs at any later tau; the extra is >= 0
					run += fastCost[idx] - lbAbs[k] + fastExtra[idx];
					if (!REF && run >= limP) {
						pruned = true;
						if (t > 0) swap(ord[0], ord[t]);
						break;
					}
				}
				if (pruned || infeasible) continue;
				needRest();
				double total = restCur;
				runFast = run;
				// idea 129: the exact total in day order, as without the reordering
				for (int k = 0; k < nd; k++) total += fastCost[off[k] + cnt.by[cd[k]]];
				if (fastOk) {
#ifdef CHECK_FAST
					double slow = restCur;
					for (int k = 0; k < nd; k++) {
						build(k, (int)cnt.by[cd[k]]);
						long long Eq;
						if (!dayPass1(tmp.data(), (int)tmp.size(), cd[k], Eq) || tauLow(Eq) > r.tau) abort();
						slow += dayCost(r.tau, tmp.data(), (int)tmp.size());
					}
					if (fabs(slow - total) > 1e-6 * max(1.0, fabs(slow))) {
						fprintf(stderr, "CHECK_FAST mismatch: fast %.6f slow %.6f\n", total, slow);
						abort();
					}
#endif
					double delta = total - r.total;
					if (LAM_F > 0)
						for (int k = 0; k < nd; k++) delta += fastExtra[off[k] + cnt.by[cd[k]]];
					if (delta < best || (phase == 1 && delta == best && bestP >= p0)) {
						best = delta;
						bestP = p;
						for (int k = 0; k < nd; k++) insSlot[k] = (int)cnt.by[cd[k]];
					}
					continue;
				}
			}
			// slow path (the duration limit forces a later tau). The fast path above has evaluated every day of c at
			// this position (none infeasible), so the new tau follows from the days' return-time constants.
			long long tau = tauRest;
			for (int k = 0; k < nd; k++) {
				long long &Eq = slotEqC[off[k] + cnt.by[cd[k]]];
				if (Eq == NEG) Eq = slotEq(r, cd[k], (int)cnt.by[cd[k]], c);
#ifdef CHECK_FAST
				build(k, (int)cnt.by[cd[k]]);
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
					const double room = REF ? INF : limP - runFast;
					bool cut = false;
					for (int q = 0; q < Q; q++)
						if (!(activeMask[c] >> q & 1) && dayLen(r, q) > 0) {
							inc += lateIncrease(r, q, tau - r.tau);
							if ((double)inc >= room) {
								cut = true;
								break;
							}
						}
					if (cut) continue;
					rest = restCur + (double)inc;
#ifdef CHECK_FAST
					double slowRest = 0;
					for (int q = 0; q < Q; q++)
						if (!(activeMask[c] >> q & 1))
							slowRest += dayCost(tau, day(r, q), dayLen(r, q));
					if (fabs(slowRest - rest) > 1e-6 * max(1.0, fabs(slowRest))) {
						fprintf(stderr, "CHECK_FAST rest mismatch: %.6f vs %.6f\n", rest, slowRest);
						abort();
					}
#endif
					restMemo.push_back({tau, rest});
				}
			}
			// the costs at the current tau (runFast) are lower bounds of the costs at the later tau
			double total = rest, run = runFast + (rest - restCur);
			if (!REF && run >= limP) continue;
			bool pruned = false;
			for (int k = 0; k < nd; k++) {
				int idx = off[k] + cnt.by[cd[k]];
				WORK(W_POS, 1);
				if (slotTau[idx] != tau) {
					slotCost[idx] = laterSlotCost(r, cd[k], idx - off[k], c, tau, fastCost[idx], fastPen[idx]);
					slotTau[idx] = tau;
#ifdef CHECK_FAST
					build(k, (int)cnt.by[cd[k]]);
					double ref = dayCost(tau, tmp.data(), (int)tmp.size());
					if (fabs(ref - slotCost[idx]) > 1e-9 * max(1.0, fabs(ref))) {
						fprintf(stderr, "CHECK_FAST: later-tau cost %.6f, simulated %.6f\n", slotCost[idx], ref);
						abort();
					}
#endif
				}
				total += slotCost[idx] + fastExtra[idx];
				run += slotCost[idx] - fastCost[idx];
				if (!REF && run >= limP) {
					pruned = true;
					break;
				}
			}
			if (pruned) continue;
			double delta = total - r.total;
			if (delta < best || (phase == 1 && delta == best && bestP >= p0)) {
				best = delta;
				bestP = p;
				for (int k = 0; k < nd; k++) insSlot[k] = (int)cnt.by[cd[k]];
			}
		}
	}
	return best;
}

static double bestInsertInRoute(const GRoute &r, int c, double bound, int &bestP, int hint = 0) {
#ifdef CHECK_PRUNE
	int refP;
	double ref = bestInsertImpl<true>(r, c, bound, refP, 0);
	double got = bestInsertImpl<false>(r, c, bound, bestP, hint);
	// a result at or above `bound` is never used by the callers, anything below it must be the exact minimum
	double tol = 1e-9 * max(1.0, fabs(ref));
	bool bad;
	if (ref < bound - tol) bad = !(fabs(got - ref) <= tol);  // not the position: near-ties depend on the scan order (idea 165)
	else bad = got < bound - tol;
	if (bad) {
		fprintf(stderr, "CHECK_PRUNE mismatch: c=%d bound=%.6f ref=%.6f (p=%d) got=%.6f (p=%d)\n", c, bound, ref,
				refP, got, bestP);
		abort();
	}
	return got;
#else
	return bestInsertImpl<false>(r, c, bound, bestP, hint);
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
			openOk = rebuild(nr) &&
					 (bestR < 0 || nr.total + singletonExtra(c) < bestDelta);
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

static vector<vector<int>> nbr;  // nbr[i] = the NBR nearest customers by d[i][j] + d[j][i]
static vector<vector<int>> nbrC;  // idea 114: the NBR_C nearest (the first NBR are nbr)

static void buildNeighbors() {
	nbr.assign(N + 1, {});
	nbrC.assign(N + 1, {});
	vector<pair<int, int>> v;
	for (int i = 1; i <= N; i++) {
		v.clear();
		for (int j = 1; j <= N; j++)
			if (j != i) v.push_back({D(i, j) + D(j, i), j});
		int L = min(NBR_C, (int)v.size());
		partial_sort(v.begin(), v.begin() + L, v.end());
		for (int k = 0; k < min(NBR, L); k++) nbr[i].push_back(v[k].second);
		for (int k = 0; k < L; k++) nbrC[i].push_back(v[k].second);
	}
}

// Current solution of the search. Empty routes may exist during an iteration; they are removed on acceptance.
static vector<GRoute> cur;
static vector<int> routeOf;  // route index of each customer, -1 while removed
static vector<int> touchedIdx;
static vector<vector<int>> touchedSeq;  // idea 059: only the sequences are backed up
static vector<char> isTouched;
static size_t sizeBefore;

static void touch(int ri) {
	if (ri >= (int)sizeBefore || isTouched[ri]) return;
	isTouched[ri] = 1;
	WORK(W_COPY, cur[ri].dseq.size());
	touchedIdx.push_back(ri);
	if (touchedSeq.size() < touchedIdx.size()) touchedSeq.resize(touchedIdx.size());
	touchedSeq[touchedIdx.size() - 1] = cur[ri].seq;  // reuses the vector's capacity
}

// Undo of a rejected move that took the given customers out of their routes: the touched routes get their old
// sequence back and are rebuilt, which recomputes exactly the same days, tau and costs (idea 059).
static void undoMove(const vector<int> &moved) {
	cur.resize(sizeBefore);
	for (size_t x = 0; x < touchedIdx.size(); x++) {
		GRoute &r = cur[touchedIdx[x]];
		r.seq.swap(touchedSeq[x]);
		rebuild(r);
	}
	for (int c : moved) routeOf[c] = -1;
	for (int ri : touchedIdx)
		for (int c : cur[ri].seq) routeOf[c] = ri;
}

static void beginMove() {
	sizeBefore = cur.size();
	isTouched.assign(sizeBefore, 0);
	touchedIdx.clear();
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

// Idea 058: a ruin seed from a route chosen with probability proportional to its cost, then a uniform customer of it.
static int costRoute() {
	double sum = 0;
	for (auto &r : cur) sum += r.total;
	double x = urand() * sum;
	int ri = 0;
	for (; ri + 1 < (int)cur.size(); ri++) {
		x -= cur[ri].total;
		if (x < 0 && !cur[ri].seq.empty()) break;
	}
	while (cur[ri].seq.empty()) ri = (ri + 1) % (int)cur.size();
	return ri;
}
static int seedCustomer() {
	if (urand() < RUIN_CW) {
		const vector<int> &seq = cur[costRoute()].seq;
		return seq[irand((int)seq.size())];
	}
	return 1 + irand(N);
}

// Ruin operator mix: related with probability R_REL, strings with R_STR - R_REL, else a whole route.
// Idea 072 (judge-level screen): related 0.20, strings 0.55, whole route 0.25.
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
	if (u < R_REL) {  // related: seed + nearest neighbours
		int s = seedCustomer();
		take(s);
		for (int j : nbr[s]) {
			if ((int)removed.size() >= k) break;
			if (urand() < REL_P) take(j);
		}
	} else if (u < R_STR) {  // strings around the seed and its neighbours, in up to 3 routes
		int s = seedCustomer();
		vector<int> rts = {routeOf[s]};
		vector<int> centers = {s};
		for (int j : nbr[s]) {
			if ((int)rts.size() >= STR_ROUTES) break;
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
	} else {  // a whole route
		int ri = urand() < RUIN_CW ? costRoute() : irand((int)cur.size());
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
static vector<int> candHint;  // the neighbour of c that gave each candidate route

static void candRoutes(int c, vector<int> &cand) {
	cand.clear();
	candHint.clear();
	if (candMark.size() != cur.size() + N + 1) candMark.assign(cur.size() + N + 1, -1);
	for (int j : nbr[c]) {
		int ri = routeOf[j];
		if (ri >= 0 && candMark[ri] != c) {
			candMark[ri] = c;
			cand.push_back(ri);
			candHint.push_back(j);
		}
		if ((int)cand.size() >= CAND_ROUTES) break;
	}
	// idea 114: up to EXTRA_R more routes, from random farther neighbours (village customers see few routes)
	if ((int)nbrC[c].size() > NBR) {
		int span = (int)nbrC[c].size() - NBR, added = 0;
		for (int t = 0; t < 2 * EXTRA_R && added < EXTRA_R; t++) {
			int j = nbrC[c][NBR + irand(span)];
			int ri = routeOf[j];
			if (ri >= 0 && candMark[ri] != c) {
				candMark[ri] = c;
				cand.push_back(ri);
				candHint.push_back(j);
				added++;
			}
		}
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

// Cost of the singleton route {c} (INF if infeasible). It depends on c only, so it is computed once instead of
// building and simulating the route {c} in every reinsert (idea 042).
static double singletonCost(int c) {
	static vector<double> memo;
	if (memo.empty()) memo.assign(N + 1, -1);
	if (memo[c] < 0) {
		GRoute nr;
		nr.seq = {c};
		memo[c] = rebuild(nr) ? nr.total + singletonExtra(c) : INF;
	}
	return memo[c];
}

static double segScale = 1;  // idea 193: share of one search in the total search time
static int routeCap;  // reinsert opens a route only while fewer routes than this are live (K; less in fleetMin)

static bool homeOn = false;  // only in the recreate of the main loop
static vector<int> oldRoute, oldPred;  // of the customers of the last ruin: the route and the last stop before it that stays

// Before the marked customers are removed from the touched routes (idea 167).
static void rememberOldPlaces(const vector<char> &isRem) {
	for (int ri : touchedIdx) {
		int kept = cur[ri].seq[0];  // not in the route any more if it is removed too: ignored by reinsert
		for (int c : cur[ri].seq)
			if (isRem[c]) oldRoute[c] = ri, oldPred[c] = kept;
			else kept = c;
	}
}

// Reinserts c into the cheapest place among the routes of its neighbours (all routes if none is feasible),
// or a new route. Returns false if c fits nowhere.
static bool reinsert(int c) {
	static vector<int> cand;
	candRoutes(c, cand);
	double bestDelta = INF;
	int bestR = -1, bestP = -1;
	static int bestSlot[64];
	const int nd = (int)daysOf[c].size();
	auto scan = [&](int ri, int hint) {
		if (cur[ri].seq.empty()) return;
		int p;
		double delta = bestInsertInRoute(cur[ri], c, bestDelta, p, hint);
		if (delta < bestDelta) {
			bestDelta = delta;
			bestR = ri;
			bestP = p;
			memcpy(bestSlot, insSlot, sizeof(int) * nd);
		}
	};
	// idea 174: the old route, if it still has customers, is always a candidate (main loop only)
	if (homeOn && oldRoute[c] >= 0 && oldRoute[c] < (int)cur.size() && !cur[oldRoute[c]].seq.empty() &&
		find(cand.begin(), cand.end(), oldRoute[c]) == cand.end()) {
		cand.push_back(oldRoute[c]);
		candHint.push_back(routeOf[oldPred[c]] == oldRoute[c] ? oldPred[c] : 0);
	}
	// idea 167: most removed customers return to their old route (78-94%), so it is scanned first: a tight bound early
	for (size_t x = 0; x < cand.size(); x++)
		if (cand[x] == oldRoute[c]) {
			swap(cand[0], cand[x]);
			swap(candHint[0], candHint[x]);
			if (routeOf[oldPred[c]] == cand[0]) candHint[0] = oldPred[c];
			break;
		}
	for (size_t x = 0; x < cand.size(); x++) scan(cand[x], candHint[x]);
	if (bestR < 0)
		for (int ri = 0; ri < (int)cur.size(); ri++) scan(ri, 0);
	if (liveRoutes() < routeCap && singletonCost(c) < bestDelta) {
		GRoute nr;
		nr.seq = {c};
		rebuild(nr);
		openRoute(c, nr);
		return true;
	}
	if (bestR < 0) return false;
	touch(bestR);
	insertCustomer(cur[bestR], c, bestP, bestSlot);
	routeOf[c] = bestR;
	return true;
}

// Pool repair of ideas 050/056: the customers of U are not in any route (routeOf = -1). Each iteration ruins near
// a pooled customer and reinserts the ruined and the pooled customers, those absent most often first; it is
// accepted if the pool shrinks, or keeps its size with a smaller sum of absence counts. Returns true when the
// pool is empty (cur complete); otherwise cur is partial and the caller restores it.
static bool repairPool(vector<int> U, double endTime, [[maybe_unused]] const char *tag) {
	vector<long long> absn(N + 1, 0);
	vector<int> removed, order, nu;
	vector<char> isRem(N + 1, 0);
	long long sumAbs = 0;
	[[maybe_unused]] long long it = 0;  // for the debug output
	while (!U.empty() && elapsed() < endTime) {
		it++;
		beginMove();
		removed.clear();
		int k = 1 + irand(min(N, RUIN_MAX)), s = U[irand((int)U.size())];
		for (int j : nbr[s]) {
			if ((int)removed.size() >= k) break;
			if (routeOf[j] >= 0 && !isRem[j] && urand() < 0.7) {
				isRem[j] = 1;
				removed.push_back(j);
			}
		}
		for (int c : removed) touch(routeOf[c]);
		for (int ri : touchedIdx) removeMarked(cur[ri], isRem);
		for (int c : removed) {
			routeOf[c] = -1;
			isRem[c] = 0;
		}
		order = removed;
		order.insert(order.end(), U.begin(), U.end());
		shuffle(order.begin(), order.end(), rng);
		stable_sort(order.begin(), order.end(), [&](int x, int y) { return absn[x] > absn[y]; });
		nu.clear();
		for (int c : order)
			if (!reinsert(c)) nu.push_back(c);
		long long nsum = 0;
		for (int c : nu) nsum += absn[c];
		if (nu.size() < U.size() || (nu.size() == U.size() && nsum < sumAbs)) {
			U = nu;
			compact();
		} else {  // undo
			undoMove(order);
		}
		sumAbs = 0;
		for (int c : U) sumAbs += ++absn[c];
	}
	DBG("%s: %s after %lld iterations (pool %zu)\n", tag, U.empty() ? "done" : "failed", it, U.size());
	return U.empty();
}

// Empties route ri of the R routes and repairs the solution with at most R - 1 routes until endTime.
static bool removeRoute(int ri, int R, double endTime) {
	vector<int> U = cur[ri].seq;
	cur.erase(cur.begin() + ri);
	reindex();
	for (int c : U) routeOf[c] = -1;
	int capSave = routeCap;
	routeCap = R - 1;
	bool ok = repairPool(U, endTime, "fleetMin");
	routeCap = capSave;
	return ok;
}

// Idea 050, fleet minimisation (SISR style): empties a route (the one with the fewest customers, or by relative load,
// ideas 125/153) and repairs the solution without opening a route (repairPool). Returns true with cur = a complete
// solution with one route fewer; otherwise cur is restored.
static bool fleetMin(double endTime) {
	compact();
	int R = (int)cur.size();
	if (R <= 1) return false;
	vector<GRoute> save = cur;
	int r = 0;
	for (int i = 1; i < R; i++)
		if (cur[i].seq.size() < cur[r].seq.size()) r = i;
	if (K >= N) {
		// idea 125: visits per running day, relative to the mean of the routes of the same class (a route is
		// rural if it runs at the rural tariff on most of its days). Urban routes on the grouped type are filled
		// by the 8-11 window, so the smallest route is often an urban one whose removal cannot be repaired
		// cheaply, while an underloaded rural route can be.
		double sum[2] = {0, 0};
		int cnt[2] = {0, 0};
		vector<double> load(R);
		vector<int> cls(R);
		for (int i = 0; i < R; i++) {
			int n = 0, a = 0;
			long long v = 0;
			for (int q = 0; q < Q; q++)
				if (cur[i].lenV[q] > 0) a++, n += !cur[i].urban[q], v += cur[i].lenV[q];
			cls[i] = 2 * n > a ? 0 : 1;
			load[i] = a > 0 ? (double)v / a : 0;
			sum[cls[i]] += load[i];
			cnt[cls[i]]++;
		}
		auto rel = [&](int i) { return load[i] / max(1e-9, sum[cls[i]] / cnt[cls[i]]); };
		int rr = r;
		for (int i = 0; i < R; i++)
			if (rel(i) < rel(rr)) rr = i;
		if (rel(rr) < rel(r) - FM_MARGIN) r = rr;
		// idea 153: also tries the next routes by relative load and keeps the cheapest repair
		vector<int> ord;
		for (int i = 0; i < R; i++)
			if (i != r) ord.push_back(i);
		sort(ord.begin(), ord.end(), [&](int x, int y) { return rel(x) < rel(y); });
		vector<int> cands = {r};
		for (int i : ord)
			if ((int)cands.size() < FM_CHOICE) cands.push_back(i);
		vector<GRoute> bestState;
		double bestC = INF;
		for (size_t t = 0; t < cands.size(); t++) {
			cur = save;
			reindex();
			double now = elapsed();
			if (removeRoute(cands[t], R, now + (endTime - now) / (double)(cands.size() - t))) {
				compact();
				double c = totalCost(cur);
				DBG("fleetMin choice %zu (route %d, rel %.2f): cost %.0f\n", t, cands[t], rel(cands[t]), c);
				if (c < bestC) {
					bestC = c;
					bestState = cur;
				}
			}
		}
		if (bestC < INF) {
			cur = move(bestState);
			reindex();
			DBG("fleetMin: %d -> %d routes: done (choice)\n", R, R - 1);
			return true;
		}
		cur = move(save);
		reindex();
		return false;
	}
	bool ok = removeRoute(r, R, endTime);
	DBG("fleetMin: %d -> %d routes: %s\n", R, R - 1, ok ? "done" : "failed");
	if (ok) return true;
	cur = move(save);
	reindex();
	return false;
}

static vector<GRoute> sqFallback;  // idea 156: the best start with at most K routes, output until the squeeze ends
static vector<double> switchLB;  // idea 130: bound of the tariff-switch saving of an urban customer's insertion

// Idea 130: lower bound (<= 0) of the total cost change of inserting the removed customers; sets switchLB of the
// urban ones. An insertion never lowers the cost, except an urban customer joining a rural-only day (at most
// S0 - S1 per day). Such a day can only be one that is rural-only now or one where a removed rural customer is
// active (urban insertions never create one).
static double switchBound(const vector<int> &removed) {
	static vector<char> ruralDay;
	ruralDay.assign(Q, 0);
	for (auto &rt : cur)
		for (int q = 0; q < Q; q++)
			if (rt.lenV.size() && rt.lenV[q] > 0 && !rt.urban[q]) ruralDay[q] = 1;
	for (int c : removed)
		if (rcat[c] == 0)
			for (int q : daysOf[c]) ruralDay[q] = 1;
	double lb = 0;
	for (int c : removed)
		if (rcat[c] == 1) {
			int n = 0;
			for (int q : daysOf[c]) n += ruralDay[q];
			switchLB[c] = (double)max(0LL, S[0] - S[1]) * n;
			lb -= switchLB[c];
		}
	return lb;
}

// The main search: ruin and recreate with threshold accepting from `start` until endTime; the best solution is
// written to bestOut.
#define SP_T 0.12  // idea 210: seconds kept for the partition of the pooled routes (N <= RESTART_N)
#define SP_OPS 40000000LL
#define SP_FROM 0.3
// idea 210: the routes of the new bests of the runs, and an exact partition of them
typedef bitset<RESTART_N + 1> SpSet;
static vector<double> spCost, spShare;
static vector<SpSet> spCov;
static vector<Route> spRoute;
static unordered_map<uint64_t, int> spIdx;
static vector<int> spSel, spBestSel;
static double spBest;
static long long spOps;
static double spEnd;

static void spAdd(const vector<GRoute> &rs) {
	for (auto &r : rs) {
		if (r.seq.empty()) continue;
		uint64_t h = 0;
		for (int c : r.seq) {
			uint64_t z = (c + 1) * 0x9E3779B97F4A7C15ULL;
			z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
			h += z ^ (z >> 27);
		}
		auto it = spIdx.try_emplace(h, (int)spCost.size());
		if (it.second) {
			spCost.push_back(r.total);
			spRoute.push_back({(int)r.tau, r.seq});
		} else if (r.total < spCost[it.first->second]) {
			spCost[it.first->second] = r.total;
			spRoute[it.first->second] = {(int)r.tau, r.seq};
		}
	}
}

static void spDfs(const SpSet &un, double cost, double lb, const vector<int> &cand) {
	if (un.none()) {
		if (cost < spBest) spBest = cost, spBestSel = spSel;
		return;
	}
	if (elapsed() >= spEnd) spOps = 0;
	if ((int)spSel.size() >= K || spOps <= 0) return;
	vector<int> cnt(N + 1, 0), br, sub;
	for (int r : cand) {
		spOps -= (long long)spRoute[r].seq.size();
		for (int c : spRoute[r].seq) cnt[c]++;
	}
	int pick = 0;
	for (int c = 1; c <= N; c++)
		if (un[c] && (!pick || cnt[c] < cnt[pick])) pick = c;
	for (int r : cand)
		if (spCov[r][pick]) br.push_back(r);
	sort(br.begin(), br.end(), [&](int a, int b) {
		return spCost[a] * (double)spRoute[b].seq.size() < spCost[b] * (double)spRoute[a].seq.size();
	});
	for (int r : br) {
		double l2 = lb;
		for (int c : spRoute[r].seq) l2 -= spShare[c];
		if (cost + spCost[r] + l2 >= spBest - 1e-6 * spBest) continue;
		const SpSet u2 = un & ~spCov[r];
		sub.clear();
		for (int x : cand)
			if ((spCov[x] & ~u2).none()) sub.push_back(x);
		spOps -= 12 * (long long)cand.size();
		spSel.push_back(r);
		spDfs(u2, cost + spCost[r], l2, sub);
		spSel.pop_back();
		if (spOps <= 0) return;
	}
}

// Replaces sol by the cheapest partition of the customers into pooled routes found, if it is cheaper.
static void spSolve(vector<Route> &sol, double endTime) {
	spCov.resize(spCost.size());
	spShare.assign(N + 1, 1e300);
	vector<int> cand;
	for (int r = 0; r < (int)spCost.size(); r++) {
		for (int c : spRoute[r].seq) {
			spCov[r][c] = 1;
			spShare[c] = min(spShare[c], spCost[r] / (double)spRoute[r].seq.size());
		}
		cand.push_back(r);
	}
	SpSet un;
	double lb = 0;
	for (int c = 1; c <= N; c++) {
		un[c] = 1;
		lb += spShare[c];
	}
	spBest = solutionCost(sol);
	spOps = SP_OPS;
	spEnd = endTime;
	spDfs(un, 0, lb, cand);
	if (spBestSel.empty()) return;
	vector<Route> out;
	for (int r : spBestSel) out.push_back(spRoute[r]);
	if (solutionCost(out) < solutionCost(sol)) sol = out;
}

static void ruinAndRecreate(vector<GRoute> &start, double endTime, vector<Route> &bestOut) {
	switchLB.assign(N + 1, 0);
	cur = start;
	routeCap = K;
#ifndef EVAL
	static const int capEnv = getenv("ROUTE_CAP") ? atoi(getenv("ROUTE_CAP")) : 0;  // diagnostic 144: fixed cap
	if (capEnv > 0) routeCap = capEnv;
#define CAP_K (capEnv > 0 ? capEnv : K)
#else
#define CAP_K K
#endif
	routeOf.assign(N + 1, -1);
	compact();
	if ((int)nbr.size() != N + 1) buildNeighbors();  // the split starts may have built them (idea 021)
	double curCost = totalCost(cur), bestCost = curCost;
	bestOut = toRoutes(cur);
	// idea 156: a start with more than K routes (SQUEEZE): the search runs with the fleet capped at its current
	// size, one route is removed every SQ_STEP of the search, and the best is recorded only once K is reached
	oldRoute.assign(N + 1, -1);
	oldPred.assign(N + 1, 0);
	bool sqActive = (int)cur.size() > K;
	double sqNext = 0;
	if (sqActive) {
		routeCap = (int)cur.size();
		bestCost = sqFallback.empty() ? INF : totalCost(sqFallback);
		bestOut = sqFallback.empty() ? vector<Route>() : toRoutes(sqFallback);
	}
	double t0 = elapsed();
	double temp0 = TEMP_FACTOR * curCost / N, tempEnd = temp0 * TEMP_END;
	vector<int> removed;
	vector<char> isRem(N + 1, 0);
	long long iter = 0;
	[[maybe_unused]] long long accepted = 0, improved = 0;  // for the debug output
	double temp = temp0;
	bool fmDone = false, fmTrial = false;
	double lastImpFrac = 0, lastFrac = 0;  // idea 132
	double fmTrialEnd = 0, fmPreCost = 0, fmPreBest = 0;
	vector<GRoute> fmPre;
	while (true) {
#ifdef FIXED_ITERS
		// deterministic mode for exactness tests: a fixed iteration count, temperature by iteration fraction
		if (iter >= FIXED_ITERS) break;
		if ((iter & 15) == 0) temp = temp0 * pow(tempEnd / temp0, (double)iter / FIXED_ITERS);
#else
		// the clock is read every iteration so that the search ends close to endTime (10.0 s leaves no room)
		double now = elapsed();
		if (now >= endTime) break;
		if ((iter & 15) == 0) {
			double frac = (now - t0) / max(1e-9, endTime - t0);
			lastFrac = frac;
			temp = temp0 * pow(tempEnd / temp0, frac);
#ifndef EVAL
			{
				static int nextTrace = 1;
				if (frac * 20 >= nextTrace) {
					DBG("trace %.2f best %.0f cur %.0f routes %zu\n", frac, bestCost, curCost, cur.size());
					nextTrace++;
				}
			}
#endif
			if (fmTrial && now >= fmTrialEnd) {  // idea 050: no new best with one route fewer -> back
				fmTrial = false;
				routeCap = CAP_K;  // idea 093: the fleet is capped only during the trial
				DBG("fleetMin trial: %s (best %.0f, before %.0f)\n", bestCost < fmPreBest - 1e-6 ? "kept" : "undone",
					bestCost, fmPreBest);
				if (bestCost >= fmPreBest - 1e-6) {
					cur = move(fmPre);
					reindex();
					curCost = fmPreCost;
				}
			}
			// idea 132: stall reset. No new best for STALL_F of the search and the current solution clearly
			// above the best: the search drifted off into a worse region; continue from the best.
			if (!fmTrial && !sqActive && frac - lastImpFrac > STALL_F && curCost > bestCost * (1 + STALL_GAP)) {
				vector<GRoute> b(bestOut.size());
				bool ok = true;
				for (size_t i = 0; i < bestOut.size() && ok; i++) {
					b[i].seq = bestOut[i].seq;
					ok = rebuild(b[i]);
				}
				if (ok) {
					DBG("stall reset at %.2f: cur %.0f best %.0f (last best at %.2f)\n", frac, curCost, bestCost,
						lastImpFrac);
					cur = move(b);
					compact();
					curCost = totalCost(cur);
				}
				lastImpFrac = frac;
			}
			if (sqActive && now >= sqNext) {  // idea 156
				compact();
				routeCap = min(routeCap, liveRoutes());
				if (liveRoutes() > K && fleetMin(min(endTime, now + SQ_FM_T))) {
					compact();
					routeCap = liveRoutes();
					curCost = totalCost(cur);
				}
				sqNext = elapsed() + SQ_STEP * (endTime - t0);
				if (liveRoutes() <= K) {
					sqActive = false;
					routeCap = CAP_K;
					DBG("squeeze: %d routes at %.2f, cost %.0f (fallback %.0f)\n", liveRoutes(), frac, curCost, bestCost);
					if (curCost < bestCost - 1e-6) {
						bestCost = curCost;
						bestOut = toRoutes(cur);
						lastImpFrac = frac;
					}
				}
			}
			if (!fmDone && !sqActive && frac >= FM_AT) {
				fmDone = true;
				fmPre = cur;
				fmPreCost = curCost;
				fmPreBest = bestCost;
				double kend = min(endTime, now + FM_BUDGET * segScale);
				if (fleetMin(kend)) {
					// idea 093: the trial (and, if kept, the rest of the search) runs with the reduced fleet;
					// otherwise the search reopens a route at once and the trial tests nothing
					routeCap = liveRoutes();
					fmTrial = true;
					fmTrialEnd = elapsed() + FM_TRIAL * segScale;
					curCost = totalCost(cur);
					DBG("fleetMin: cost %.0f (best %.0f) at %.2fs\n", curCost, bestCost, elapsed());
					if (curCost < bestCost - 1e-6) {
						bestCost = curCost;
						bestOut = toRoutes(cur);
					}
				}
			}
		}
#endif
		iter++;
		beginMove();
		removed.clear();
		ruin(removed, isRem);
		// remove them from their routes
		for (int c : removed) touch(routeOf[c]);
		rememberOldPlaces(isRem);
		for (int ri : touchedIdx) removeMarked(cur[ri], isRem);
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
		// idea 130: the acceptance threshold is known first; the recreate stops (and the move is rejected) as soon
		// as the partial cost plus a lower bound of the remaining insertions reaches it.
		const double thr = curCost + ACC_C * temp;  // idea 139: threshold accepting
		double lbRest = switchBound(removed);
		homeOn = true;
		for (int c : removed) {
			if (!(ok = reinsert(c))) break;
			if (rcat[c] == 1) lbRest += switchLB[c];
			if (totalCost(cur) + lbRest >= thr) {
				ok = false;
				break;
			}
		}
		homeOn = false;
		double newCost = ok ? totalCost(cur) : INF;
		if (ok && newCost < thr) {
			accepted++;
			curCost = newCost;
			compact();
			if (curCost < bestCost - 1e-6 && !sqActive) {
				improved++;
				bestCost = curCost;
				bestOut = toRoutes(cur);
				lastImpFrac = lastFrac;
				if (N <= RESTART_N && lastFrac > SP_FROM) spAdd(cur);
			}
		} else {  // undo
			undoMove(removed);
		}
	}
	DBG("R&R: %lld iterations, %lld accepted, %lld improvements, best %.0f, routes %zu\n", iter, accepted,
		improved, bestCost, bestOut.size());
}

// ---------------------------------------------------------------- start: giant tour + optimal split (idea 021)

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
	[[maybe_unused]] double t2opt = elapsed() - t0;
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
	DBG("split: %d of %zu tours, best %.0f, 2-opt %.3fs, total %.3fs, at %.2fs\n", done, tours.size(),
		bestCost, t2opt, elapsed() - t0, elapsed());
}

#ifndef EVAL
// Warm start (idea 025, non-EVAL builds only): the solution in the file INIT (output format, input ids).
static vector<GRoute> readInitSolution() {
	FILE *f = fopen(getenv("INIT"), "r");
	int R = 0;
	if (!f || fscanf(f, "%d", &R) != 1) {
		fprintf(stderr, "INIT: cannot read %s\n", getenv("INIT"));
		exit(1);
	}
	vector<GRoute> start(R);
	vector<char> seen(N + 1, 0);
	vector<int> inId(n1);  // input id -> internal id (idea 067 renumbers the customers)
	for (int i = 0; i < n1; i++) inId[origId[i]] = i;
	int count = 0;
	for (auto &r : start) {
		int m = 0;
		if (fscanf(f, "%lld %d", &r.tau, &m) != 2) {
			fprintf(stderr, "INIT: bad route line\n");
			exit(1);
		}
		r.seq.resize(m);
		for (int &c : r.seq) {
			if (fscanf(f, "%d", &c) != 1 || c < 1 || c > N || seen[inId[c]]) {
				fprintf(stderr, "INIT: bad or duplicated customer\n");
				exit(1);
			}
			c = inId[c];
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
	return start;
}
#endif

// Multi-start construction until CONSTRUCT_END, then ruin and recreate until the time limit.
// Returns an empty vector if nothing feasible was found.
static vector<Route> solve() {
	minIn.assign(N + 1, 0);  // idea 126
	for (int c = 1; c <= N; c++) {
		long long m = LLONG_MAX;
		for (int j = 0; j <= N; j++)
			if (j != c) m = min(m, (long long)TT(j, c));
		minIn[c] = m;
	}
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
	if (getenv("INIT")) {
		vector<GRoute> start = readInitSolution();
		vector<Route> out;
		ruinAndRecreate(start, searchEnd, out);
		return out;
	}
#endif
	vector<GRoute> best;
	double bestCost = INF;
	double lastDur = 0;
	// idea 021: the split starts first, the insertion starts compete with them. Only when the number of routes
	// is limited (idea 022): with K = N the split cuts the tour into too many routes and only costs time.
	if (K < N) splitStarts(best, bestCost);
	[[maybe_unused]] double splitBest = bestCost, insBest = INF;
	for (int attempt = 0;; attempt++) {
		double limit = bestCost < INF ? constructEnd : searchEnd;
		if (K < N) limit = min(limit, 1.0);  // idea 156: no endless capped attempts, the squeeze takes over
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
		insBest = min(insBest, cost);
		if (cost < bestCost) {
			bestCost = cost;
			best = routes;
		}
	}
	DBG("starts: split best %.0f, insertion best %.0f\n", splitBest, insBest);
	// idea 156: only when no start fits K routes (split and capped insertion failed); as a better start for
	// a binding cap it was worse (+0.45%, stage 2)
	if (K < N && bestCost >= INF && !orders.empty()) {
		int Ks = K;
		K = N;
		vector<GRoute> routes;
		bool ok = construct(orders[0], true, routes);
		K = Ks;
		DBG("squeeze: uncapped start %s, %zu routes, cost %.0f (%.2fs)\n", ok ? "ok" : "failed", routes.size(),
			ok ? totalCost(routes) : INF, elapsed());
		if (ok && (int)routes.size() > K) {
			sqFallback = best;
			vector<Route> out;
			ruinAndRecreate(routes, searchEnd, out);
			return out;
		}
		if (ok && totalCost(routes) < bestCost) {
			bestCost = totalCost(routes);
			best = routes;
		}
	}
	if (bestCost >= INF) return {};
	vector<Route> out, seg;
	const int R = N <= RESTART_N ? RESTARTS : 1;
	const double t0 = elapsed();
	segScale = 1.0 / R;
	for (int r = 1; r <= R; r++) {  // idea 193
		const double end = searchEnd - (R > 1 ? SP_T : 0);
		ruinAndRecreate(best, r < R ? t0 + (end - t0) * r / R : end, seg);
		if (r == 1 || solutionCost(seg) < solutionCost(out)) out = seg;
	}
	if (R > 1) spSolve(out, searchEnd);
	return out;
}

// ---------------------------------------------------------------- main

int main() {
#ifndef EVAL
	if (getenv("SEED")) rng.seed((unsigned)atoi(getenv("SEED")));  // for comparisons over several runs
	initFixedWork();
#endif
	readInput();
	LAM_F = SLACK_F * (double)min(S[0], S[1]) / M;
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
	[[maybe_unused]] double cost = solutionCost(routes);
	DBG("routes=%zu cost=%.0f G/X=%.4f score=%.6f time=%.2fs\n", routes.size(), cost, (double)G / cost,
		min(1.0, pow((double)G / cost, 3)), elapsed());
#ifndef EVAL
	DBG("work: calls %lld pos %lld fast %lld prop %lld sim %lld copy %lld weighted %.0f\n", workCnt[0], workCnt[1],
		workCnt[2], workCnt[3], workCnt[4], workCnt[5], workDone());
#endif
	string out = to_string(routes.size()) + "\n";
	for (auto &r : routes) {
		out += to_string(r.tau) + " " + to_string(r.seq.size());
		for (int c : r.seq) out += " " + to_string(origId[c]);
		out += "\n";
	}
	fwrite(out.data(), 1, out.size(), stdout);
	return 0;
}
