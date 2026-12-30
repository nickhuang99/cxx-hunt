#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<int, int>::value;
  bool b = std::is_same<int, const int>::value;
  bool c = std::is_same<int&, int>::value;
  std::cout << a << b << c << "\n";
  return (a && !b && !c) ? 0 : 1;
}
