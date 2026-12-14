#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n, m, q;
bitset<4096> s[505];

void solve() {
    cin >> n >> m >> q;
    for (int i = 1; i <= n; i++) {
        string t;
        cin >> t;
        s[i] = bitset<4096>(t);
    }
    while (q--) {
        int u, v;
        cin >> u >> v;
        // positions where the strings differ = the 1s of their XOR
        cout << (s[u] ^ s[v]).count() << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    if (fopen("input.txt", "r")) {
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    }

    int test = 1;
    cin >> test;
    while (test--) {
        solve();
    }
    return 0;
}
