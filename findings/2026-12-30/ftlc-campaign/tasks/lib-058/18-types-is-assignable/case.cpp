#include <type_traits>
#include <iostream>
struct S { S& operator=(int) { return *this; } };
int main() {
  bool a = std::is_assignable<S&, int>::value;
  bool b = std::is_assignable<int&, int>::value;
  bool c = std::is_assignable<const int&, int>::value;
  std::cout << a << b << c << "\n";
  return (a && b && !c) ? 0 : 1;
}
