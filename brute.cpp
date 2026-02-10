/*
 * ╔══════════════════════════════════════════════════════════╗
 * ║       BRUTE-FORCE SOLUTION (brute.cpp)                  ║
 * ╠══════════════════════════════════════════════════════════╣
 * ║  Write your brute-force / naive (known correct)         ║
 * ║  solution here. This is the "ground truth" that         ║
 * ║  sol.cpp is tested against.                             ║
 * ║                                                         ║
 * ║  Correctness > Speed here. Keep it simple & obvious.    ║
 * ╚══════════════════════════════════════════════════════════╝
 */

#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    // ─── YOUR BRUTE-FORCE SOLUTION HERE ───
    // Example: print the sum of the array (naive)
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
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
