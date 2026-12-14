#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n, m, q; cin >> n >> m >> q;
        vector<bitset<4096>> s(n + 1);
        for (int i = 1; i <= n; i++) {
            string t; cin >> t;
            s[i] = bitset<4096>(t);
        }
        while (q--) {
            int u, v; cin >> u >> v;
            cout << (s[u] ^ s[v]).count() << '\n';
        }
    }
}
