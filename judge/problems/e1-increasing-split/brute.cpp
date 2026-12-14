#include <bits/stdc++.h>
using namespace std;

// The answer equals the longest non-increasing subsequence (Dilworth's theorem), found in O(n^2).
int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n), d(n, 1);
        for (int& x : a) cin >> x;
        int best = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++)
                if (a[j] >= a[i]) d[i] = max(d[i], d[j] + 1);
            best = max(best, d[i]);
        }
        cout << best << '\n';
    }
}
