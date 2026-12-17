#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest; 
  cin >> numTest; 
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <int> a(n);
    int maxValue = 0; 
    for (int i = 0; i < n; i++) {
      cin >> a[i];
      maxValue = max(maxValue, a[i]); 
    }   
    vector <vector <int>> list_divisors(maxValue + 1); 
    for (int i = 1; i <= maxValue; i++) {
      for (int j = i; j <= maxValue; j += i) {
        list_divisors[j].push_back(i); 
      }
    }
    vector <int> nearest(maxValue + 1, -1);
    vector <int> ans(n);
    for (int i = n - 1; i >= 0; i--) {
      ans[i] = nearest[a[i]];
      for (auto d: list_divisors[a[i]]) {
        nearest[d] = i;  
      }  
    }
    for (auto x: ans) {
      cout << (x == -1 ? -1 : x + 1) << ' ';
    } 
    cout << endl;
  }
  return 0; 
}
