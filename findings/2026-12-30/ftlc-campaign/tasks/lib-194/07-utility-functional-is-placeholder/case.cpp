#include <functional>
#include <iostream>
int main() {
  bool a = std::is_placeholder<decltype(std::placeholders::_1)>::value == 1;
  bool b = std::is_placeholder<int>::value == 0;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
