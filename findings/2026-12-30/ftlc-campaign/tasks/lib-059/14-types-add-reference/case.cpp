#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::add_lvalue_reference<int>::type, int&>::value;
  bool b = std::is_same<std::add_lvalue_reference<int&>::type, int&>::value;
  bool c = std::is_same<std::add_lvalue_reference<void>::type, void>::value;
  bool d = std::is_same<std::add_rvalue_reference<int>::type, int&&>::value;
  bool e = std::is_same<std::add_rvalue_reference<int&>::type, int&>::value;
  std::cout << a << b << c << d << e << "\n";
  return (a && b && c && d && e) ? 0 : 1;
}
