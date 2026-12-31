#include <type_traits>
#include <iostream>
int main() {
  std::cout << std::is_lvalue_reference<int&>::value << std::is_lvalue_reference<int&&>::value
            << std::is_lvalue_reference<int>::value << "\n";
  return (std::is_lvalue_reference<int&>::value && !std::is_lvalue_reference<int>::value) ? 0 : 1;
}
