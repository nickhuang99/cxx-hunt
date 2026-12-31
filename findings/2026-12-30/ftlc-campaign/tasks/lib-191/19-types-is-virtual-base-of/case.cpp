#include <type_traits>
#include <iostream>
struct V { };
struct A : virtual V { };
struct B : A { };
int main() {
  bool x = std::is_virtual_base_of<A, A>::value;
  std::cout << x << "\n";
  return x ? 0 : 1;
}
