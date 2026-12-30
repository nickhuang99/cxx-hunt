#include <type_traits>
#include <iostream>
struct D { ~D() = default; };
struct ND { ~ND() = delete; };
int main() {
  bool a = std::is_destructible<D>::value;
  bool b = std::is_destructible<ND>::value;
  bool c = std::is_destructible<int&>::value;
  bool d = std::is_destructible<D&>::value;
  std::cout << a << b << c << d << "\n";
  return (a && !b && c && d) ? 0 : 1;
}
