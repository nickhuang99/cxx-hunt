#include <cuchar>
#include <clocale>
#include <climits>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  char buf[MB_LEN_MAX];
  std::mbstate_t st = std::mbstate_t();
  std::size_t n = std::c8rtomb(buf, u8'A', &st);
  std::cout << n << " " << buf[0] << "\n";
  return (n == 1 && buf[0] == 'A') ? 0 : 1;
}
