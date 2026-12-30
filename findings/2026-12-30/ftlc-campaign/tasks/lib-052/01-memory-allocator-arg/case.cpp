#include <memory>
#include <tuple>
#include <iostream>
int main() {
  std::allocator<int> a;
  std::tuple<int> t(std::allocator_arg, a, 7);
  std::tuple<int> t2 = std::make_tuple(8);
  std::cout << std::get<0>(t) << std::get<0>(t2) << "\n";
  return (std::get<0>(t) == 7 && std::get<0>(t2) == 8) ? 0 : 1;
}
