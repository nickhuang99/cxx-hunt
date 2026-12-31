#include <type_traits>
#include <iostream>
struct A { int x; };
struct B { B(B&&) {} };
int main() {
  std::cout << std::is_trivial<A>::value << std::is_trivial<B>::value << "\n";
  return (std::is_trivial<A>::value && !std::is_trivial<B>::value) ? 0 : 1;
}
