#include <type_traits>
#include <iostream>
struct A { A() {} };
struct B { B(int) {} };
int main() {
  std::cout << std::is_default_constructible<A>::value << std::is_default_constructible<B>::value << "\n";
  return (std::is_default_constructible<A>::value && !std::is_default_constructible<B>::value) ? 0 : 1;
}
