#include <type_traits>
#include <iostream>
int main() {
  std::cout << std::is_volatile<volatile int>::value << std::is_volatile<int>::value
            << std::is_volatile<volatile int*>::value << "\n";
  return (std::is_volatile<volatile int>::value && !std::is_volatile<volatile int*>::value) ? 0 : 1;
}
