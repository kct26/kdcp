#include <bits/stdc++.h>
using namespace std;
int numTest;
int n, k;
int a[200005];  
int main () {
  cin >> numTest;
  for (int testCase = 1; testCase <= numTest; testCase++) {
    cin >> n >> k; 
    for (int i = 1; i <= n; i++) {
      cin >> a[i]; 
    }
    int ans = 0; 
    for (int bit = 30; bit >= 0; bit--) {
      int cnt = 0; 
      for (int i = 1; i <= n; i++) {
        if ((a[i] & (1 << bit)) == 0) {
          cnt++;   
        }
      }
      if (k >= cnt) {
        ans += (1 << bit); 
        k -= cnt; 
      }
    }
    cout << ans << endl;
  }
  return 0; 
}
