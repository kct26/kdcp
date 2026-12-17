#include <bits/stdc++.h>
using namespace std;
int a[200005], pre[200005], nxt[200005], ans[200005], seen[200005];
bool removed[200005];
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
      cin >> a[i];
      pre[i] = i - 1;
      nxt[i] = i + 1;
      ans[i] = -1;
      removed[i] = false;
      seen[i] = 0;
    }
    function <bool(int)> check = [&](int i) {
      if (i < 0 || i >= n || removed[i] == true) {
        return false;
      }
      if (pre[i] == -1 || nxt[i] == n) {
        return false;
      }
      return a[i] == abs(a[pre[i]] - a[nxt[i]]);
    };
    queue <int> myqueue;
    for (int i = 0; i < n; i++) {
      if (check(i) == true) {
        myqueue.push(i);
      }
    }
    int turn = 0;
    while (myqueue.empty() == false) {
      turn++;
      int cnt = (int) myqueue.size();
      vector <int> cur(cnt);
      for (int i = 0; i < cnt; i++) {
        cur[i] = myqueue.front();
        myqueue.pop();
        removed[cur[i]] = true;
        ans[cur[i]] = turn;
      }
      vector <int> candidate;
      for (int i: cur) {
        int l = pre[i];
        int r = nxt[i];
        if (l >= 0) {
          nxt[l] = r;
          if (removed[l] == false) {
            candidate.push_back(l);
          }
        }
        if (r < n) {
          pre[r] = l;
          if (removed[r] == false) {
            candidate.push_back(r);
          }
        }
      }
      for (int i: candidate) {
        if (seen[i] != turn && check(i) == true) {
          seen[i] = turn;
          myqueue.push(i);
        }
      }
    }
    for (int i = 0; i < n; i++) {
      cout << ans[i] << ' ';
    }
    cout << endl;
  }
  return 0;
}
