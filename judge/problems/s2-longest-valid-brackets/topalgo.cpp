#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    string s;
    cin >> s; 
    stack <int> mystack; 
    mystack.push(-1);
    int ans = 0; 
    for (int i = 0; i < (int) s.size(); i++) {
      if (s[i] == '(') {
        mystack.push(i);
      }
      else {
        if (mystack.empty() == false && mystack.top() != -1 && s[mystack.top()] == '(') {
          mystack.pop(); 
          ans = max(ans, i - mystack.top()); 
        }
        else {
          mystack.push(i);
        }
      }
    }
    cout << ans << endl;
  }
  return 0; 
}
