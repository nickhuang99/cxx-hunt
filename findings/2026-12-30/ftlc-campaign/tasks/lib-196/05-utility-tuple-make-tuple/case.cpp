#include <tuple>
#include <iostream>
int main() {
  auto t = std::make_tuple(4, 'z', std::string("q"));
  std::cout << std::get<0>(t) << std::get<1>(t) << std::get<2>(t) << "\n";
  return (std::get<0>(t) == 4 && std::get<2>(t) == "q") ? 0 : 1;
}
