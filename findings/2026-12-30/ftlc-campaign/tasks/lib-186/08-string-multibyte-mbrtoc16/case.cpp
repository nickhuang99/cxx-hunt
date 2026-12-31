#include <cuchar>
#include <clocale>
#include <climits>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  char16_t c16 = 0;
  std::mbstate_t st = std::mbstate_t();
  const char* s = "Q";
  std::size_t n = std::mbrtoc16(&c16, s, 1, &st);
  std::cout << (int)c16 << " " << n << "\n";
  return (c16 == u'Q' && n == 1) ? 0 : 1;
}
