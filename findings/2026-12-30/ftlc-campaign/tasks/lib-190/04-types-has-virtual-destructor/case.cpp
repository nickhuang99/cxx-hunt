#include <type_traits>
#include <iostream>
struct A { virtual ~A() {} };
struct B { ~B() {} };
int main() {
  std::cout << std::has_virtual_destructor<A>::value << std::has_virtual_destructor<B>::value << "\n";
  return (std::has_virtual_destructor<A>::value && !std::has_virtual_destructor<B>::value) ? 0 : 1;
}
