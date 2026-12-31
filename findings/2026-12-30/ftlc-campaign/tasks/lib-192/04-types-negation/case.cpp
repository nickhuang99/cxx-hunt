#include <type_traits>
#include <iostream>
int main() {
  bool a = std::negation<std::is_integral<int>>::value == false;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
