#include <utility>
#include <type_traits>
#include <iostream>
struct T { T() {} T(const T&) { std::cout << "copy\n"; } T(T&&) { std::cout << "move\n"; } };
int main() {
  T t;
  T u = std::move_if_noexcept(t);
  (void)u;
  return 0;
}
