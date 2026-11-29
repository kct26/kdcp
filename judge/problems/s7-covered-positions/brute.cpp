#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n, m, q; cin >> n >> m >> q;
        vector<string> g(n);
        for (auto& s : g) cin >> s;
        while (q--) {
            int t; cin >> t;
            vector<int> pick(t);
            for (int& x : pick) cin >> x;
            int cnt = 0;
            for (int c = 0; c < m; c++) {
                bool any = false;
                for (int x : pick) if (g[x - 1][c] == '1') any = true;
                cnt += any;
            }
            cout << cnt << '\n';
        }
    }
}
