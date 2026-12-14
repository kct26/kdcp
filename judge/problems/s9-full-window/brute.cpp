#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n, m; cin >> n >> m;
        vector<int> a(n), b(m + 1);
        for (int& x : a) cin >> x;
        for (int i = 1; i <= m; i++) cin >> b[i];
        int best = -1;
        for (int l = 0; l < n; l++) {
            vector<int> cnt(m + 1, 0);
            int good = 0;
            for (int r = l; r < n; r++) {
                if (++cnt[a[r]] == b[a[r]]) good++;
                if (good == m) {
                    if (best == -1 || r - l + 1 < best) best = r - l + 1;
                    break;
                }
            }
        }
        cout << best << '\n';
    }
}
