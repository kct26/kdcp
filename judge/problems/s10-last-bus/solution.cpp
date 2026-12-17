#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n;
ll a[MAX];

ll cost(int l, int r) {   // discord of a bus holding a[l..r]
    ll d = a[r] - a[l];
    return d * d;
}

void solve() {
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a, a + n);
    for (int k = 1; k <= n; k++) {
        int q = n / k, r = n % k;
        ll sum = 0;
        for (int i = 0; i < q * k; i += k) sum += cost(i, i + k - 1);
        if (r > 0) sum += cost(q * k, n - 1);   // start with the small bus at the end
        ll ans = sum;
        if (r > 0) {
            for (int i = (q - 1) * k; i >= 0; i -= k) {
                // swap the small bus with the full bus just before it: only two buses change
                sum -= cost(i, i + k - 1) + cost(i + k, i + k + r - 1);
                sum += cost(i, i + r - 1) + cost(i + r, i + r + k - 1);
                ans = min(ans, sum);
            }
        }
        cout << ans << " ";
    }
    cout << "\n";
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
