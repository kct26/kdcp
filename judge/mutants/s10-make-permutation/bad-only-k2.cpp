#include <bits/stdc++.h>
using namespace std;

// always uses k = 2 and the usual "divide until free" greedy
int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        sort(a.rbegin(), a.rend());
        vector<bool> used(n + 1, false);
        long long ops = 0;
        bool ok = true;
        for (int x : a) {
            while (x > 0 && (x > n || used[x])) {
                if (x % 2) { x = 0; break; }
                x /= 2, ops++;
            }
            if (x == 0) { ok = false; break; }
            used[x] = true;
        }
        cout << (ok ? ops : -1) << '\n';
    }
}
