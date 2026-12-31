#include <type_traits>
#include <iostream>
struct A { virtual void f() = 0; virtual ~A() {} };
struct B { void f() {} };
int main() {
  std::cout << std::is_abstract<A>::value << std::is_abstract<B>::value << "\n";
  return (std::is_abstract<A>::value && !std::is_abstract<B>::value) ? 0 : 1;
}
