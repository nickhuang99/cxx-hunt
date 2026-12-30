#include <type_traits>
#include <iostream>
struct TC { int x; };
struct NTC { virtual void f() {} };
int main() {
  std::cout << std::is_trivially_copyable<TC>::value << std::is_trivially_copyable<NTC>::value << "\n";
  return (std::is_trivially_copyable<TC>::value && !std::is_trivially_copyable<NTC>::value) ? 0 : 1;
}
