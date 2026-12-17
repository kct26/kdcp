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
    long long ans = 0LL; 
    for (int j = 0; j <= 29; j++) {
      int len = 0; 
      for (int i = 0; i < n; i++) {
        if ((a[i] & (1 << j)) > 0) {
          len++; 
          ans += (1LL << (long long) j) * len;
        }
        else {
          len = 0;
        }
      }
    }
    cout << ans << endl;
  } 
  return 0; 
}
