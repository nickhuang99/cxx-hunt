#include <type_traits>
#include <iostream>
struct SL { int a; int b; };
struct NSL { int a; private: int b; public: int c; };
int main() {
  std::cout << std::is_standard_layout<SL>::value << std::is_standard_layout<NSL>::value << "\n";
  return (std::is_standard_layout<SL>::value && !std::is_standard_layout<NSL>::value) ? 0 : 1;
}
