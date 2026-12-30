#include <utility>
#include <iostream>
int main() {
  std::pair<int, long> p(1, 2L);
  bool a = std::tuple_size<decltype(p)>::value == 2;
  bool b = std::is_same<std::tuple_element<0, decltype(p)>::type, int>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
