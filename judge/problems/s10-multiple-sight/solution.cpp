#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 100005;

int n;
int a[MAX];
vector<int> divs[MAX], pos[MAX];

void solve() {
    cin >> n;
    int mx = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        mx = max(mx, a[i]);
    }
    for (int d = 1; d <= mx; d++) pos[d].clear();
    for (int i = 1; i <= n; i++)
        for (int d : divs[a[i]]) pos[d].push_back(i);   // positions divisible by d, in order
    ll ans = 0;
    for (int d = 1; d <= mx; d++) {
        // next greater element to the right, inside the list pos[d]
        vector<int> st;
        for (int t = (int)pos[d].size() - 1; t >= 0; t--) {
            int p = pos[d][t];
            while (!st.empty() && a[st.back()] <= a[p]) st.pop_back();
            if (!st.empty()) ans += st.back() - p;
            st.push_back(p);
        }
    }
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    if (fopen("input.txt", "r")) {
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    }

    for (int d = 1; d < MAX; d++)
        for (int m = d; m < MAX; m += d) divs[m].push_back(d);

    int test = 1;
    cin >> test;
    while (test--) {
        solve();
    }
    return 0;
}
