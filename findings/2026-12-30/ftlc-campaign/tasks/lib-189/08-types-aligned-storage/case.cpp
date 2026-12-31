#include <type_traits>
#include <iostream>
int main() {
  using Buf = std::aligned_storage<16, 8>::type;
  bool sz = sizeof(Buf) >= 16;
  std::cout << sz << "\n";
  return sz ? 0 : 1;
}
