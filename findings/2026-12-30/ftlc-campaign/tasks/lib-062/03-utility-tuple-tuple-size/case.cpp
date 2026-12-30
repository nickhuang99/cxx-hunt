#include <tuple>
#include <iostream>
int main() {
  std::tuple<int, char> t(1, 'x');
  bool a = std::tuple_size<decltype(t)>::value == 2;
  bool b = std::is_same<std::tuple_element<1, decltype(t)>::type, char>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
