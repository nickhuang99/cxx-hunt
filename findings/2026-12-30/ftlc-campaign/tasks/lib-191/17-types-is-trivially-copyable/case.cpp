#include <type_traits>
#include <iostream>
struct A { int x; };
struct B { virtual void f() {} };
int main() {
  std::cout << std::is_trivially_copyable<A>::value << std::is_trivially_copyable<B>::value << "\n";
  return (std::is_trivially_copyable<A>::value && !std::is_trivially_copyable<B>::value) ? 0 : 1;
}
