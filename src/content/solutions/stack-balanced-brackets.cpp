#include <iostream>
#include <stack> 
#include <string>
int main() {
  int numTest;
  std::cin >> numTest;
  for (int testCase = 1; testCase <= numTest; testCase++) {
    std::string bracket; 
    std::cin >> bracket; 
    std::stack <char> mystack; 
    bool ans = true; 
    for (int i = 0; i < (int) bracket.size(); i++) {
      if (bracket[i] == '(' || bracket[i] == '{' || bracket[i] == '[') {
        mystack.push(bracket[i]); 
      }
      else if (bracket[i] == ')') {
        if (mystack.empty() == false && mystack.top() == '(') {
          mystack.pop(); 
        }
        else {
          ans = false;
          break;
        }
      }
      else if (bracket[i] == ']') {
        if (mystack.empty() == false && mystack.top() == '[') {
          mystack.pop(); 
        }
        else {
          ans = false;
          break;
        }
      }
      else if (bracket[i] == '}') {
        if (mystack.empty() == false && mystack.top() == '{') {
          mystack.pop(); 
        }
        else {
          ans = false;
          break;
        }
      }
    }
    std::cout << (mystack.empty() == false || ans == false ? "NO" : "YES") << std::endl;
  } 
  return 0; 
}
