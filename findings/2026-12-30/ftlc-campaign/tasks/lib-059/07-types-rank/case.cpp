#include <type_traits>
#include <iostream>
int main() {
  int arr[10][5];
  bool a = std::rank<int>::value == 0;
  bool b = std::rank<int[]>::value == 1;
  bool c = std::rank<decltype(arr)>::value == 2;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
