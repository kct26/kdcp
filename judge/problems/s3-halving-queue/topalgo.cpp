#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    queue <pair <int, int>> myqueue; 
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
      int x;
      cin >> x;
      myqueue.push(make_pair(x, i)); 
    }
    while (myqueue.empty() == false) {
      pair <int, int> pr = myqueue.front();
      myqueue.pop(); 
      if (pr.first == 1) {
        cout << pr.second << ' '; 
        continue; 
      }
      myqueue.push(make_pair(pr.first / 2, pr.second));
      myqueue.push(make_pair((pr.first + 1) / 2, pr.second));
    }
    cout << endl;
  }
  return 0; 
}
