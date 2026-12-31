#include <string>
#include <iostream>
int main() {
  std::string s("abc");
  std::string::iterator it = s.begin();
  *it = 'X';
  std::cout << s << " " << (s.begin() == s.end() - 3) << "\n";
  return (s == "Xbc" && s.begin() == s.end() - 3) ? 0 : 1;
}
