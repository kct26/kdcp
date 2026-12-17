#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    priority_queue <int, vector <int>, greater <int>> pq, pqDel;
    int n, numQueries;
    cin >> n >> numQueries;
    vector <int> a(n);
    map <int, set <int>> listPos;
    for (int i = 0; i < n; i++) {
      cin >> a[i];
      set <int> &myset = listPos[a[i]];
      set <int>::iterator it = myset.end();
      if (it != myset.begin()) {
        it--;
        pq.push(i - (*it));
      }
      myset.insert(i);
    }
    for (int query = 0; query < numQueries; query++) {
      int type;
      cin >> type;
      if (type == 1) {
        int pos, x;
        cin >> pos >> x;
        pos--;
        if (a[pos] == x) {
          continue;
        }
        set <int> &myset = listPos[a[pos]];
        set <int>::iterator it = myset.find(pos);
        set <int>::iterator itNext = it;
        itNext++;
        if (it != myset.begin()) {
          set <int>::iterator itPrev = it;
          itPrev--;
          pqDel.push(pos - (*itPrev));
          if (itNext != myset.end()) {
            pqDel.push((*itNext) - pos);
            pq.push((*itNext) - (*itPrev));
          }
        }
        else {
          if (itNext != myset.end()) {
            pqDel.push((*itNext) - pos);
          }
        }
        myset.erase(it);
        a[pos] = x;
        set <int> &newSet = listPos[x];
        itNext = newSet.lower_bound(pos);
        if (itNext != newSet.begin()) {
          set <int>::iterator itPrev = itNext;
          itPrev--;
          pq.push(pos - (*itPrev));
          if (itNext != newSet.end()) {
            pqDel.push((*itNext) - (*itPrev));
            pq.push((*itNext) - pos);
          }
        }
        else {
          if (itNext != newSet.end()) {
            pq.push((*itNext) - pos);
          }
        }
        newSet.insert(pos);
      }
      else {
        while (pq.empty() == false && pqDel.empty() == false && pq.top() == pqDel.top()) {
          pq.pop();
          pqDel.pop();
        }
        if (pq.empty() == true) {
          cout << -1 << endl;
        }
        else {
          cout << pq.top() << endl;
        }
      }
    }
  }
  return 0;
}
