#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <bitset <31>> a(n);
    for (int i = 0; i < n; i++) {
      int k;
      cin >> k;
      for (int j = 0; j < k; j++) {
        int day;
        cin >> day;
        a[i].set(day);
      }
    }
    int ans = 0;
    for (int i = 0; i < n; i++) {
      for (int j = i + 1; j < n; j++) {
        ans = max(ans, (int) (a[i] & a[j]).count());
      }
    }
    cout << ans << endl;
  }
  return 0;
}
