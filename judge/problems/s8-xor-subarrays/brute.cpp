#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n, k; cin >> n >> k;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        long long ans = 0;
        for (int l = 0; l < n; l++) {
            int x = 0;
            for (int r = l; r < n; r++) {
                x ^= a[r];
                ans += x == k;
            }
        }
        cout << ans << '\n';
    }
}
