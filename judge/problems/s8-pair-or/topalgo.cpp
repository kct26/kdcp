#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <int> a(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i];
    }
    long long ans = 0;
    for (int b = 0; b < 30; b++) {
      long long cnt0 = 0, cnt1 = 0;
      for (auto x: a) {
        if ((x & (1 << b)) == 0) {
          cnt0++;
        }
        else {
          cnt1++;
        }
      }                                                        
      ans += (cnt0 * cnt1 + cnt1 * (cnt1 - 1) / 2) * (1LL << (long long) b);
    }
    cout << ans << endl;
  }
  return 0;
}
