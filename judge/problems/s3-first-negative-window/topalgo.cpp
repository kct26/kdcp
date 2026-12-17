#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, k;
    cin >> n >> k; 
    vector <int> a(n + 1);
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
    }
    queue <int> myqueue; 
    for (int i = 1; i <= k; i++) {
      if (a[i] < 0) {
        myqueue.push(i); 
      }
    }
    int l = 1, r = k; 
    while (r <= n) {
      if (myqueue.empty() == false) {
        cout << a[myqueue.front()] << ' '; 
      }
      else {
        cout << 0 << ' '; 
      }
      if (myqueue.empty() == false && l == myqueue.front()) {
        myqueue.pop(); 
      }
      l++;
      r++;
      if (r <= n && a[r] < 0) {
        myqueue.push(r);  
      }
    }
    cout << endl;
  }
  return 0; 
}
