#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::remove_extent<int[5]>::type, int>::value;
  bool b = std::is_same<std::remove_extent<int[5][3]>::type, int[3]>::value;
  bool c = std::is_same<std::remove_extent<int>::type, int>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
