#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::add_cv<int>::type, const volatile int>::value;
  bool b = std::is_same<std::add_const<int>::type, const int>::value;
  bool c = std::is_same<std::add_volatile<int>::type, volatile int>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
