#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    long long ans = 0LL;
    for (int i = 0; i < n; i++) {
      long long x;
      cin >> x;
      ans ^= x;
    }
    cout << ans << endl;
  }
  return 0;
}
