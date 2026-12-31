#include <type_traits>
#include <iostream>
int main() {
  using T = std::make_unsigned<int>::type;
  bool a = std::is_same<T, unsigned int>::value;
  bool b = std::is_same<std::make_unsigned<long>::type, unsigned long>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
