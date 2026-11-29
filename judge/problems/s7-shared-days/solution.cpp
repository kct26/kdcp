#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 5005;

bitset<31> days[MAX];
int n;

void solve() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        days[i].reset();
        int k;
        cin >> k;
        while (k--) {
            int d;
            cin >> d;
            days[i][d] = 1;
        }
    }
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int shared = (days[i] & days[j]).count();
            best = max(best, shared);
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
