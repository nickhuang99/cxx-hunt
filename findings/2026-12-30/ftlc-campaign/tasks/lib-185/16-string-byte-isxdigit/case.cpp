#include <cctype>
#include <iostream>
int main() {
  bool a = std::isxdigit('f') != 0;
  bool b = std::isxdigit('G') != 0;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
