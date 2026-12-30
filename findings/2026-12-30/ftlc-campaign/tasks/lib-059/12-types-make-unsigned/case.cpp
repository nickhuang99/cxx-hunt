#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::make_unsigned<int>::type, unsigned int>::value;
  bool b = std::is_same<std::make_unsigned<unsigned>::type, unsigned>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
