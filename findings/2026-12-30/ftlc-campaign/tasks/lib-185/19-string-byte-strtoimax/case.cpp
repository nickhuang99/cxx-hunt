#include <cinttypes>
#include <iostream>
int main() {
  const char* xs = "x-100abc";
  char* end = 0;
  std::intmax_t v = std::strtoimax(xs + 1, &end, 10);
  std::cout << v << " " << (end - xs) << "\n";
  return (v == -100 && end - xs == 5) ? 0 : 1;
}
