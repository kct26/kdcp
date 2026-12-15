#include <bits/stdc++.h>
using namespace std;

// Try every athlete as the weakest member; take the k-1 cheapest among those at least as strong
// (ties broken by index so nobody is counted twice).
int main() {
    int T; cin >> T;
    while (T--) {
        int n, k; cin >> n >> k;
        vector<long long> a(n), b(n);
        for (int i = 0; i < n; i++) cin >> a[i] >> b[i];
        long long best = LLONG_MIN;
        for (int w = 0; w < n; w++) {
            vector<long long> costs;
            for (int j = 0; j < n; j++)
                if (j != w && (a[j] > a[w] || (a[j] == a[w] && j < w))) costs.push_back(b[j]);
            if ((int)costs.size() < k - 1) continue;
            sort(costs.begin(), costs.end());
            long long s = b[w];
            for (int t = 0; t < k - 1; t++) s += costs[t];
            best = max(best, a[w] - s);
        }
        cout << best << '\n';
    }
}
