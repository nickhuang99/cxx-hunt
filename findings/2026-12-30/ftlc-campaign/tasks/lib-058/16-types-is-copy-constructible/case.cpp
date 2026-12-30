#include <type_traits>
#include <iostream>
#include <memory>
struct Cop { Cop(const Cop&) = default; };
struct NCop { NCop(const NCop&) = delete; };
int main() {
  bool a = std::is_copy_constructible<Cop>::value;
  bool b = std::is_copy_constructible<NCop>::value;
  bool c = std::is_copy_constructible<std::unique_ptr<int>>::value;
  std::cout << a << b << c << "\n";
  return (a && !b && !c) ? 0 : 1;
}
