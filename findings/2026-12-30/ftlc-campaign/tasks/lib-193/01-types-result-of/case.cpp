#include <type_traits>
#include <iostream>
struct F { int operator()(int x) const { return x; } };
int main() {
  using R = std::result_of<F(int)>::type;
  bool a = std::is_same<R, int>::value;
  bool b = std::is_same<std::result_of<F&(int)>::type, int>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
