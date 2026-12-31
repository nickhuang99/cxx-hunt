#include <type_traits>
#include <iostream>
int main() {
  std::cout << std::is_signed<int>::value << std::is_signed<unsigned>::value << "\n";
  return (std::is_signed<int>::value && !std::is_signed<unsigned>::value) ? 0 : 1;
}
