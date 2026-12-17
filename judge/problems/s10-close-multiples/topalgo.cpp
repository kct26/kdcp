#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest; 
  cin >> numTest; 
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, k;
    cin >> n >> k; 
    vector <int> a(n); 
    int maxValue = 0; 
    for (int i = 0; i < n; i++) {
      cin >> a[i];
      maxValue = max(maxValue, a[i]); 
    }
    sort(a.begin(), a.end()); 
    vector <vector <int>> list_position(maxValue + 1); 
    for (int i = 0; i < n; i++) {
      list_position[a[i]].push_back(i); 
    }
    int ans = 0;
    for (int d = 2; d <= maxValue; d++) {
      vector <int> save; 
      for (int j = d; j <= maxValue; j += d) {
        for (auto p: list_position[j]) {
          save.push_back(a[p]); 
        }
      }
      int j = 0; 
      for (int i = 0; i < (int) save.size(); i++) {
        while (save[i] - save[j] > k) {
          j++;   
        }  
        ans = max(ans, i - j + 1); 
      }
    }
    cout << ans << endl;
  }
  return 0; 
}
