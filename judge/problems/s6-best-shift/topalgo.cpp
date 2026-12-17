#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, numQueries;
    cin >> n >> numQueries;
    vector <int> a(n), b(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i];
    }
    for (int i = 0; i < n; i++) {
      cin >> b[i];
    }
    map <int, int> cnt;
    for (int i = 0; i < n; i++) {
      cnt[b[i] - a[i]]++;
    }
    priority_queue <int> pq, pqDel;
    for (map <int, int>::iterator it = cnt.begin(); it != cnt.end(); it++) {
      pq.push(it->second);
    }
    for (int query = 0; query < numQueries; query++) {
      int type;
      cin >> type;
      if (type == 1 || type == 2) {
        int pos, x;
        cin >> pos >> x;
        pos--;
        int oldDiff = b[pos] - a[pos];
        pqDel.push(cnt[oldDiff]);
        cnt[oldDiff]--;
        if (cnt[oldDiff] > 0) {
          pq.push(cnt[oldDiff]);
        }
        if (type == 1) {
          a[pos] = x;
        }
        else {
          b[pos] = x;
        }
        int newDiff = b[pos] - a[pos];
        if (cnt[newDiff] > 0) {
          pqDel.push(cnt[newDiff]);
        }
        cnt[newDiff]++;
        pq.push(cnt[newDiff]);
      }
      else {
        while (pq.empty() == false && pqDel.empty() == false && pq.top() == pqDel.top()) {
          pq.pop();
          pqDel.pop();
        }
        cout << pq.top() << endl;
      }
    }
  }
  return 0;
}
