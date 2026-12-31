#include <type_traits>
#include <iostream>
int main() {
  constexpr bool t = std::integral_constant<bool, true>::value;
  constexpr bool f = std::integral_constant<bool, false>::value;
  std::cout << t << f << "\n";
  return (t && !f) ? 0 : 1;
}
