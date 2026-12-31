#include <functional>
#include <iostream>
int main() {
  bool a = std::is_placeholder<decltype(std::placeholders::_2)>::value == 2;
  bool b = std::is_placeholder<decltype(std::placeholders::_3)>::value == 3;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
