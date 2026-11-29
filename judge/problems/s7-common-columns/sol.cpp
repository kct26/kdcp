#include <bits/stdc++.h>
using namespace std;

const int MAXN = 300, MAXM = 4096;
bitset<MAXM> row[MAXN];

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n, m, q; cin >> n >> m >> q;
        for (int i = 0; i < n; i++) {
            string s; cin >> s;
            row[i].reset();
            for (int j = 0; j < m; j++) if (s[j] == '1') row[i][j] = 1;
        }
        while (q--) {
            int t; cin >> t;
            bitset<MAXM> acc;
            acc.set();                          // bits past m are cleared by the first AND (t >= 1)
            while (t--) { int x; cin >> x; acc &= row[x - 1]; }
            cout << acc.count() << '\n';
        }
    }
}
