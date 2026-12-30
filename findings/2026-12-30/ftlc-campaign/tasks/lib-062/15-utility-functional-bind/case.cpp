#include <functional>
#include <iostream>
int add(int a, int b) { return a + b; }
int main() {
  auto b = std::bind(add, std::placeholders::_1, 10);
  auto r = b(5);
  std::cout << r << " " << (std::is_bind_expression<decltype(b)>::value) << "\n";
  return (r == 15) ? 0 : 1;
}
