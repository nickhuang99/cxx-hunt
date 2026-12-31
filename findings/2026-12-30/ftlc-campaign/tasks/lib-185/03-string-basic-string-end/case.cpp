#include <string>
#include <iostream>
int main() {
  std::string s("world");
  std::string::const_iterator ce = s.cend();
  std::cout << (ce - s.cbegin()) << " " << (ce == s.end()) << "\n";
  return (ce - s.cbegin() == 5 && ce == s.end()) ? 0 : 1;
}
