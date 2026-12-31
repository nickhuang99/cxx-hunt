#include <type_traits>
#include <iostream>
struct S { void f(int); static void g(int); };
int main() {
  std::cout << std::is_member_function_pointer<decltype(&S::f)>::value
            << std::is_member_function_pointer<decltype(&S::g)>::value << "\n";
  return (std::is_member_function_pointer<decltype(&S::f)>::value &&
          !std::is_member_function_pointer<decltype(&S::g)>::value) ? 0 : 1;
}
