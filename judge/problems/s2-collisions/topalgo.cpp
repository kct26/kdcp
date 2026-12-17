#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    stack <int> mystack;
    for (int i = 0; i < n; i++) {
      int x;
      cin >> x; 
      if (mystack.empty() == true) {
        mystack.push(x); 
      }
      else {
        if (x > 0) {
          mystack.push(x); 
        }
        else {
          while (mystack.empty() == false && mystack.top() > 0 && mystack.top() < abs(x)) {
            mystack.pop();     
          }
          if (mystack.empty() == false) {
            if (mystack.top() > 0) {
              if (mystack.top() == abs(x)) {
                mystack.pop(); 
              }
            }
            else {
              mystack.push(x);
            }
          }
          else {
            mystack.push(x);
          }
        }
      }
    }
    vector <int> ans; 
    while (mystack.empty() == false) {
      ans.push_back(mystack.top());
      mystack.pop();
    }
    reverse(ans.begin(), ans.end());
    cout << (int) ans.size() << endl;
    for (int i = 0; i < (int) ans.size(); i++) {
      cout << ans[i] << ' ';
    }
    if (ans.empty() == false) {
      cout << endl;
    }
  }
  return 0; 
}
