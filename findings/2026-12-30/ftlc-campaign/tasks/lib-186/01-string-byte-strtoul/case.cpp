#include <cstdlib>
#include <iostream>
int main() {
  char* end = 0;
  const char* xs = "4294967295!";
  unsigned long v = std::strtoul(xs, &end, 10);
  std::cout << v << " " << (end - xs) << "\n";
  return (v == 4294967295UL && end - xs == 10) ? 0 : 1;
}
