#include <type_traits>
#include <iostream>
int main() {
  std::cout << std::is_assignable<int&, int>::value << std::is_assignable<const int&, int>::value
            << std::is_assignable<int&, void*>::value << "\n";
  return (std::is_assignable<int&, int>::value && !std::is_assignable<const int&, int>::value) ? 0 : 1;
}
