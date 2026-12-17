#include <bits/stdc++.h>
using namespace std;
int main () {
  int numQuery;
  cin >> numQuery; 
  priority_queue <int, vector <int>, greater <int> > pq, pq2; 
  for (int query = 1; query <= numQuery; query++) {
    int type; 
    cin >> type; 
    if (type == 1) {
      int value;
      cin >> value; 
      pq.push(value); 
    }
    else if (type == 2) {
      int value;
      cin >> value; 
      pq2.push(value); 
    }
    else {
      while (!pq2.empty() && pq2.top() == pq.top()) {
        pq.pop();
        pq2.pop(); 
      }
      cout << pq.top() << endl; 
    }
  }
  return 0; 
}
