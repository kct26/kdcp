#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<long long> a(n);
        for (auto& x : a) cin >> x;
        long long mx = *max_element(a.begin(), a.end()), total = 0;
        for (long long d = 1; d <= mx; d++)
            for (int i = 0; i < n; i++) {
                if (a[i] % d) continue;
                for (int j = i + 1; j < n; j++)
                    if (a[j] % d == 0 && a[j] > a[i]) { total += j - i; break; }
            }
        cout << total << '\n';
    }
}
