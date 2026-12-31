#include <cstddef>
#include <iostream>
int main() {
  std::byte b{0x2A};
  unsigned v = std::to_integer<unsigned>(b);
  std::cout << v << "\n";
  return v == 42u ? 0 : 1;
}
