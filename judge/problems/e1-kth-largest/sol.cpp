#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n, k; cin >> n >> k;
        priority_queue<int, vector<int>, greater<int>> pq;   // the k largest so far
        vector<int> out;
        for (int i = 0; i < n; i++) {
            int x; cin >> x;
            pq.push(x);
            if ((int)pq.size() > k) pq.pop();
            if ((int)pq.size() == k) out.push_back(pq.top());
        }
        for (size_t i = 0; i < out.size(); i++) cout << out[i] << " \n"[i + 1 == out.size()];
    }
}
