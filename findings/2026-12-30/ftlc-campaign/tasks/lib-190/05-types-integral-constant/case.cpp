#include <type_traits>
#include <iostream>
int main() {
  using T = std::integral_constant<int, 5>;
  T c = T();
  std::cout << T::value << " " << (c == 5) << " " << T::value_type(0) << "\n";
  return (T::value == 5 && T::value_type(0) == 0) ? 0 : 1;
}
