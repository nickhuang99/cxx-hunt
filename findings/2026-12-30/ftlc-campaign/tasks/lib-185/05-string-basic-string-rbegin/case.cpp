#include <string>
#include <iostream>
int main() {
  std::string s("abc");
  std::string::const_reverse_iterator cr = s.crbegin();
  std::cout << *cr << " " << (s.crbegin() == s.rbegin()) << "\n";
  return (*cr == 'c' && s.crbegin() == s.rbegin()) ? 0 : 1;
}
