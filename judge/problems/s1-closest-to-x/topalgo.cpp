#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, X;
    cin >> n >> X;
    vector <pair <int, int>> a;
    for (int i = 0; i < n; i++) {
      int v;
      cin >> v; 
      a.push_back(make_pair(abs(X - v), v)); 
    }       
    sort(a.begin(), a.end()); 
    for (int i = 0; i < n; i++) {
      cout << a[i].second << ' ';
    }
    cout << endl;
  }
  return 0; 
}
