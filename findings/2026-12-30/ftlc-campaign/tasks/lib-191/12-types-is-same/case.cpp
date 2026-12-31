#include <type_traits>
#include <iostream>
int main() {
  std::cout << std::is_same<int, int>::value << std::is_same<int, long>::value
            << std::is_same<const int, int>::value << "\n";
  return (std::is_same<int, int>::value && !std::is_same<int, long>::value) ? 0 : 1;
}
