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
    sort(a.begin(), a.end());
    int ans = a[1] ^ a[0];
    for (int i = 2; i < n; i++) {
      ans = min(ans, a[i] ^ a[i - 1]); 
    }
    cout << ans << endl;
  } 
  return 0; 
}
