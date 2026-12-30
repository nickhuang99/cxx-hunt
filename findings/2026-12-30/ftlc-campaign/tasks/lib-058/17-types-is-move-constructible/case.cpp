#include <type_traits>
#include <iostream>
#include <memory>
struct Mov { Mov(Mov&&) = default; Mov& operator=(Mov&&) = default; };
int main() {
  bool a = std::is_move_constructible<Mov>::value;
  bool b = std::is_move_constructible<std::unique_ptr<int>>::value;
  bool c = std::is_move_constructible<Mov&>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
