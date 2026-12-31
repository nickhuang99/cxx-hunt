#include <string>
#include <iostream>
int main() {
  std::string s("xy");
  std::cout << (s.crend() - s.crbegin()) << " " << (s.rend() == s.crend()) << "\n";
  return (s.crend() - s.crbegin() == 2 && s.rend() == s.crend()) ? 0 : 1;
}
