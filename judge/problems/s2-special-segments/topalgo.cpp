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
    int ans = 0; 
    stack <int> mystack; 
    for (int i = 0; i < n; i++) {
      while (mystack.empty() == false && a[mystack.top()] < a[i]) {
        mystack.pop(); 
      }
      if (mystack.empty() == false) {
        ans++; 
      }
      mystack.push(i);
    }
    while (mystack.empty() == false) {
      mystack.pop(); 
    }
    for (int i = n - 1; i >= 0; i--) {
      while (mystack.empty() == false && a[mystack.top()] < a[i]) {
        mystack.pop();
      }
      if (mystack.empty() == false) {
        ans++; 
      }
      mystack.push(i);
    }
    cout << ans << endl;
  }
  return 0; 
}
