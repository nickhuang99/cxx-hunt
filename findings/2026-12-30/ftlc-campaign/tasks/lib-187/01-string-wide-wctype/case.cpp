#include <cwctype>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  wctype_t d = std::wctype("digit");
  bool a = std::iswctype(L'7', d) != 0;
  bool b = std::iswctype(L'a', d) != 0;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
