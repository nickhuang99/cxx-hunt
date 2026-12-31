#include <utility>
#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::tuple_element<0, std::pair<int, double>>::type, int>::value;
  bool b = std::tuple_size<std::pair<int, double>>::value == 2;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
