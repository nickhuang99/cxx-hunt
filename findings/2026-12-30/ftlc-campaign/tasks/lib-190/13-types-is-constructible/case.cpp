#include <type_traits>
#include <iostream>
struct S { S(int) {} };
int main() {
  std::cout << std::is_constructible<S, int>::value << std::is_constructible<S, double*>::value << "\n";
  return (std::is_constructible<S, int>::value && !std::is_constructible<S, double*>::value) ? 0 : 1;
}
