#include <type_traits>
#include <iostream>
struct F { int operator()(int x) const { return x; } };
int main() {
  bool a = std::is_invocable<F, int>::value;
  bool b = std::is_invocable<F, int*>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
