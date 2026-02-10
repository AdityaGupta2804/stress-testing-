/*
 * ╔══════════════════════════════════════════════════════════╗
 * ║          RANDOM TEST CASE GENERATOR (gen.cpp)           ║
 * ╠══════════════════════════════════════════════════════════╣
 * ║  Usage: ./gen <seed>                                    ║
 * ║  Each seed produces a unique, reproducible test case.   ║
 * ║                                                         ║
 * ║  HOW TO USE:                                            ║
 * ║  1. Keep the helper functions as-is (they're utilities) ║
 * ║  2. Scroll to main() and edit the "GENERATE" section    ║
 * ║  3. Use the helpers to print your test case to stdout   ║
 * ╚══════════════════════════════════════════════════════════╝
 */

#include <bits/stdc++.h>
using namespace std;

// ─── RNG Engine ──────────────────────────────────────────────
mt19937 rng;
mt19937_64 rng64;

// ─── Primitive Generators ────────────────────────────────────

// Random integer in [lo, hi]
long long randint(long long lo, long long hi) {
    return uniform_int_distribution<long long>(lo, hi)(rng64);
}

// Random double in [lo, hi]
double randdouble(double lo, double hi) {
    return uniform_real_distribution<double>(lo, hi)(rng64);
}

// Random lowercase letter
char randlower() {
    return 'a' + randint(0, 25);
}

// Random uppercase letter
char randupper() {
    return 'A' + randint(0, 25);
}

// Random digit character
char randdigit() {
    return '0' + randint(0, 9);
}

// ─── String Generators ──────────────────────────────────────

// Random string of length n from the given charset
string randstring(int n, const string& charset = "abcdefghijklmnopqrstuvwxyz") {
    string s(n, ' ');
    for (int i = 0; i < n; i++)
        s[i] = charset[randint(0, (int)charset.size() - 1)];
    return s;
}

// Random binary string
string randbinary(int n) {
    return randstring(n, "01");
}

// Random palindrome of length n
string randpalindrome(int n, const string& charset = "abcdefghijklmnopqrstuvwxyz") {
    string s(n, ' ');
    for (int i = 0; i <= (n - 1) / 2; i++) {
        char c = charset[randint(0, (int)charset.size() - 1)];
        s[i] = s[n - 1 - i] = c;
    }
    return s;
}

// ─── Array Generators ───────────────────────────────────────

// Random array of n integers in [lo, hi]
vector<long long> randarray(int n, long long lo, long long hi) {
    vector<long long> a(n);
    for (int i = 0; i < n; i++) a[i] = randint(lo, hi);
    return a;
}

// Random sorted array
vector<long long> randsorted(int n, long long lo, long long hi) {
    auto a = randarray(n, lo, hi);
    sort(a.begin(), a.end());
    return a;
}

// Random array with distinct elements
vector<long long> randdistinct(int n, long long lo, long long hi) {
    assert(hi - lo + 1 >= n && "Range too small for distinct elements");
    set<long long> used;
    vector<long long> a;
    while ((int)a.size() < n) {
        long long x = randint(lo, hi);
        if (used.insert(x).second) a.push_back(x);
    }
    return a;
}

// Random permutation of [1..n]
vector<int> randperm(int n) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    return p;
}

// ─── Matrix Generator ───────────────────────────────────────

vector<vector<long long>> randmatrix(int rows, int cols, long long lo, long long hi) {
    vector<vector<long long>> mat(rows, vector<long long>(cols));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            mat[i][j] = randint(lo, hi);
    return mat;
}

// ─── Tree Generator ─────────────────────────────────────────

// Random labeled tree on n nodes (1-indexed) via random parent assignment
// Returns list of edges {u, v}
vector<pair<int,int>> randtree(int n) {
    vector<pair<int,int>> edges;
    vector<int> order(n);
    iota(order.begin(), order.end(), 1);
    shuffle(order.begin(), order.end(), rng);
    for (int i = 1; i < n; i++) {
        int parent = order[randint(0, i - 1)];
        edges.push_back({parent, order[i]});
    }
    // Shuffle edge order and direction for randomness
    shuffle(edges.begin(), edges.end(), rng);
    for (auto& [u, v] : edges)
        if (randint(0, 1)) swap(u, v);
    return edges;
}

// Random tree with weighted edges
vector<tuple<int,int,long long>> randweightedtree(int n, long long lo, long long hi) {
    auto edges = randtree(n);
    vector<tuple<int,int,long long>> wedges;
    for (auto [u, v] : edges)
        wedges.push_back({u, v, randint(lo, hi)});
    return wedges;
}

// ─── Graph Generator ────────────────────────────────────────

// Random simple undirected graph with n nodes and m edges (1-indexed)
vector<pair<int,int>> randgraph(int n, int m) {
    assert(m <= (long long)n * (n - 1) / 2 && "Too many edges for simple graph");
    set<pair<int,int>> used;
    vector<pair<int,int>> edges;
    while ((int)edges.size() < m) {
        int u = randint(1, n), v = randint(1, n);
        if (u == v) continue;
        if (u > v) swap(u, v);
        if (used.insert({u, v}).second)
            edges.push_back({u, v});
    }
    // Shuffle direction
    for (auto& [u, v] : edges)
        if (randint(0, 1)) swap(u, v);
    return edges;
}

// Random connected undirected graph (spanning tree + extra edges)
vector<pair<int,int>> randconnected(int n, int m) {
    assert(m >= n - 1 && "Need at least n-1 edges for connected graph");
    assert(m <= (long long)n * (n - 1) / 2);
    auto tree = randtree(n);
    set<pair<int,int>> used;
    for (auto [u, v] : tree) {
        if (u > v) swap(u, v);
        used.insert({u, v});
    }
    vector<pair<int,int>> edges(tree.begin(), tree.end());
    while ((int)edges.size() < m) {
        int u = randint(1, n), v = randint(1, n);
        if (u == v) continue;
        if (u > v) swap(u, v);
        if (used.insert({u, v}).second)
            edges.push_back({u, v});
    }
    shuffle(edges.begin(), edges.end(), rng);
    for (auto& [u, v] : edges)
        if (randint(0, 1)) swap(u, v);
    return edges;
}

// Random simple directed graph
vector<pair<int,int>> randdirected(int n, int m) {
    assert(m <= (long long)n * (n - 1));
    set<pair<int,int>> used;
    vector<pair<int,int>> edges;
    while ((int)edges.size() < m) {
        int u = randint(1, n), v = randint(1, n);
        if (u == v) continue;
        if (used.insert({u, v}).second)
            edges.push_back({u, v});
    }
    return edges;
}

// Random DAG (directed acyclic graph) with n nodes and m edges
vector<pair<int,int>> randdag(int n, int m) {
    assert(m <= (long long)n * (n - 1) / 2);
    vector<int> order(n);
    iota(order.begin(), order.end(), 1);
    shuffle(order.begin(), order.end(), rng);
    set<pair<int,int>> used;
    vector<pair<int,int>> edges;
    while ((int)edges.size() < m) {
        int i = randint(0, n - 1), j = randint(0, n - 1);
        if (i == j) continue;
        if (i > j) swap(i, j); // ensure i < j in topo order
        if (used.insert({i, j}).second)
            edges.push_back({order[i], order[j]});
    }
    shuffle(edges.begin(), edges.end(), rng);
    return edges;
}

// Random weighted graph
vector<tuple<int,int,long long>> randweightedgraph(int n, int m, long long lo, long long hi) {
    auto edges = randgraph(n, m);
    vector<tuple<int,int,long long>> wedges;
    for (auto [u, v] : edges)
        wedges.push_back({u, v, randint(lo, hi)});
    return wedges;
}

// ─── Query Generator ────────────────────────────────────────

// Random range queries [l, r] with 1 <= l <= r <= n
vector<pair<int,int>> randqueries(int q, int n) {
    vector<pair<int,int>> queries;
    for (int i = 0; i < q; i++) {
        int l = randint(1, n), r = randint(1, n);
        if (l > r) swap(l, r);
        queries.push_back({l, r});
    }
    return queries;
}

// ─── Printing Helpers ───────────────────────────────────────

template<typename T>
void printarray(const vector<T>& a, const string& sep = " ") {
    for (int i = 0; i < (int)a.size(); i++) {
        if (i) cout << sep;
        cout << a[i];
    }
    cout << "\n";
}

void printedges(const vector<pair<int,int>>& edges) {
    for (auto [u, v] : edges)
        cout << u << " " << v << "\n";
}

void printweightededges(const vector<tuple<int,int,long long>>& edges) {
    for (auto [u, v, w] : edges)
        cout << u << " " << v << " " << w << "\n";
}

template<typename T>
void printmatrix(const vector<vector<T>>& mat) {
    for (auto& row : mat) {
        for (int j = 0; j < (int)row.size(); j++) {
            if (j) cout << " ";
            cout << row[j];
        }
        cout << "\n";
    }
}

// ═══════════════════════════════════════════════════════════════
// ██  MAIN — EDIT BELOW TO GENERATE YOUR TEST CASE            ██
// ═══════════════════════════════════════════════════════════════

int main(int argc, char* argv[]) {
    // Seed from command line (stress.sh passes the iteration number)
    int seed = (argc > 1) ? atoi(argv[1]) : 42;
    rng.seed(seed);
    rng64.seed(seed);

    // ┌──────────────────────────────────────────────────────┐
    // │  EXAMPLE: single array problem                       │
    // │  Modify this section for YOUR specific problem.      │
    // │                                                      │
    // │  The example below generates:                        │
    // │    Line 1:  n                                        │
    // │    Line 2:  a[0] a[1] ... a[n-1]                     │
    // └──────────────────────────────────────────────────────┘

    int n = randint(1, 10);         // small n for stress testing
    auto a = randarray(n, -100, 100);

    cout << n << "\n";
    printarray(a);

    // ┌──────────────────────────────────────────────────────┐
    // │  MORE EXAMPLES (uncomment as needed):                │
    // └──────────────────────────────────────────────────────┘

    // --- Multiple test cases ---
    // int t = randint(1, 5);
    // cout << t << "\n";
    // for (int i = 0; i < t; i++) {
    //     int n = randint(1, 10);
    //     auto a = randarray(n, 1, 100);
    //     cout << n << "\n";
    //     printarray(a);
    // }

    // --- Tree ---
    // int n = randint(2, 10);
    // cout << n << "\n";
    // auto edges = randtree(n);
    // printedges(edges);

    // --- Weighted graph ---
    // int n = randint(2, 8);
    // int m = randint(n - 1, min((long long)n*(n-1)/2, (long long)n + 5));
    // cout << n << " " << m << "\n";
    // auto edges = randweightedgraph(n, m, 1, 100);
    // printweightededges(edges);

    // --- String ---
    // int n = randint(1, 20);
    // cout << n << "\n";
    // cout << randstring(n) << "\n";

    // --- Queries on array ---
    // int n = randint(1, 10), q = randint(1, 10);
    // auto a = randarray(n, 1, 1000);
    // cout << n << " " << q << "\n";
    // printarray(a);
    // auto queries = randqueries(q, n);
    // for (auto [l, r] : queries)
    //     cout << l << " " << r << "\n";

    // --- Permutation ---
    // int n = randint(1, 10);
    // cout << n << "\n";
    // printarray(randperm(n));

    // --- Matrix ---
    // int r = randint(1, 5), c = randint(1, 5);
    // cout << r << " " << c << "\n";
    // printmatrix(randmatrix(r, c, 0, 9));

    // --- DAG ---
    // int n = randint(2, 8);
    // int m = randint(1, min((long long)n*(n-1)/2, (long long)n + 3));
    // cout << n << " " << m << "\n";
    // printedges(randdag(n, m));

    return 0;
}
