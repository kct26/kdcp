#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest; 
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    priority_queue <int> pq1;
    priority_queue <int, vector <int>, greater <int>> pq2; 
    long long sum1 = 0LL, sum2 = 0LL; 
    for (int i = 0; i < n; i++) {
      int x; 
      cin >> x; 
      if (pq1.empty() == true) {
        pq1.push(x); 
        sum1 += x; 
      }
      else if (pq1.top() >= x) {
        pq1.push(x);
        sum1 += x;  
      }
      else {
        pq2.push(x);
        sum2 += x;  
      }
      while ((int) pq1.size() - (int) pq2.size() >= 2) {
        int xTop = pq1.top();
        sum1 -= xTop;
        pq1.pop();
        sum2 += xTop;
        pq2.push(xTop);   
      }
      while ((int) pq2.size() > (int) pq1.size()) {
        int xTop = pq2.top();
        sum2 -= xTop; 
        pq2.pop();
        sum1 += xTop; 
        pq1.push(xTop); 
      }
      int xMid = pq1.top();
      int sz1 = (int) pq1.size();
      int sz2 = (int) pq2.size();
      cout << 1LL * xMid * sz1 - sum1 + sum2 - 1LL * xMid * sz2 << ' ';  
    }
    cout << endl;
  }
  return 0; 
}
