#include <type_traits>
#include <iostream>
int main() {
  std::cout << std::rank<int>::value << " " << std::rank<int[]>::value << " "
            << std::rank<int[2][3]>::value << "\n";
  return (std::rank<int[2][3]>::value == 2 && std::rank<int[]>::value == 1) ? 0 : 1;
}
