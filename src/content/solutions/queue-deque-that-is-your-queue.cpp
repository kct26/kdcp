#include <bits/stdc++.h>
using namespace std;
int P, C;
queue <int> Q; 
int testCase = 0; 
int main () {
  while (true) {
    testCase++; 
    while (!Q.empty()) {
      Q.pop(); 
    }
    cin >> P >> C; 
    if (P == 0 && C == 0) {
      break; 
    }
    cout << "Case " << testCase << ":" << endl; 
    for (int i = 1; i <= min(P, C); i++) {
      Q.push(i);
    }
    for (int command = 1; command <= C; command++) {
      char type;
      cin >> type;
      if (type == 'N') {
        int firstPerson = Q.front();
        cout << firstPerson << endl;
        Q.pop();
        Q.push(firstPerson); 
      }
      else {
        int priorityPerson;
        cin >> priorityPerson;
        queue <int> Q1; 
        while (!Q.empty()) {
          Q1.push(Q.front()); 
          Q.pop(); 
        }
        Q.push(priorityPerson);
        while (!Q1.empty()) {
          int person = Q1.front();
          Q1.pop();
          if (person != priorityPerson) {
            Q.push(person); 
          }
        }
      }
    }
  }
  return 0; 
}
