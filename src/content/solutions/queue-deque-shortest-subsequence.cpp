#include <bits/stdc++.h>
using namespace std;
const char ch[4] = {'A', 'C', 'G', 'T'}; 
string s; 
queue <int> position[4]; 
string ans = ""; 
int main () {
  cin >> s;    
  for (int i = 0; i < (int) s.size(); i++) {
    if (s[i] == 'A') {
      s[i] = '0'; 
    }
    else if (s[i] == 'C') {
      s[i] = '1'; 
    }
    else if (s[i] == 'G') {
      s[i] = '2'; 
    }
    else {
      s[i] = '3'; 
    }
  }
  for (int i = 0; i < (int) s.size(); i++) {
    position[s[i] - '0'].push(i);
  }
  string ans = ""; 
  int curPos = -1; 
  while (position[0].empty() == false && position[1].empty() == false && position[2].empty() == false && position[3].empty() == false) {
    bool check = true; 
    for (int c = 0; c <= 3; c++) {
      while (position[c].empty() == false && position[c].front() <= curPos) {
        position[c].pop(); 
      }
      if (position[c].empty() == true) {
        check = false;
        break; 
      }
    }
    if (check == false) {
      break; 
    }       
    char nextChar = 'A'; 
    int maxPos = position[0].front();
    if (maxPos < position[1].front()) {
      nextChar = 'C';
      maxPos = position[1].front();
    }
    if (maxPos < position[2].front()) {
      nextChar = 'G';
      maxPos = position[2].front();
    }
    if (maxPos < position[3].front()) {
      nextChar = 'T';
      maxPos = position[3].front();
    }
    ans += nextChar; 
    curPos = maxPos; 
  }
  for (int c = 0; c <= 3; c++) {
    if (position[c].empty() == true) {
      ans += ch[c];
      break; 
    }
  }
  cout << ans; 
  return 0;
}
