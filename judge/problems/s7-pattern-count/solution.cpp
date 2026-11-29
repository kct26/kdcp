#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 100000;

bitset<MAX> one, zero, ok;
int n, k;
string s, t;

void solve() {
    cin >> n >> k >> s >> t;
    one.reset();
    zero.reset();
    for (int i = 0; i < n; i++) {
        if (s[i] == '1') one[i] = 1;
        else zero[i] = 1;
    }
    // ok[l] = 1 while the piece starting at l still matches t
    ok.set();
    for (int j = 0; j < k; j++) {
        if (t[j] == '1') ok &= (one >> j);
        else ok &= (zero >> j);
    }
    cout << ok.count() << "\n";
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
