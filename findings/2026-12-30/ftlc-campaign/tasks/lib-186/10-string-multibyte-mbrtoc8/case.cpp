#include <cuchar>
#include <clocale>
#include <climits>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  char8_t c8 = 0;
  std::mbstate_t st = std::mbstate_t();
  const char* s = "S";
  std::size_t n = std::mbrtoc8(&c8, s, 1, &st);
  std::cout << (int)c8 << " " << n << "\n";
  return (c8 == u8'S' && n == 1) ? 0 : 1;
}
