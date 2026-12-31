#include <type_traits>
#include <iostream>
int main() {
  using T = std::remove_extent<int[2][3]>::type;
  bool a = std::is_same<T, int[3]>::value;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
