#include <memory>
#include <tuple>
#include <iostream>
int main() {
  using T = std::allocator_arg_t;
  std::allocator<int> a;
  std::tuple<int, double> t(std::allocator_arg, a, 5, 2.5);
  static_assert(std::is_same<T, std::allocator_arg_t>::value, "tag");
  std::cout << std::get<0>(t) << " " << std::get<1>(t) << "\n";
  return (std::get<0>(t) == 5) ? 0 : 1;
}
