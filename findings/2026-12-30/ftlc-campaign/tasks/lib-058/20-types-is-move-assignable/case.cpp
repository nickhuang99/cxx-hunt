#include <type_traits>
#include <iostream>
struct S { S& operator=(S&&) = default; S& operator=(const S&) = delete; };
struct T { T& operator=(const T&) = default; };
int main() {
  bool a = std::is_move_assignable<S>::value;
  bool b = std::is_move_assignable<T>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
