#include <bits/stdc++.h>
using namespace std;

// the same process, written with vectors and head indices
int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> aid, aval, bid, bval;
        for (int i = 1; i <= n; i++) { int x; cin >> x; aid.push_back(i); aval.push_back(x); }
        size_t ha = 0, hb = 0;
        vector<int> out;
        while (ha < aid.size() || hb < bid.size()) {
            int id, x;
            if (ha < aid.size()) { id = aid[ha]; x = aval[ha]; ha++; }
            else { id = bid[hb]; x = bval[hb]; hb++; }
            if (x == 1) out.push_back(id);
            else if (x % 2 == 0) { bid.push_back(id); bval.push_back(x / 2); }
            else { aid.push_back(id); aval.push_back(x - 1); }
        }
        for (int i = 0; i < n; i++) cout << out[i] << " \n"[i + 1 == n];
    }
}
