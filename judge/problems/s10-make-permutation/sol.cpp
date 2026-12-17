#include <bits/stdc++.h>
using namespace std;

const int MAXV = 200000;
int spf[MAXV + 1];

// can a be made into a permutation of 1..n with this k?
bool feasible(const vector<int>& a, long long k) {
    int n = a.size();
    vector<pair<int, int>> rs;   // (root, number of divisions possible)
    for (int x : a) {
        int e = 0;
        while (x % k == 0) x /= k, e++;
        if (x > n) return false;
        rs.push_back({x, e});
    }
    sort(rs.begin(), rs.end(), [](auto& p, auto& q) { return p.first != q.first ? p.first < q.first : p.second > q.second; });
    for (int i = 0; i < n;) {
        int j = i, r = rs[i].first;
        while (j < n && rs[j].first == r) j++;
        int L = 0;
        for (long long t = r; t <= n; t *= k) L++;
        if (j - i != L) return false;
        for (int q = i; q < j; q++)
            if (rs[q].second < L - 1 - (q - i)) return false;
        i = j;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    for (int i = 2; i <= MAXV; i++)
        if (spf[i] == 0)
            for (int j = i; j <= MAXV; j += i)
                if (spf[j] == 0) spf[j] = i;
    vector<long long> e(MAXV + 1, 0);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        int mx = 0;
        for (int& x : a) cin >> x, mx = max(mx, x);
        fill(e.begin(), e.end(), 0);
        for (int x : a) for (int y = x; y > 1; y /= spf[y]) e[spf[y]]++;
        for (int x = 2; x <= n; x++) for (int y = x; y > 1; y /= spf[y]) e[spf[y]]--;
        bool neg = false;
        long long g = 0;
        vector<int> ps;
        for (int p = 2; p <= MAXV; p++) {
            if (e[p] < 0) neg = true;
            if (e[p] > 0) g = __gcd(g, e[p]), ps.push_back(p);
        }
        if (neg) { cout << -1 << '\n'; continue; }
        if (g == 0) {
            vector<int> b = a;
            sort(b.begin(), b.end());
            bool perm = true;
            for (int i = 0; i < n; i++) if (b[i] != i + 1) perm = false;
            cout << (perm ? 0 : -1) << '\n';
            continue;
        }
        vector<long long> cs;
        for (long long c = 1; c * c <= g; c++)
            if (g % c == 0) { cs.push_back(c); if (c != g / c) cs.push_back(g / c); }
        sort(cs.begin(), cs.end());
        long long ans = -1;
        for (long long c : cs) {
            long long k = 1;
            for (int p : ps) {
                for (long long t = 0; t < e[p] / c && k <= mx; t++) k *= p;
                if (k > mx) break;
            }
            if (k > mx) continue;   // k larger than every value: no operation is possible
            if (feasible(a, k)) { ans = c; break; }
        }
        cout << ans << '\n';
    }
}
