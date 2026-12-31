#include <type_traits>
#include <iostream>
struct A { A& operator=(const A&) = default; };
struct B { B& operator=(const B&) = delete; };
int main() {
  std::cout << std::is_copy_assignable<A>::value << std::is_copy_assignable<B>::value << "\n";
  return (std::is_copy_assignable<A>::value && !std::is_copy_assignable<B>::value) ? 0 : 1;
}
