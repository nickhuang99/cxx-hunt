#include <type_traits>
#include <iostream>
int main() {
  using T = std::common_reference<int&, const int&>::type;
  bool a = std::is_same<T, const int&>::value;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
