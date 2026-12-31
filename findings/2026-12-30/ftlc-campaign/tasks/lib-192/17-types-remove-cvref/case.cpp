#include <type_traits>
#include <iostream>
int main() {
  using T = std::remove_cvref<const int&>::type;
  bool a = std::is_same<T, int>::value;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
