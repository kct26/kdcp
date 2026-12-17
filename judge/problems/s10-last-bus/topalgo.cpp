#include <bits/stdc++.h>
using namespace std;
long long cost(const vector <int> &a, int l, int r) {
  long long d = 1LL * a[r] - a[l];
  return d * d;
}
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <int> a(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i];
    }
    sort(a.begin(), a.end());
    for (int k = 1; k <= n; k++) {
      int q = n / k, r = n % k;
      long long sum = 0LL;
      for (int i = 0; i < q * k; i += k) {
        sum += cost(a, i, i + k - 1);
      }
      if (r > 0) {
        sum += cost(a, q * k, n - 1);
      }
      long long ans = sum;
      if (r > 0) {
        for (int i = (q - 1) * k; i >= 0; i -= k) {
          sum -= cost(a, i, i + k - 1);
          sum -= cost(a, i + k, i + k + r - 1);
          sum += cost(a, i, i + r - 1);
          sum += cost(a, i + r, i + r + k - 1);
          ans = min(ans, sum);
        }
      }
      cout << ans << ' ';
    }
    cout << endl;
  }
  return 0;
}
