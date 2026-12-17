#include <bits/stdc++.h>
using namespace std;
map <string, int> database;
int n;  
int main () {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    string username;
    cin >> username; 
    if (database.find(username) == database.end()) {
      cout << "OK" << endl; 
      database[username] = 1; 
    }
    else {
      cout << username << database[username] << endl; 
      database[username]++; 
    }
  }
  return 0; 
}
