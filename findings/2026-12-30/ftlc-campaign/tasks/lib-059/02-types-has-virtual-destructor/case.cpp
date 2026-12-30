#include <type_traits>
#include <iostream>
struct V { virtual ~V() {} };
struct NV { ~NV() {} };
int main() {
  bool a = std::has_virtual_destructor<V>::value;
  bool b = std::has_virtual_destructor<NV>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
