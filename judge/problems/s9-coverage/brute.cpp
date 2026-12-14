#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n; long long S; cin >> n >> S;
        vector<pair<long long, long long>> v(n);
        for (auto& [x, a] : v) cin >> x >> a;
        sort(v.begin(), v.end());
        long long best = -1;
        for (int l = 0; l < n; l++) {
            long long sum = 0;
            for (int r = l; r < n; r++) {
                sum += v[r].second;
                if (sum >= S) {
                    long long len = v[r].first - v[l].first;
                    if (best == -1 || len < best) best = len;
                    break;
                }
            }
        }
        cout << best << '\n';
    }
}
