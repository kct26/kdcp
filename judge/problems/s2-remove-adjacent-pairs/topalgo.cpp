#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    string s;
    cin >> s; 
    stack <char> mystack; 
    for (int i = 0; i < (int) s.size(); i++) {
      if (mystack.empty() == true || (mystack.empty() == false && mystack.top() != s[i])) {
        mystack.push(s[i]); 
      }
      else {
        mystack.pop(); 
      }
    }
    string ans = "";
    while (mystack.empty() == false) {
      ans.push_back(mystack.top()); 
      mystack.pop(); 
    }
    reverse(ans.begin(), ans.end()); 
    if (ans.empty() == true) {
      cout << "-";
    }
    else {
      cout << ans;
    }
    cout << endl;
  }
  return 0; 
}
