#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n, k; cin >> n >> k;
        vector<pair<long long, long long>> p(n);   // (strength, cost)
        for (auto& [a, b] : p) cin >> a >> b;
        sort(p.begin(), p.end(), greater<>());     // strongest first
        priority_queue<long long> heap;            // the k-1 cheapest costs seen so far
        long long sum = 0, best = LLONG_MIN;
        for (auto [a, b] : p) {
            if ((int)heap.size() == k - 1) best = max(best, a - b - sum);   // a is the weakest strength
            heap.push(b); sum += b;
            if ((int)heap.size() > k - 1) { sum -= heap.top(); heap.pop(); }
        }
        cout << best << '\n';
    }
}
