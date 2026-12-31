#include <cwctype>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  bool a = std::iswblank(L' ') != 0;
  bool b = std::iswblank(L'\t') != 0;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
