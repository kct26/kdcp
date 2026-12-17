#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n; 
    vector <int> ans; 
    for (int i = 0; i < n; i++) {
      int x;
      cin >> x; 
      if (abs(x) % 2 == 0) {
        ans.push_back(x); 
      }
    }
    if (ans.empty() == true) {
      cout << -1 << endl; 
    }
    else {
      for (auto x: ans) {
        cout << x << ' '; 
      }
      cout << endl;
    }
  }
  return 0; 
}
