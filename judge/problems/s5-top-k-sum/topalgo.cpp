#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, numQueries, k;
    cin >> n >> numQueries >> k;
    multiset <int> small, large;
    long long sum = 0;
    for (int i = 0; i < n; i++) {
      int x;
      cin >> x;
      small.insert(x);
    }
    function <void()> balance = [&]() {
      while ((int) large.size() < k) {
        int x = *small.rbegin();
        small.erase(prev(small.end()));
        large.insert(x);
        sum += x;
      }
      while ((int) large.size() > k) {
        int x = *large.begin();
        large.erase(large.begin());
        small.insert(x);
        sum -= x;
      }
      while (small.empty() == false && large.empty() == false && *small.rbegin() > *large.begin()) {
        int x = *small.rbegin();
        int y = *large.begin();
        small.erase(prev(small.end()));
        large.erase(large.begin());
        small.insert(y);
        large.insert(x);
        sum += x - y;
      }
    };
    balance();
    for (int query = 0; query < numQueries; query++) {
      int type;
      cin >> type;
      if (type == 1) {
        int x, y;
        cin >> x >> y;
        multiset <int>::iterator it = large.find(x);
        if (it != large.end()) {
          large.erase(it);
          sum -= x;
        }
        else {
          it = small.find(x);
          small.erase(it);
        }
        small.insert(y);
      }
      else {
        cin >> k;
      }
      balance();
      cout << sum << endl;
    }
  }
  return 0;
}
