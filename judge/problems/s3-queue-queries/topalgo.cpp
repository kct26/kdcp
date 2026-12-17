#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int numQueries;
    cin >> numQueries;
    queue <int> myqueue;
    for (int query = 0; query < numQueries; query++) {
      int type;
      cin >> type;
      if (type == 1) {
        int x;
        cin >> x; 
        myqueue.push(x); 
      }
      else if (type == 2) {
        if (myqueue.empty() == false) {
          myqueue.pop(); 
        }
      }
      else {
        if (myqueue.empty() == true) {
          cout << -1;
        }
        else {
          cout << myqueue.front();
        }
        cout << endl;
      }
    }
  }
  return 0; 
}
