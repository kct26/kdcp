#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

pair<ll, ll> p[MAX];   // (strength, cost)
int n, k;

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> p[i].first >> p[i].second;
    sort(p + 1, p + n + 1, greater<pair<ll, ll>>());   // strongest first

    priority_queue<ll> heap;   // costs of the k-1 cheapest athletes stronger than the current one
    ll sum = 0;
    ll best = LLONG_MIN;       // the answer can be negative
    for (int i = 1; i <= n; i++) {
        ll a = p[i].first, b = p[i].second;
        if ((int)heap.size() == k - 1) best = max(best, a - b - sum);
        heap.push(b);
        sum += b;
        if ((int)heap.size() > k - 1) {
            sum -= heap.top();
            heap.pop();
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
