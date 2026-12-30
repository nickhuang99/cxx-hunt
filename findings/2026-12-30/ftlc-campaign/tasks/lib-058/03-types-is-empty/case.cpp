#include <type_traits>
#include <iostream>
struct E {};
struct NE { int x; };
int main() {
  std::cout << std::is_empty<E>::value << std::is_empty<NE>::value << "\n";
  return (std::is_empty<E>::value && !std::is_empty<NE>::value) ? 0 : 1;
}
