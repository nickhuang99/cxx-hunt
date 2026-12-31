#include <cstdlib>
#include <iostream>
int main() {
  char* end = 0;
  const char* xs = "  0x2Arest";
  long v = std::strtol(xs, &end, 0);
  std::cout << v << " " << (end - xs) << "\n";
  return (v == 42 && end - xs == 6) ? 0 : 1;
}
