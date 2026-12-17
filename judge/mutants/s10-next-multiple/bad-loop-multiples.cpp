#include <bits/stdc++.h>
using namespace std;

// for each i, look at every multiple of a[i]: too slow when there are many small values
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    const int MAXV = 100000;
    vector<int> pos(MAXV + 1, -1);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n + 1), ans(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = n; i >= 1; i--) {
            int b = INT_MAX;
            for (int m = a[i]; m <= MAXV; m += a[i]) if (pos[m] != -1) b = min(b, pos[m]);
            ans[i] = b == INT_MAX ? -1 : b;
            pos[a[i]] = i;
        }
        for (int i = 1; i <= n; i++) cout << ans[i] << " \n"[i == n];
        for (int i = 1; i <= n; i++) pos[a[i]] = -1;
    }
}
