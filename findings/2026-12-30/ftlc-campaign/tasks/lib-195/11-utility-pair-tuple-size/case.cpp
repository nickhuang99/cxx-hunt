#include <utility>
#include <tuple>
#include <type_traits>
#include <iostream>
int main() {
  using P = std::pair<char, long>;
  bool a = std::tuple_size<P>::value == 2;
  bool b = std::is_same<std::tuple_element<1, P>::type, long>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
