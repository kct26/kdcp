#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n, m;
int a[MAX], b[MAX], cnt[MAX];

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) {
        cin >> b[i];
        cnt[i] = 0;
    }
    int good = 0;   // how many values reach their quota in the window [l, r]
    int best = -1, l = 1;
    for (int r = 1; r <= n; r++) {
        cnt[a[r]]++;
        if (cnt[a[r]] == b[a[r]]) good++;
        while (good == m) {
            if (best == -1 || r - l + 1 < best) best = r - l + 1;
            if (cnt[a[l]] == b[a[l]]) good--;
            cnt[a[l]]--;
            l++;
        }
    }
    cout << best << "\n";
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
