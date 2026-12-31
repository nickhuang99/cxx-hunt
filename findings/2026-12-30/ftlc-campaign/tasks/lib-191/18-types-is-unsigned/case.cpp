#include <type_traits>
#include <iostream>
int main() {
  std::cout << std::is_unsigned<unsigned>::value << std::is_unsigned<int>::value << "\n";
  return (std::is_unsigned<unsigned>::value && !std::is_unsigned<int>::value) ? 0 : 1;
}
