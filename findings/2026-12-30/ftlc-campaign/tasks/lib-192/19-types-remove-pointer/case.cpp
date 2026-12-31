#include <type_traits>
#include <iostream>
int main() {
  using T = std::remove_pointer<int*>::type;
  bool a = std::is_same<T, int>::value;
  bool b = std::is_same<std::remove_pointer<int* const>::type, int>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
