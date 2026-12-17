#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    stack <long long> mystack;
    for (int i = 0; i < n; i++) {
      string s;
      cin >> s;
      if (s == "+") {
        long long x = mystack.top();
        mystack.pop();
        long long y = mystack.top();
        mystack.pop();
        mystack.push(x + y);
      }
      else {
        mystack.push(stoll(s));
      }
    }
    cout << mystack.top() << endl;
  }
  return 0;
}
