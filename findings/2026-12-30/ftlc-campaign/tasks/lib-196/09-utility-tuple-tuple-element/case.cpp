#include <tuple>
#include <type_traits>
#include <iostream>
int main() {
  using T = std::tuple_element<1, std::tuple<int, double, char>>::type;
  bool a = std::is_same<T, double>::value;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
