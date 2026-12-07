#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int q;

void solve() {
    cin >> q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            string s;
            cin >> s;
            ll v = 0;
            for (char c : s) v = v * 2 + (c - '0');
            cout << v << "\n";
        } else {
            ll x;
            cin >> x;
            if (x == 0) {
                cout << 0 << "\n";
                continue;
            }
            string r;
            while (x > 0) {
                r += char('0' + (x & 1));   // lowest bit first
                x >>= 1;
            }
            reverse(r.begin(), r.end());
            cout << r << "\n";
        }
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
