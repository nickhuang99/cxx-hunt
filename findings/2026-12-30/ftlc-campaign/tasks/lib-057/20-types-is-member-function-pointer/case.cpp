#include <type_traits>
#include <iostream>
struct S { int m; void f() {} };
int main() {
  bool a = std::is_member_function_pointer<void (S::*)()>::value;
  bool b = std::is_member_function_pointer<int S::*>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
