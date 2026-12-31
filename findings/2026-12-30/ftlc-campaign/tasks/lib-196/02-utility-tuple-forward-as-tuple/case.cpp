#include <tuple>
#include <iostream>
int main() {
  int x = 1;
  double y = 2.0;
  auto t = std::forward_as_tuple(x, y);
  std::get<0>(t) = 9;
  std::cout << x << " " << std::get<1>(t) << "\n";
  return (x == 9 && std::get<1>(t) == 2.0) ? 0 : 1;
}
