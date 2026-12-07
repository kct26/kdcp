#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n, k; cin >> n >> k;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        int ans = 0;
        for (int b = 29; b >= 0; b--) {
            int cand = ans | (1 << b), cnt = 0;     // keep the bits chosen so far, try to add bit b
            for (int x : a) if ((x & cand) == cand) cnt++;
            if (cnt >= k) ans = cand;
        }
        cout << ans << '\n';
    }
}
