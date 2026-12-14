#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; long long S; cin >> n >> S;
        vector<pair<long long, long long>> v(n);
        for (auto& [x, a] : v) cin >> x >> a;
        sort(v.begin(), v.end());
        long long sum = 0, best = LLONG_MAX;
        int l = 0;
        for (int r = 0; r < n; r++) {
            sum += v[r].second;
            while (sum - v[l].second >= S) sum -= v[l++].second;
            if (sum >= S) best = min(best, v[r].first - v[l].first);
        }
        cout << (best == LLONG_MAX ? -1 : best) << '\n';
    }
}
