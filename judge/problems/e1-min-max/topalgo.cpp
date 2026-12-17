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
    int minValue = a[0], maxValue = a[0];
    for (int i = 1; i < n; i++) {
      minValue = min(minValue, a[i]);
      maxValue = max(maxValue, a[i]); 
    }
    cout << minValue << ' ' << maxValue << endl; 
  }
  return 0; 
}
