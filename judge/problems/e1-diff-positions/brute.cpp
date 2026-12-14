#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n, m, q; cin >> n >> m >> q;
        vector<string> s(n + 1);
        for (int i = 1; i <= n; i++) cin >> s[i];
        while (q--) {
            int u, v; cin >> u >> v;
            int d = 0;
            for (int j = 0; j < m; j++) d += s[u][j] != s[v][j];
            cout << d << '\n';
        }
    }
}
