/*
 * ╔══════════════════════════════════════════════════════════╗
 * ║       OPTIMIZED SOLUTION (sol.cpp)                      ║
 * ╠══════════════════════════════════════════════════════════╣
 * ║  Write your optimized / actual solution here.           ║
 * ║  This will be compared against brute.cpp by stress.sh.  ║
 * ╚══════════════════════════════════════════════════════════╝
 */

#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    // ─── YOUR OPTIMIZED SOLUTION HERE ───
    // Example: print the sum of the array
    long long sum = 0;
    for (int x : a) sum += x;
    cout << sum << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;  // Uncomment for multiple test cases
    while (t--) solve();

    return 0;
}
