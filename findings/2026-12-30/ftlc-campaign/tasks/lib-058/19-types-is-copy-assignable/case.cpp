#include <type_traits>
#include <iostream>
struct S { S& operator=(const S&) = default; };
int main() {
  bool a = std::is_copy_assignable<S>::value;
  bool b = std::is_copy_assignable<const S>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
