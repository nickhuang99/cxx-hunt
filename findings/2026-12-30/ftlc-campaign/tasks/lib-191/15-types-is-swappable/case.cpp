#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_swappable<int>::value;
  bool b = std::is_swappable<int>::value;
  std::cout << a << b << "\n";
  return a ? 0 : 1;
}
