#include <functional>
#include <type_traits>
#include <iostream>
int add(int a, int b) { return a + b; }
int main() {
  bool a = std::is_bind_expression<decltype(std::bind(add, 1, 2))>::value;
  bool b = std::is_bind_expression<int>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
