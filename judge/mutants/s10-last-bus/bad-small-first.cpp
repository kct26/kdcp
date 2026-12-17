#include <bits/stdc++.h>
using namespace std;

// always puts the small bus first (on the smallest scores)
int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<long long> a(n);
        for (auto& x : a) cin >> x;
        sort(a.begin(), a.end());
        for (int k = 1; k <= n; k++) {
            int r = n % k;
            long long s = 0;
            if (r > 0) s += (a[r - 1] - a[0]) * (a[r - 1] - a[0]);
            for (int i = r; i < n; i += k) s += (a[i + k - 1] - a[i]) * (a[i + k - 1] - a[i]);
            cout << s << " \n"[k == n];
        }
    }
}
