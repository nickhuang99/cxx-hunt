#include <functional>
#include <iostream>
int add3(int a, int b, int c) { return a * 100 + b * 10 + c; }
int main() {
  using namespace std::placeholders;
  auto f = std::bind(add3, _1, 2, _2);
  std::cout << f(1, 3) << "\n";
  return f(1, 3) == 123 ? 0 : 1;
}
