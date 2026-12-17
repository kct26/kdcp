#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, k;
    cin >> n >> k;
    vector <int> a(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i]; 
    }
    int ans = 0;   
    for (int j = 29; j >= 0; j--) {
      vector <int> new_a; 
      for (int i = 0; i < (int) a.size(); i++) {
        if ((a[i] & (1 << j)) > 0) {
          new_a.push_back(a[i]); 
        }
      }
      if ((int) new_a.size() >= k) {
        ans += (1 << j); 
        a.swap(new_a); 
      }
    }
    cout << ans << endl;
  }
  return 0;
}
