#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    map <int, int> id;
    map <int, deque <int>> events;
    int numQueries;
    cin >> numQueries;
    for (int query = 0; query < numQueries; query++) {
      int type;
      cin >> type; 
      if (type == 1) {
        int c;
        cin >> c; 
        id[query] = c; 
        events[c].push_back(query); 
      }
      else if (type == 2) {
        int c;
        cin >> c; 
        int firstEvent = events[c].front(); 
        events[c].pop_front(); 
        id.erase(id.find(firstEvent)); 
      }
      else {
        if (id.empty() == true) {
          cout << -1 << endl;
          continue; 
        }
        map <int, int>::iterator it = id.begin(); 
        cout << it->second << endl;
      }
    }   
  }
  return 0;
}
