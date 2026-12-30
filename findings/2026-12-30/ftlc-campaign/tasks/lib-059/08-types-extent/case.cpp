#include <type_traits>
#include <iostream>
int main() {
  bool a = std::extent<int>::value == 0;
  bool b = std::extent<int[7]>::value == 7;
  bool c = std::extent<int[][4], 1>::value == 4;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
