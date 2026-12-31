#include <type_traits>
#include <iostream>
int main() {
  using T = std::common_type<int, long>::type;
  bool a = std::is_same<T, long>::value;
  bool b = std::is_same<std::common_type<int, double>::type, double>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
