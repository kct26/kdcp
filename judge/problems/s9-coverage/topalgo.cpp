#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    long long s;
    cin >> n >> s;
    vector <pair <int, int>> a(n);
    for (auto &p : a) {
      cin >> p.first >> p.second;
    }
    sort(a.begin(), a.end());
    long long sum = 0;
    int l = 0, ans = INT_MAX;
    for (int r = 0; r < n; r++) {
      sum += a[r].second;
      while (l <= r && sum >= s) {
        ans = min(ans, a[r].first - a[l].first);
        sum -= a[l].second;
        l++;
      }
    }
    cout << (ans == INT_MAX ? -1 : ans) << endl;
  }
  return 0;
}
