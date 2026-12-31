#include <type_traits>
#include <iostream>
int main() {
  using A = std::add_cv<const int>::type;
  bool a = std::is_same<A, const volatile int>::value;
  using B = std::add_const<int>::type;
  bool b = std::is_same<B, const int>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
