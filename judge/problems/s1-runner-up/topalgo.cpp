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
    int ans = -1; 
    sort(a.begin(), a.end()); 
    for (int i = n - 2; i >= 0; i--) {
      if (a[i] != a.back()) {
        ans = a[i];
        break;
      }
    }
    cout << ans << endl;
  }
  return 0; 
}
