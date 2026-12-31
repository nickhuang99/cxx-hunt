#include <cwchar>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  std::mbstate_t st = std::mbstate_t();
  wchar_t wc = 0;
  const char* s = "A";
  std::size_t n = std::mbrtowc(&wc, s, 1, &st);
  std::cout << (int)wc << " " << n << "\n";
  return (wc == L'A' && n == 1) ? 0 : 1;
}
