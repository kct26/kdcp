#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 100005;

int n;
int a[MAX], ans[MAX], best[MAX];
vector<int> divs[MAX];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = n; i >= 1; i--) {
        ans[i] = best[a[i]];                    // nearest position to the right divisible by a[i]
        for (int d : divs[a[i]]) best[d] = i;   // i is now the nearest multiple of each divisor
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << " ";
    cout << "\n";
    for (int i = 1; i <= n; i++)
        for (int d : divs[a[i]]) best[d] = -1;  // reset for the next test
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    if (fopen("input.txt", "r")) {
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    }

    for (int d = 1; d < MAX; d++)
        for (int m = d; m < MAX; m += d) divs[m].push_back(d);
    for (int v = 0; v < MAX; v++) best[v] = -1;

    int test = 1;
    cin >> test;
    while (test--) {
        solve();
    }
    return 0;
}
