#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<int, int>::value;
  bool b = std::is_same<int, long>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
