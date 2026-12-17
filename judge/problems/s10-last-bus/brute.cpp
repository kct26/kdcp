#include <bits/stdc++.h>
using namespace std;

// try every way to split the students into buses (set partitions), for small n only
int n, k;
vector<long long> a;
vector<int> grp;
long long best;

void rec(int i, int groups) {
    if (i == n) {
        vector<int> cnt(groups, 0);
        vector<long long> lo(groups, LLONG_MAX), hi(groups, LLONG_MIN);
        for (int t = 0; t < n; t++) cnt[grp[t]]++, lo[grp[t]] = min(lo[grp[t]], a[t]), hi[grp[t]] = max(hi[grp[t]], a[t]);
        int small = 0;
        for (int g = 0; g < groups; g++) {
            if (cnt[g] > k) return;
            if (cnt[g] < k) small++;
        }
        if (small > 1) return;
        long long s = 0;
        for (int g = 0; g < groups; g++) s += (hi[g] - lo[g]) * (hi[g] - lo[g]);
        best = min(best, s);
        return;
    }
    for (int g = 0; g <= groups; g++) {
        grp[i] = g;
        rec(i + 1, max(groups, g + 1));
    }
}

int main() {
    int T; cin >> T;
    while (T--) {
        cin >> n;
        a.assign(n, 0);
        grp.assign(n, 0);
        for (auto& x : a) cin >> x;
        for (k = 1; k <= n; k++) {
            best = LLONG_MAX;
            rec(0, 0);
            cout << best << " \n"[k == n];
        }
    }
}
