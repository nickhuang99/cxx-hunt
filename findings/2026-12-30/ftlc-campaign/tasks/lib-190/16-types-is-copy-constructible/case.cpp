#include <type_traits>
#include <iostream>
struct A { A() {} A(const A&) {} };
struct B { B() {} B(const B&) = delete; };
int main() {
  std::cout << std::is_copy_constructible<A>::value << std::is_copy_constructible<B>::value << "\n";
  return (std::is_copy_constructible<A>::value && !std::is_copy_constructible<B>::value) ? 0 : 1;
}
