#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest; 
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, k;
    cin >> n >> k; 
    vector <pair <int, int>> a(n); 
    for (int i = 0; i < n; i++) {
      cin >> a[i].first >> a[i].second; 
    }
    sort(a.begin(), a.end()); 
    priority_queue <int, vector <int>, greater <int>> pq; 
    for (int i = 0; i < k; i++) {
      pq.push(a[i].second); 
    }                      
    int ans = 0; 
    if (a[k - 1].first <= pq.top()) {
      ans = pq.top() - a[k - 1].first; 
    }
    for (int i = k; i < n; i++) {
      pq.pop(); 
      pq.push(a[i].second); 
      if (a[i].first <= pq.top()) {
        ans = max(ans, pq.top() - a[i].first); 
      }
    }
    cout << ans << endl;
  }
  return 0; 
}
