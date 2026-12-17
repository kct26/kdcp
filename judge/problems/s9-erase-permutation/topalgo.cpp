#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <int> a(n), pos(n + 1), previous(n), next(n);
    vector <bool> removed(n + 1, false);
    for (int i = 0; i < n; i++) {
      cin >> a[i];
      pos[a[i]] = i;
      previous[i] = i - 1;
      next[i] = i + 1;
    }
    int low = 1, high = n, ans = 0, remaining = n;
    while (remaining > 0) {
      while (removed[low] == true) {
        low++;
      }
      while (removed[high] == true) {
        high--;
      }
      int l = min(pos[low], pos[high]);
      int r = max(pos[low], pos[high]);
      int left = previous[l], right = next[r];
      for (int i = l; i != right; i = next[i]) {
        removed[a[i]] = true;
        remaining--;
      }
      if (left >= 0) {
        next[left] = right;
      }
      if (right < n) {
        previous[right] = left;
      }
      ans++;
    }
    cout << ans << endl;
  }
  return 0;
}
