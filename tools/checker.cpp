// Local checker for utvonal. Independent of src/utvonal.cpp on purpose.
// Usage: checker INPUT OUTPUT [-v]
// Checks the output format and every hard constraint on every day, exactly as in task/utvonal.hu.pdf, and
// prints the cost breakdown. The last line is machine readable:
//   RESULT <feasible 0/1> <X> <G/X> <score> <base> <km> <pen> <car-days>
// P0/P1 are 32-bit floats in the statement: X uses float(P). "X (double P)" is what megjelenito.py computes.
#include <bits/stdc++.h>
using namespace std;

static const long long MAX_TAU = 1000000000;

struct Tokens {
    vector<string> tok;
    size_t pos = 0;
    explicit Tokens(const char *path) {
        ifstream in(path);
        if (!in) {
            printf("cannot read %s\nRESULT 0 0 0 0 0 0 0 0\n", path);
            exit(1);
        }
        string s;
        while (in >> s) tok.push_back(s);
    }
    bool more() const { return pos < tok.size(); }
    long long nextInt(const string &what) {
        if (pos >= tok.size()) fail("unexpected end of file (" + what + ")");
        const string &s = tok[pos++];
        size_t used = 0;
        long long v = 0;
        try {
            v = stoll(s, &used);
        } catch (...) {
            used = 0;
        }
        if (used != s.size() || used == 0) fail("not an integer: '" + s.substr(0, 20) + "' (" + what + ")");
        return v;
    }
    string nextStr() { return tok.at(pos++); }
    [[noreturn]] static void fail(const string &msg) {
        printf("INVALID OUTPUT: %s\nRESULT 0 0 0 0 0 0 0 0\n", msg.c_str());
        exit(0);
    }
};

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s INPUT OUTPUT [-v]\n", argv[0]);
        return 2;
    }
    bool verbose = argc > 3 && string(argv[3]) == "-v";

    // ---- input
    Tokens in(argv[1]);
    long long N = in.nextInt("N"), Q = in.nextInt("Q"), K = in.nextInt("K"), C = in.nextInt("C"),
              M = in.nextInt("M"), V = in.nextInt("V"), T = in.nextInt("T");
    long long S[2], Df[2];
    float Pf[2];
    double Pd[2];
    for (int k = 0; k < 2; k++) {
        S[k] = in.nextInt("S");
        Df[k] = in.nextInt("D");
        string p = in.nextStr();
        Pf[k] = strtof(p.c_str(), nullptr);
        Pd[k] = strtod(p.c_str(), nullptr);
    }
    long long G = in.nextInt("G");
    vector<long long> r(N + 1), a(N + 1), b(N + 1), w(N + 1);
    for (int i = 1; i <= N; i++) {
        r[i] = in.nextInt("r");
        a[i] = in.nextInt("a");
        b[i] = in.nextInt("b");
        w[i] = in.nextInt("w");
        in.nextInt("x");
        in.nextInt("y");
    }
    vector<vector<long long>> d(N + 1, vector<long long>(N + 1)), t = d;
    for (auto &row : d)
        for (auto &x : row) x = in.nextInt("d");
    for (auto &row : t)
        for (auto &x : row) x = in.nextInt("t");
    vector<vector<long long>> e(Q, vector<long long>(N + 1, 0)), f = e;
    vector<vector<char>> act(Q, vector<char>(N + 1, 0));
    for (int q = 0; q < Q; q++) {
        long long L = in.nextInt("L");
        for (int k = 0; k < L; k++) {
            long long i = in.nextInt("i");
            e[q][i] = in.nextInt("e");
            f[q][i] = in.nextInt("f");
            act[q][i] = e[q][i] + f[q][i] > 0;
        }
    }

    // ---- output (format checks as in megjelenito.py read_output)
    Tokens out(argv[2]);
    long long R = out.nextInt("R");
    if (R < 1 || R > K) Tokens::fail("R = " + to_string(R) + ", must be in [1, K = " + to_string(K) + "]");
    vector<char> seen(N + 1, 0);
    vector<long long> tau(R);
    vector<vector<int>> seq(R);
    for (int k = 0; k < R; k++) {
        tau[k] = out.nextInt("tau");
        long long m = out.nextInt("m");
        if (tau[k] < T || tau[k] > MAX_TAU)
            Tokens::fail("route " + to_string(k + 1) + ": tau = " + to_string(tau[k]) + " < T or > 1e9");
        if (m < 1 || m > N) Tokens::fail("route " + to_string(k + 1) + ": m = " + to_string(m));
        for (int j = 0; j < m; j++) {
            long long x = out.nextInt("customer");
            if (x < 1 || x > N) Tokens::fail("invalid customer id " + to_string(x));
            if (seen[x]) Tokens::fail("customer " + to_string(x) + " appears twice");
            seen[x] = 1;
            seq[k].push_back((int)x);
        }
    }
    if (out.more()) Tokens::fail("extra data at the end of the output");
    for (int i = 1; i <= N; i++)
        if (!seen[i]) Tokens::fail("customer " + to_string(i) + " is on no route");

    // ---- simulation
    long long errors = 0, carDays = 0, lateVisits = 0;
    double base = 0, km = 0, kmD = 0, pen = 0;
    int minCars = INT_MAX, maxCars = 0;
    long long maxLoadSeen = 0, maxWork = 0;
    auto err = [&](const string &s) {
        if (errors < 10) printf("VIOLATION: %s\n", s.c_str());
        errors++;
    };
    for (int q = 0; q < Q; q++) {
        int cars = 0;
        for (int k = 0; k < R; k++) {
            vector<int> stops;
            for (int i : seq[k])
                if (act[q][i]) stops.push_back(i);
            if (stops.empty()) continue;
            cars++;
            string where = "day " + to_string(q + 1) + ", route " + to_string(k + 1);
            long long load = 0;
            bool urban = false;
            for (int i : stops) {
                load += e[q][i];
                urban |= r[i] == 1;
            }
            if (load > C) err(where + ": departure load " + to_string(load) + " > C");
            maxLoadSeen = max(maxLoadSeen, load);
            long long tm = tau[k], dd = 0, p = 0;
            int prev = 0;
            bool capErr = false;
            for (int j : stops) {
                tm += t[prev][j];
                dd += d[prev][j];
                tm = max(tm, a[j]);
                if (tm > b[j]) {
                    p += w[j] * (tm - b[j]);
                    lateVisits++;
                }
                tm += V;
                load += f[q][j] - e[q][j];
                maxLoadSeen = max(maxLoadSeen, load);
                if (load > C && !capErr) {
                    capErr = true;
                    err(where + ": load " + to_string(load) + " > C after customer " + to_string(j));
                }
                prev = j;
            }
            tm += t[prev][0];
            dd += d[prev][0];
            long long work = tm - tau[k];
            maxWork = max(maxWork, work);
            if (work > M) err(where + ": duration " + to_string(work) + " > M");
            int c = urban ? 1 : 0;
            base += S[c];
            km += (double)Pf[c] * (double)max(0LL, dd - Df[c]);
            kmD += Pd[c] * (double)max(0LL, dd - Df[c]);
            pen += (double)p;
        }
        carDays += cars;
        minCars = min(minCars, cars);
        maxCars = max(maxCars, cars);
    }
    double X = base + km + pen, Xd = base + kmD + pen;
    bool feasible = errors == 0;
    double gx = (double)G / X;
    double score = feasible ? min(1.0, pow(gx, 3)) : 0.0;
    if (errors) printf("%lld violations\n", errors);
    printf("%s\n", feasible ? "feasible" : "NOT FEASIBLE");
    printf("routes %lld / K %lld\n", R, K);
    printf("cost X %.2f = base %.0f + km %.2f + penalty %.0f  (X with double P: %.2f)\n", X, base, km, pen, Xd);
    printf("car-days %lld, cars/day min %d avg %.2f max %d, late visits %lld\n", carDays, minCars,
           (double)carDays / Q, maxCars, lateVisits);
    printf("max load %lld / C %lld, max duration %lld / M %lld\n", maxLoadSeen, C, maxWork, M);
    printf("G %lld, G/X %.6f, score %.6f\n", G, gx, score);
    if (verbose) printf("X(double P) - X(float P) = %.6f\n", Xd - X);
    printf("RESULT %d %.2f %.6f %.6f %.0f %.2f %.0f %lld\n", feasible ? 1 : 0, X, gx, score, base, km, pen,
           carDays);
    return 0;
}
