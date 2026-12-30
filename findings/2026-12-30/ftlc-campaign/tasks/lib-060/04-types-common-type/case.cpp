#include <type_traits>
#include <iostream>
int main() {
  using C = std::common_type<int, double>::type;
  using D = std::common_type<int, long, char>::type;
  bool a = std::is_same<C, double>::value;
  bool b = std::is_same<D, long>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
