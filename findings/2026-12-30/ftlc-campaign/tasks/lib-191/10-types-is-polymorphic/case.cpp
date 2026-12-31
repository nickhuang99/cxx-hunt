#include <type_traits>
#include <iostream>
struct A { virtual void f() {} };
struct B { void f() {} };
int main() {
  std::cout << std::is_polymorphic<A>::value << std::is_polymorphic<B>::value << "\n";
  return (std::is_polymorphic<A>::value && !std::is_polymorphic<B>::value) ? 0 : 1;
}
