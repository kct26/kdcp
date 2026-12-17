#include <bits/stdc++.h>
using namespace std;
int main () {
  while (true) {
    int n;
    cin >> n; 
    if (n == 0) {
      break; 
    }
    priority_queue <int, vector <int>, greater <int> > pq; 
    for (int i = 1; i <= n; i++) {
      int x;
      cin >> x; 
      pq.push(x); 
    }
    long long ans = 0; 
    while ((int) pq.size() > 1) {
      int top1 = pq.top();
      pq.pop();
      int top2 = pq.top();
      pq.pop(); 
      ans += top1 + top2; 
      pq.push(top1 + top2); 
    }
    cout << ans << endl; 
  }
  return 0; 
}
