#include <type_traits>
#include <iostream>
struct D { D() = default; };
struct ND { explicit ND(int) {} };
int main() {
  std::cout << std::is_default_constructible<D>::value << std::is_default_constructible<ND>::value << "\n";
  return (std::is_default_constructible<D>::value && !std::is_default_constructible<ND>::value) ? 0 : 1;
}
