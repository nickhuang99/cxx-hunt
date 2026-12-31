#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_implicit_lifetime<int>::value;
  bool b = std::is_implicit_lifetime<int>::value;
  std::cout << a << b << "\n";
  return a ? 0 : 1;
}
