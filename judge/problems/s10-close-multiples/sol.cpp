#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    const int MAXV = 100000;
    vector<int> cnt(MAXV + 1, 0);
    int T; cin >> T;
    while (T--) {
        int n, k; cin >> n >> k;
        vector<int> a(n);
        int mx = 0;
        for (int& x : a) { cin >> x; cnt[x]++; mx = max(mx, x); }
        int best = 0;
        for (int d = 2; d <= mx; d++) {
            int lo = d, sum = 0;
            for (int v = d; v <= mx; v += d) {
                sum += cnt[v];
                while (v - lo > k) { sum -= cnt[lo]; lo += d; }
                best = max(best, sum);
            }
        }
        cout << best << '\n';
        for (int x : a) cnt[x] = 0;
    }
}
