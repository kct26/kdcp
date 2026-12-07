#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int q; cin >> q;
        while (q--) {
            int type; cin >> type;
            if (type == 1) {
                string s; cin >> s;
                long long v = 0;
                for (char c : s) v = v * 2 + (c - '0');
                cout << v << '\n';
            } else {
                long long x; cin >> x;
                string r;
                for (int b = 59; b >= 0; b--)
                    if (!r.empty() || (x >> b & 1)) r += char('0' + (x >> b & 1));
                if (r.empty()) r = "0";
                cout << r << '\n';
            }
        }
    }
}
