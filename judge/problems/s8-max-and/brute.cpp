#include <bits/stdc++.h>
using namespace std;

int n, k, best;
vector<int> a;

// try every way to choose k positions
void go(int i, int chosen, int cur) {
    if (chosen == k) { best = max(best, cur); return; }
    if (n - i < k - chosen) return;
    go(i + 1, chosen + 1, chosen == 0 ? a[i] : cur & a[i]);
    go(i + 1, chosen, cur);
}

int main() {
    int T; cin >> T;
    while (T--) {
        cin >> n >> k;
        a.assign(n, 0);
        for (int& x : a) cin >> x;
        best = 0;
        go(0, 0, 0);
        cout << best << '\n';
    }
}
