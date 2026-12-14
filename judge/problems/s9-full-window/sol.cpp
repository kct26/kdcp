#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n, m; cin >> n >> m;
        vector<int> a(n), b(m + 1), cnt(m + 1, 0);
        for (int& x : a) cin >> x;
        for (int i = 1; i <= m; i++) cin >> b[i];
        int good = 0, best = INT_MAX, l = 0;
        for (int r = 0; r < n; r++) {
            if (++cnt[a[r]] == b[a[r]]) good++;
            while (good == m) {
                best = min(best, r - l + 1);
                if (cnt[a[l]]-- == b[a[l]]) good--;
                l++;
            }
        }
        cout << (best == INT_MAX ? -1 : best) << '\n';
    }
}
