#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 100005;

int n, k;
int a[MAX], cnt[MAX];

void solve() {
    cin >> n >> k;
    int mx = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        cnt[a[i]]++;
        mx = max(mx, a[i]);
    }
    int ans = 0;
    for (int d = 2; d <= mx; d++) {
        // sliding window over the multiples d, 2d, 3d, ...
        int lo = d, sum = 0;
        for (int v = d; v <= mx; v += d) {
            sum += cnt[v];
            while (v - lo > k) {
                sum -= cnt[lo];
                lo += d;
            }
            ans = max(ans, sum);
        }
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; i++) cnt[a[i]] = 0;   // reset for the next test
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
