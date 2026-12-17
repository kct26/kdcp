#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n;
int a[MAX], spf[MAX];
ll e[MAX];

// can a become a permutation of 1..n with this k?
bool check(ll k) {
    vector<pair<int, int>> v;   // (root, how many times it can be divided)
    for (int i = 1; i <= n; i++) {
        int x = a[i], cnt = 0;
        while (x % k == 0) x /= k, cnt++;
        if (x > n) return false;
        v.push_back({x, cnt});
    }
    // same root together, larger counts first
    sort(v.begin(), v.end(), [](auto& p, auto& q) { return p.first != q.first ? p.first < q.first : p.second > q.second; });
    for (int i = 0; i < n;) {
        int j = i, r = v[i].first;
        while (j < n && v[j].first == r) j++;
        int L = 0;                                  // targets r, rk, rk^2, ... that are <= n
        for (ll t = r; t <= n; t *= k) L++;
        if (j - i != L) return false;
        for (int q = i; q < j; q++)
            if (v[q].second < L - 1 - (q - i)) return false;
        i = j;
    }
    return true;
}

void solve() {
    cin >> n;
    int mx = 0;
    for (int i = 1; i <= n; i++) cin >> a[i], mx = max(mx, a[i]);
    // exponents of (a_1 * ... * a_n) / n!
    for (int p = 0; p < MAX; p++) e[p] = 0;
    for (int i = 1; i <= n; i++)
        for (int y = a[i]; y > 1; y /= spf[y]) e[spf[y]]++;
    for (int x = 2; x <= n; x++)
        for (int y = x; y > 1; y /= spf[y]) e[spf[y]]--;
    ll g = 0;
    vector<int> ps;
    for (int p = 2; p < MAX; p++) {
        if (e[p] < 0) { cout << -1 << "\n"; return; }
        if (e[p] > 0) g = __gcd(g, e[p]), ps.push_back(p);
    }
    if (g == 0) {   // product already equals n!: only an existing permutation works
        vector<int> b(a + 1, a + n + 1);
        sort(b.begin(), b.end());
        for (int i = 0; i < n; i++)
            if (b[i] != i + 1) { cout << -1 << "\n"; return; }
        cout << 0 << "\n";
        return;
    }
    vector<ll> cs;   // possible numbers of operations: divisors of g
    for (ll c = 1; c * c <= g; c++)
        if (g % c == 0) {
            cs.push_back(c);
            if (c != g / c) cs.push_back(g / c);
        }
    sort(cs.begin(), cs.end());
    for (ll c : cs) {
        ll k = 1;   // k = product of p^(e_p / c)
        for (int p : ps) {
            for (ll t = 0; t < e[p] / c && k <= mx; t++) k *= p;
            if (k > mx) break;
        }
        if (k <= mx && check(k)) { cout << c << "\n"; return; }
    }
    cout << -1 << "\n";
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    if (fopen("input.txt", "r")) {
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    }

    for (int i = 2; i < MAX; i++)
        if (spf[i] == 0)
            for (int j = i; j < MAX; j += i)
                if (spf[j] == 0) spf[j] = i;

    int test = 1;
    cin >> test;
    while (test--) {
        solve();
    }
    return 0;
}
