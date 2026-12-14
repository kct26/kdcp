#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n;
ll S;
pair<ll, ll> v[MAX];   // (coordinate, people)

void solve() {
    cin >> n >> S;
    for (int i = 1; i <= n; i++) cin >> v[i].first >> v[i].second;
    sort(v + 1, v + n + 1);
    ll sum = 0, best = -1;
    int l = 1;
    for (int r = 1; r <= n; r++) {
        sum += v[r].second;
        // drop villages on the left while the rest is still enough
        while (sum - v[l].second >= S) {
            sum -= v[l].second;
            l++;
        }
        if (sum >= S) {
            ll len = v[r].first - v[l].first;
            if (best == -1 || len < best) best = len;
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
