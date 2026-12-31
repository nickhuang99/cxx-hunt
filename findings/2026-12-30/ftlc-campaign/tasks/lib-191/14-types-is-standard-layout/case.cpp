#include <type_traits>
#include <iostream>
struct S { int a; char b; };
struct T : S { };
int main() {
  std::cout << std::is_standard_layout<S>::value << std::is_standard_layout<T>::value << "\n";
  return (std::is_standard_layout<S>::value && !std::is_standard_layout<T>::value) ? 0 : 1;
}
