#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n;
int a[MAX], pos[MAX];
bool gone[MAX];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pos[a[i]] = i;
        gone[i] = false;
    }
    set<int> alive;   // original positions still in the list
    for (int i = 1; i <= n; i++) alive.insert(i);
    int lo = 1, hi = n, ops = 0;
    while (true) {
        // smallest and largest values still present
        while (lo <= n && gone[lo]) lo++;
        while (hi >= 1 && gone[hi]) hi--;
        if (lo > hi) break;
        int p = min(pos[lo], pos[hi]), q = max(pos[lo], pos[hi]);
        auto it = alive.lower_bound(p);
        while (it != alive.end() && *it <= q) {
            gone[a[*it]] = true;
            it = alive.erase(it);
        }
        ops++;
    }
    cout << ops << "\n";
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
