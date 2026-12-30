#include <type_traits>
#include <iostream>
int f(double) { return 0; }
int main() {
  using R = std::result_of<decltype(&f)(double)>::type;
  bool a = std::is_same<R, int>::value;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
