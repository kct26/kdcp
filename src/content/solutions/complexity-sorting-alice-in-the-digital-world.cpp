#include <bits/stdc++.h> 
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, m;
    cin >> n >> m; 
    vector <int> a(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i]; 
    } 
    int ans = -1; 
    for (int i = 0; i < n; i++) {
      if (a[i] == m) {
        int sum = a[i]; 
        for (int j = i - 1; j >= 0; j--) {
          if (a[j] <= m) {
            break; 
          }
          sum += a[j];
        }
        for (int j = i + 1; j < n; j++) {
          if (a[j] <= m) {
            break; 
          }
          sum += a[j];
        }
        ans = max(ans, sum);
      }
    }
    cout << ans << endl;
  }
  return 0; 
}
