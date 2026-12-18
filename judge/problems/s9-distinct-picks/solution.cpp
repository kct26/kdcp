#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n;

void solve() {
    cin >> n;
    vector<pair<int, int>> seg(n);   // stored as (r, l) so sorting goes by right end
    for (int i = 0; i < n; i++) {
        int l, r;
        cin >> l >> r;
        seg[i] = {r, l};
    }
    sort(seg.begin(), seg.end());
    set<int> freeNum;                // numbers nobody has taken yet
    for (int x = 1; x <= n; x++) freeNum.insert(x);
    for (auto [r, l] : seg) {
        // the smallest free number that is at least l
        auto it = freeNum.lower_bound(l);
        if (it == freeNum.end() || *it > r) {
            cout << "NO\n";
            return;
        }
        freeNum.erase(it);
    }
    cout << "YES\n";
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
