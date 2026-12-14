#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> L, R;
vector<bool> used;

bool place(int i) {
    if (i == n) return true;
    for (int x = L[i]; x <= R[i]; x++)
        if (!used[x]) {
            used[x] = true;
            if (place(i + 1)) return true;
            used[x] = false;
        }
    return false;
}

int main() {
    int T; cin >> T;
    while (T--) {
        cin >> n;
        L.assign(n, 0); R.assign(n, 0); used.assign(n + 1, false);
        for (int i = 0; i < n; i++) cin >> L[i] >> R[i];
        cout << (place(0) ? "YES" : "NO") << '\n';
    }
}
