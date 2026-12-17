#include <bits/stdc++.h>
using namespace std;
vector <int> listDivisors[200005]; 
vector <int> listPrimes;
bool isPrime[200005]; 
int a[200005];
int n; 
int cnt[200015]; 
void erathones() {
  for (int i = 2; i <= 200000; i++) {
    isPrime[i] = true; 
  }  
  for (int i = 2; i <= 200000; i++) {
    if (isPrime[i] == true) {
      listPrimes.push_back(i); 
      for (int j = i + i; j <= 200000; j += i) {
        isPrime[j] = false; 
      }
    }
  }
  for (int i = 1; i <= 200000; i++) {
    for (int j = i; j <= 200000; j += i) {
      listDivisors[j].push_back(i); 
    }
  }
}
int main() {
  erathones(); 
  int numTest;
  cin >> numTest;
  for (int testCase = 1; testCase <= numTest; testCase++) {
    cin >> n;
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
      cnt[i] = 0;
    }
    int gcd = a[1]; 
    for (int i = 0; i < (int) listDivisors[a[1]].size(); i++) {
      cnt[listDivisors[a[1]][i]]++; 
    }
    cout << 0 << ' '; 
    multiset <int> myset;
    for (int j = 0; j < (int) listPrimes.size(); j++) {
      if (1LL * gcd * listPrimes[j] <= n) {
        myset.insert(cnt[gcd * listPrimes[j]]); 
      }
      else {
        break; 
      }
    }
    myset.insert(0); 
    for (int i = 2; i <= n; i++) {
      int next_gcd = __gcd(gcd, a[i]); 
      for (int j = 0; j < (int) listDivisors[a[i]].size(); j++) {
        int divisor = listDivisors[a[i]][j]; 
        if (divisor % next_gcd == 0 && isPrime[divisor / next_gcd] == true && myset.find(cnt[divisor]) != myset.end()) {
          myset.erase(myset.find(cnt[divisor])); 
        } 
        cnt[divisor]++; 
        if (divisor % next_gcd == 0 && isPrime[divisor / next_gcd] == true) {
          myset.insert(cnt[divisor]); 
        }  
      }                 
      if (next_gcd < gcd) {
        cout << i - 1 << ' ';
        myset.clear();
        for (int j = 0; j < (int) listPrimes.size(); j++) {
          if (1LL * next_gcd * listPrimes[j] <= n) {
            myset.insert(cnt[next_gcd * listPrimes[j]]); 
          }
          else {
            break; 
          }
        }
        myset.insert(0);   
        gcd = next_gcd;
      }
      else {
        multiset <int>::iterator it = myset.end();
        it--;    
        int ans = *it;
        if (ans == 0) {
          cout << 0 << ' '; 
        } 
        else {
          cout << ans << ' '; 
        }
      }   
    }
    cout << endl;
  }
  return 0;
}
