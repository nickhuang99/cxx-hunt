#include <tuple>
#include <iostream>
int main() {
  std::tuple<int, char, double> t(1, 'a', 2.5);
  std::cout << std::tuple_size<decltype(t)>::value << "\n";
  return std::tuple_size<decltype(t)>::value == 3 ? 0 : 1;
}
