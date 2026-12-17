#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, k;
    cin >> n >> k;
    priority_queue <int, vector <int>, greater <int>> pq;
    for (int i = 0; i < n; i++) {
      int x;
      cin >> x;
      pq.push(x);
      if ((int) pq.size() > k) {
        pq.pop();
      }
      if (i >= k - 1) {
        cout << pq.top() << ' ';
      }
    }
    cout << endl;
  }
  return 0;
}
