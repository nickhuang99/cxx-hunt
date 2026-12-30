#include <type_traits>
#include <iostream>
struct S { S(int) {} };
int main() {
  bool a = std::is_constructible<S, int>::value;
  bool b = std::is_constructible<S, double>::value;
  bool c = std::is_default_constructible<S>::value;
  std::cout << a << b << c << "\n";
  return (a && b && !c) ? 0 : 1;
}
