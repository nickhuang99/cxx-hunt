#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_signed<int>::value, b = std::is_signed<float>::value, c = std::is_signed<unsigned>::value;
  std::cout << a << b << c << "\n";
  return (a && b && !c) ? 0 : 1;
}
