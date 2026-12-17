#include <bits/stdc++.h>
using namespace std;
int n, numQueries; 
vector <int> list_divisors[100005]; 
int number[100005]; 
bool have[100005]; 
const int lim = 100000; 
void process() {
  for (int i = 2; i <= lim; i++) {
    for (int j = i; j <= lim; j += i) {
      list_divisors[j].push_back(i); 
    }
  }
}
int main() {
  process();
  cin >> n >> numQueries; 
  for (int i = 1; i <= n; i++) {
    number[i] = -1;
    have[i] = false;  
  }
  for (int query = 1; query <= numQueries; query++) {
    char type;
    int x; 
    cin >> type >> x;
    if (type == '+') {
      if (have[x] == true) {
        cout << "Already on" << endl;
        continue; 
      }
      int conflict = -1; 
      for (int i = 0; i < (int) list_divisors[x].size(); i++) {
        if (number[list_divisors[x][i]] != -1) {
          conflict = number[list_divisors[x][i]];
          break;
        }    
      } 
      if (conflict != -1) {
        cout << "Conflict with " << conflict << endl;
        continue; 
      }
      cout << "Success" << endl; 
      have[x] = true; 
      for (int i = 0; i < (int) list_divisors[x].size(); i++) {
        number[list_divisors[x][i]] = x; 
      }
    }
    else {
      if (have[x] == false) {
        cout << "Already off" << endl; 
        continue; 
      }
      cout << "Success" << endl;
      for (int i = 0; i < (int) list_divisors[x].size(); i++) {
        number[list_divisors[x][i]] = -1; 
      }
      have[x] = false; 
    }
  }
  return 0; 
}
