#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, k;
    cin >> n >> k;
    map <int, int> cnt;
    cnt[0] = 1;
    int p = 0;
    long long ans = 0;
    for (int i = 0; i < n; i++) {
      int x;
      cin >> x;
      p ^= x;
      ans += cnt[p ^ k];
      cnt[p]++;
    }
    cout << ans << endl;
  }
  return 0;
}
