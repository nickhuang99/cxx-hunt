#include <utility>
#include <tuple>
#include <iostream>
int main() {
  std::cout << std::tuple_size<std::pair<int, double>>::value << "\n";
  return std::tuple_size<std::pair<int, double>>::value == 2 ? 0 : 1;
}
