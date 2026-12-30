#include <type_traits>
#include <iostream>
struct S { int m; void f(); };
int main() {
  bool a = std::is_member_pointer<int S::*>::value;
  bool b = std::is_member_pointer<void (S::*)()>::value;
  bool c = std::is_member_pointer<int*>::value;
  std::cout << a << b << c << "\n";
  return (a && b && !c) ? 0 : 1;
}
