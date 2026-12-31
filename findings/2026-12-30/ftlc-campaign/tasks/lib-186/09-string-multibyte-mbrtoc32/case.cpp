#include <cuchar>
#include <clocale>
#include <climits>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  char32_t c32 = 0;
  std::mbstate_t st = std::mbstate_t();
  const char* s = "R";
  std::size_t n = std::mbrtoc32(&c32, s, 1, &st);
  std::cout << (int)c32 << " " << n << "\n";
  return (c32 == U'R' && n == 1) ? 0 : 1;
}
