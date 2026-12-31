#include <cstdlib>
#include <iostream>
int main() {
  char* end = 0;
  const char* xs = "0xff";
  unsigned long v = std::strtoul(xs, &end, 16);
  std::cout << v << " " << (end - xs) << "\n";
  return (v == 255UL && end - xs == 4) ? 0 : 1;
}
