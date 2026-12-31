#include <type_traits>
#include <iostream>
int main() {
  std::cout << std::is_const<const int>::value << std::is_const<int>::value
            << std::is_const<const int*>::value << "\n";
  return (std::is_const<const int>::value && !std::is_const<const int*>::value) ? 0 : 1;
}
