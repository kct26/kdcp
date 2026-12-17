#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<long long> a(n);
        for (auto& x : a) cin >> x;
        sort(a.begin(), a.end());
        auto cost = [&](int l, int r) { long long d = a[r] - a[l]; return d * d; };   // bus a[l..r]
        for (int k = 1; k <= n; k++) {
            int q = n / k, r = n % k;
            long long sum = 0;
            for (int i = 0; i < q * k; i += k) sum += cost(i, i + k - 1);
            if (r > 0) sum += cost(q * k, n - 1);   // small bus at the end
            long long best = sum;
            if (r > 0)
                // move the small bus in front of the full bus that starts at i
                for (int i = (q - 1) * k; i >= 0; i -= k) {
                    sum -= cost(i, i + k - 1) + cost(i + k, i + k + r - 1);
                    sum += cost(i, i + r - 1) + cost(i + r, i + r + k - 1);
                    best = min(best, sum);
                }
            cout << best << " \n"[k == n];
        }
    }
}
