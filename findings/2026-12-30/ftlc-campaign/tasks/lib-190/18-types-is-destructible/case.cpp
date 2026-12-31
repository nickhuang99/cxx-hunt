#include <type_traits>
#include <iostream>
struct A { ~A() {} };
struct B { ~B() = delete; };
int main() {
  std::cout << std::is_destructible<A>::value << std::is_destructible<B>::value << "\n";
  return (std::is_destructible<A>::value && !std::is_destructible<B>::value) ? 0 : 1;
}
