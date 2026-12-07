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
    ll total = 0;
    for (int b = 0; b < 30; b++) {
        ll run = 0;     // how many elements in a row, ending at i, have bit b
        ll cnt = 0;     // segments whose AND keeps bit b
        for (int i = 1; i <= n; i++) {
            if ((a[i] >> b) & 1) run++;
            else run = 0;
            cnt += run;
        }
        total += cnt * (1LL << b);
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
