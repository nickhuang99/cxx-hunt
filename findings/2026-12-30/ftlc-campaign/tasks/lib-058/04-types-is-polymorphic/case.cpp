#include <type_traits>
#include <iostream>
struct P { virtual void f() {} };
struct NP { void f() {} };
int main() {
  std::cout << std::is_polymorphic<P>::value << std::is_polymorphic<NP>::value << "\n";
  return (std::is_polymorphic<P>::value && !std::is_polymorphic<NP>::value) ? 0 : 1;
}
