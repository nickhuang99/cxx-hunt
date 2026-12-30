#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_lvalue_reference<int&>::value;
  bool b = std::is_lvalue_reference<int&&>::value;
  bool c = std::is_lvalue_reference<int>::value;
  std::cout << a << b << c << "\n";
  return (a && !b && !c) ? 0 : 1;
}
