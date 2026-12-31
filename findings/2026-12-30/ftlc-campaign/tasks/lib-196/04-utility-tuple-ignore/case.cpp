#include <tuple>
#include <iostream>
int main() {
  int a = 0; double b = 0;
  std::tie(a, b) = std::make_tuple(7, 8.5);
  std::tie(std::ignore, std::ignore) = std::make_tuple(1, 2);
  std::cout << a << " " << b << "\n";
  return (a == 7 && b == 8.5) ? 0 : 1;
}
