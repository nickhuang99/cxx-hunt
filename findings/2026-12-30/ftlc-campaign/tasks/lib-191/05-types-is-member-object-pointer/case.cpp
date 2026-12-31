#include <type_traits>
#include <iostream>
struct S { int m; };
int main() {
  std::cout << std::is_member_object_pointer<decltype(&S::m)>::value
            << std::is_member_object_pointer<int*>::value << "\n";
  return (std::is_member_object_pointer<decltype(&S::m)>::value &&
          !std::is_member_object_pointer<int*>::value) ? 0 : 1;
}
