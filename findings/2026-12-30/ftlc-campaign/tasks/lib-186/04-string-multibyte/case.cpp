#include <cwchar>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  std::mbstate_t st = std::mbstate_t();
  const char* s = "hi";
  std::size_t n = std::mbrlen(s, 2, &st);
  std::size_t m = std::mbrlen(s + 1, 1, &st);
  std::cout << n << " " << m << "\n";
  return (n == 1 && m == 1) ? 0 : 1;
}
