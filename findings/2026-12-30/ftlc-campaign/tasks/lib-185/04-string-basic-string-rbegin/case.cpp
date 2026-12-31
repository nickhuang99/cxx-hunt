#include <string>
#include <iostream>
int main() {
  std::string s("abc");
  std::string::reverse_iterator r = s.rbegin();
  std::cout << *r << " " << (r + 2 == s.rend() - 1 ? *r : '?') << "\n";
  return (*r == 'c') ? 0 : 1;
}
