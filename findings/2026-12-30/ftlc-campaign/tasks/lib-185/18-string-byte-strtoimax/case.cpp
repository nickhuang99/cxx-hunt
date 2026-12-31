#include <cinttypes>
#include <iostream>
int main() {
  std::intmax_t v = std::strtoimax("9999999999", 0, 10);
  std::cout << v << "\n";
  return v == 9999999999LL ? 0 : 1;
}
