#include <bits/stdc++.h>
using namespace std;

// try every k and match each root's elements to its targets greedily, counting the divisions
int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        vector<int> b = a;
        sort(b.begin(), b.end());
        bool perm = true;
        for (int i = 0; i < n; i++) if (b[i] != i + 1) perm = false;
        if (perm) { cout << 0 << '\n'; continue; }
        int mx = *max_element(a.begin(), a.end());
        long long best = -1;
        for (int k = 2; k <= mx; k++) {
            map<int, vector<int>> byRoot;
            bool ok = true;
            for (int x : a) {
                int e = 0;
                while (x % k == 0) x /= k, e++;
                if (x > n) ok = false;
                byRoot[x].push_back(e);
            }
            if (!ok) continue;
            long long cost = 0;
            int covered = 0;
            for (auto& [r, es] : byRoot) {
                int L = 0;
                for (long long t = r; t <= n; t *= k) L++;
                if ((int)es.size() != L) { ok = false; break; }
                sort(es.rbegin(), es.rend());
                for (int j = 0; j < L; j++) {
                    int target = L - 1 - j;   // largest element goes to the largest target
                    if (es[j] < target) ok = false;
                    cost += es[j] - target;
                }
                covered += L;
            }
            if (ok && covered == n && (best == -1 || cost < best)) best = cost;
        }
        cout << best << '\n';
    }
}
