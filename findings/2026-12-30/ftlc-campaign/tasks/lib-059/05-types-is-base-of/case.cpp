#include <type_traits>
#include <iostream>
struct B {}; struct D : B {}; struct X {};
int main() {
  bool a = std::is_base_of<B, D>::value;
  bool b = std::is_base_of<D, B>::value;
  bool c = std::is_base_of<B, X>::value;
  std::cout << a << b << c << "\n";
  return (a && !b && !c) ? 0 : 1;
}
