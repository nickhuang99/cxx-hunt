#include <type_traits>
#include <iostream>
struct L { constexpr L() : x(1) {} int x; };
struct NL { NL() {} int x; };
int main() {
  std::cout << std::is_literal_type<L>::value << std::is_literal_type<NL>::value << "\n";
  return (std::is_literal_type<L>::value && !std::is_literal_type<NL>::value) ? 0 : 1;
}
