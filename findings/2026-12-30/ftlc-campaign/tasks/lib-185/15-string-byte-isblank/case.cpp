#include <cctype>
#include <iostream>
int main() {
  bool a = std::isblank(' ') != 0;
  bool b = std::isblank('\t') != 0;
  bool c = std::isblank('x') != 0;
  std::cout << a << b << c << "\n";
  return (a && b && !c) ? 0 : 1;
}
