#include <type_traits>
#include <iostream>
int main() {
  static_assert(std::is_volatile<volatile int>::value, "v");
  static_assert(!std::is_volatile<int>::value, "nv");
  std::cout << std::is_volatile<volatile int>::value << std::is_volatile<int>::value << "\n";
  return 0;
}
