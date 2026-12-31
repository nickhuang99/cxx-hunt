#include <type_traits>
#include <iostream>
int main() {
  using U = std::aligned_union<8, int, double>::type;
  bool a = alignof(U) >= 8;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
