#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    if (n <= 3) {
      cout << n << endl;
      continue; 
    }
    queue <string> myqueue;
    myqueue.push("1");
    myqueue.push("2");
    myqueue.push("3"); 
    string ans; 
    while (myqueue.empty() == false) {
      string s = myqueue.front();
      n--; 
      if (n == 0) {
        ans = s; 
        break; 
      }
      myqueue.pop(); 
      for (char ch = '1'; ch <= '3'; ch++) {
        if (ch == s.back()) {
          continue; 
        }
        string nxts = s;
        nxts += ch;
        myqueue.push(nxts);   
      }
    }
    cout << ans << endl;
  }
  return 0; 
}
