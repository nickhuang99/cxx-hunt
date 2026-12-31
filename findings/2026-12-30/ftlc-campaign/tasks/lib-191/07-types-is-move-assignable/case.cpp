#include <type_traits>
#include <iostream>
struct A { A& operator=(A&&) = default; };
struct B { B& operator=(const B&) = default; };
int main() {
  std::cout << std::is_move_assignable<A>::value << std::is_move_assignable<B>::value << "\n";
  return std::is_move_assignable<A>::value ? 0 : 1;
}
