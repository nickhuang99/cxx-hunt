#include <type_traits>
#include <iostream>
struct A { A() {} A(A&&) {} };
struct B { B() {} B(const B&) {} };
int main() {
  std::cout << std::is_move_constructible<A>::value << std::is_move_constructible<B>::value << "\n";
  return std::is_move_constructible<A>::value ? 0 : 1;
}
