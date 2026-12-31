#include <type_traits>
#include <iostream>
int main() {
  int a[3][4];
  (void)a;
  std::cout << std::extent<int[3][4]>::value << " " << std::extent<int[3][4], 1>::value << " "
            << std::extent<int, 0>::value << "\n";
  return (std::extent<int[3][4]>::value == 3 && std::extent<int[3][4], 1>::value == 4 &&
          std::extent<int>::value == 0) ? 0 : 1;
}
