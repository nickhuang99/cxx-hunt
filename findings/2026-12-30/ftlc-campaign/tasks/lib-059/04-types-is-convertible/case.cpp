#include <type_traits>
#include <iostream>
struct B {}; struct D : B {}; struct X {};
int main() {
  bool a = std::is_convertible<D*, B*>::value;
  bool b = std::is_convertible<B*, D*>::value;
  bool c = std::is_convertible<int, double>::value;
  bool d = std::is_convertible<X, int>::value;
  std::cout << a << b << c << d << "\n";
  return (a && !b && c && !d) ? 0 : 1;
}
