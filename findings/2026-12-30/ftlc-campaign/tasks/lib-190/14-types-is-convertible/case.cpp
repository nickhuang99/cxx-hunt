#include <type_traits>
#include <iostream>
int main() {
  std::cout << std::is_convertible<int, double>::value << std::is_convertible<double*, int>::value << "\n";
  return (std::is_convertible<int, double>::value && !std::is_convertible<double*, int>::value) ? 0 : 1;
}
