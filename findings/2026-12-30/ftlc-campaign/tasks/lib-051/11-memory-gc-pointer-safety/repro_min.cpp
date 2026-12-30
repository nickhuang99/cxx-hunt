#include <memory>
#include <iostream>
int main() {
  static_assert(std::pointer_safety::relaxed != std::pointer_safety::preferred, "enum");
  static_assert(std::pointer_safety::preferred != std::pointer_safety::strict, "enum2");
  std::cout << "enum-ok\n";
  return 0;
}
