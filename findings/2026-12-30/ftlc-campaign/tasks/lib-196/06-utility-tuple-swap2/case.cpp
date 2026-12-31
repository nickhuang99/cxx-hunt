#include <tuple>
#include <iostream>
int main() {
  std::tuple<int, int> a(1, 2), b(3, 4);
  a.swap(b);
  std::cout << std::get<0>(a) << std::get<0>(b) << "\n";
  return (std::get<0>(a) == 3 && std::get<0>(b) == 1) ? 0 : 1;
}
