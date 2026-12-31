#include <functional>
#include <iostream>
int add(int a, int b) { return a + b; }
int main() {
  auto f = std::bind(add, std::placeholders::_1, 10);
  std::cout << f(5) << "\n";
  return f(5) == 15 ? 0 : 1;
}
