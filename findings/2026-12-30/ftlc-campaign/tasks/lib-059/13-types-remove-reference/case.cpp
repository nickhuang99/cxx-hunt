#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::remove_reference<int&>::type, int>::value;
  bool b = std::is_same<std::remove_reference<int&&>::type, int>::value;
  bool c = std::is_same<std::remove_reference<int>::type, int>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
