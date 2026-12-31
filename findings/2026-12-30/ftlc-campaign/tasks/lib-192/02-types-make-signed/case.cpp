#include <type_traits>
#include <iostream>
int main() {
  using T = std::make_signed<unsigned>::type;
  bool a = std::is_same<T, int>::value;
  bool b = std::is_same<std::make_signed<unsigned long>::type, long>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
