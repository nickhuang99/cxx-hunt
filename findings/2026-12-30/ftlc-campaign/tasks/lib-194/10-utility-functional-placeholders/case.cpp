#include <functional>
#include <iostream>
int sub(int a, int b) { return a - b; }
int main() {
  using namespace std::placeholders;
  auto f = std::bind(sub, _2, _1);
  std::cout << f(3, 10) << "\n";
  return f(3, 10) == 7 ? 0 : 1;
}
