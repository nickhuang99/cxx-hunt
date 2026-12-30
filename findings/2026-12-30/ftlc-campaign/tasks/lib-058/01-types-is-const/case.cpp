#include <type_traits>
#include <iostream>
int main() {
  static_assert(std::is_const<const int>::value, "c");
  static_assert(!std::is_const<int>::value, "nc");
  std::cout << std::is_const<const int>::value << std::is_const<int>::value << "\n";
  return 0;
}
