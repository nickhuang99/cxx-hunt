#include <type_traits>
#include <iostream>
int main() {
  using A = std::conditional<true, int, double>::type;
  using B = std::conditional<false, int, double>::type;
  bool a = std::is_same<A, int>::value && std::is_same<B, double>::value;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
