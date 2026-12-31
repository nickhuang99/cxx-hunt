#include <type_traits>
#include <iostream>
int main() {
  using R = std::add_lvalue_reference<int>::type;
  bool a = std::is_same<R, int&>::value;
  using S = std::add_rvalue_reference<int>::type;
  bool b = std::is_same<S, int&&>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
