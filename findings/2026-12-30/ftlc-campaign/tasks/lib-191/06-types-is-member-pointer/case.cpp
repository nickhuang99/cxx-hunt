#include <type_traits>
#include <iostream>
struct S { int m; void f(); };
int main() {
  std::cout << std::is_member_pointer<decltype(&S::m)>::value
            << std::is_member_pointer<decltype(&S::f)>::value
            << std::is_member_pointer<int*>::value << "\n";
  return (std::is_member_pointer<decltype(&S::m)>::value &&
          std::is_member_pointer<decltype(&S::f)>::value &&
          !std::is_member_pointer<int*>::value) ? 0 : 1;
}
