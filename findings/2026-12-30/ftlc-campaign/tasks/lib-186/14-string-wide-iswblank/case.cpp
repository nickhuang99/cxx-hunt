#include <cwctype>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  bool a = std::iswblank(L'x') != 0;
  bool b = std::iswblank(L'\n') != 0;
  std::cout << a << b << "\n";
  return (!a && !b) ? 0 : 1;
}
