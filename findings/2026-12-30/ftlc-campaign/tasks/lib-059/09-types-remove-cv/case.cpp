#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::remove_cv<const volatile int>::type, int>::value;
  bool b = std::is_same<std::remove_cv<int>::type, int>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
