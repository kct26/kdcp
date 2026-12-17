#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    const int MAXV = 100000;
    vector<vector<int>> divs(MAXV + 1);
    for (int d = 1; d <= MAXV; d++)
        for (int m = d; m <= MAXV; m += d) divs[m].push_back(d);
    vector<int> best(MAXV + 1, -1);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n + 1), ans(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = n; i >= 1; i--) {
            ans[i] = best[a[i]];
            for (int d : divs[a[i]]) best[d] = i;
        }
        for (int i = 1; i <= n; i++) cout << ans[i] << " \n"[i == n];
        for (int i = 1; i <= n; i++)
            for (int d : divs[a[i]]) best[d] = -1;
    }
}
