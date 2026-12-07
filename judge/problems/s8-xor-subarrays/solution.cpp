#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n, k;

void solve() {
    cin >> n >> k;
    map<int, int> cnt;      // how many prefixes so far have each XOR value
    cnt[0] = 1;             // the empty prefix
    int pre = 0;
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        pre ^= a;
        // a segment ending here has XOR k  <=>  an earlier prefix equals pre ^ k
        if (cnt.count(pre ^ k)) ans += cnt[pre ^ k];
        cnt[pre]++;
    }
    cout << ans << "\n";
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
