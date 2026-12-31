#include <tuple>
#include <iostream>
int main() {
  auto a = std::make_tuple(1, 2);
  auto b = std::make_tuple(3, 4);
  auto c = std::tuple_cat(a, b);
  std::cout << std::tuple_size<decltype(c)>::value << " " << std::get<3>(c) << "\n";
  return (std::tuple_size<decltype(c)>::value == 4 && std::get<3>(c) == 4) ? 0 : 1;
}
