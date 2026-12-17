#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest; 
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <pair <int, int>> a(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i].first >> a[i].second; 
    }
    sort(a.begin(), a.end()); 
    priority_queue <int, vector <int>, greater <int>> pq; 
    bool ans = true; 
    int p = 0; 
    for (int c = 1; c <= n; c++) {
      if (pq.empty() == false && pq.top() < c) {
        ans = false; 
        break; 
      }
      while (p < n && a[p].first <= c) {
        pq.push(a[p].second);
        p++; 
      }
      if (pq.empty() == false) {
        pq.pop(); 
      }
      else {
        ans = false;
        break; 
      }
    }
    cout << (ans == true ? "YES" : "NO") << endl;
  }
  return 0; 
}
