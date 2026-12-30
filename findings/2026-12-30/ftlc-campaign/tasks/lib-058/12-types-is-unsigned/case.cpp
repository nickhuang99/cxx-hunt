#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_unsigned<unsigned>::value, b = std::is_unsigned<int>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
