#include <tuple>
#include <string>
#include <iostream>
int main() {
  using T = std::tuple<int, std::string>;
  std::tuple_element<0, T>::type a = 1;
  std::tuple_element<1, T>::type b = "x";
  static_assert(std::is_same<std::tuple_element<0, T>::type, int>::value, "e0");
  std::cout << a << b << "\n";
  return 0;
}
