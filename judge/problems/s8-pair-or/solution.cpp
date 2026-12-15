#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 100005;

int a[MAX], n;

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    ll pairs = 1LL * n * (n - 1) / 2;
    ll total = 0;
    for (int b = 0; b < 30; b++) {
        ll zero = 0;    // how many numbers do not have bit b
        for (int i = 1; i <= n; i++)
            if (((a[i] >> b) & 1) == 0) zero++;
        ll withBit = pairs - zero * (zero - 1) / 2;   // a pair loses bit b only if both numbers miss it
        total += withBit * (1LL << b);
    }
    cout << total << "\n";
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
