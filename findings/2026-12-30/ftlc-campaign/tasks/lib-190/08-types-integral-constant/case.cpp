#include <type_traits>
#include <iostream>
int main() {
  using T = std::integral_constant<long, 3L>;
  std::cout << (T::value == 3L) << " " << sizeof(T) << "\n";
  return T::value == 3L ? 0 : 1;
}
