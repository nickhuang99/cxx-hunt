#include <cuchar>
#include <clocale>
#include <climits>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  char buf[MB_LEN_MAX];
  std::mbstate_t st = std::mbstate_t();
  std::size_t n = std::c32rtomb(buf, U'Z', &st);
  std::cout << n << " " << buf[0] << "\n";
  return (n == 1 && buf[0] == 'Z') ? 0 : 1;
}
