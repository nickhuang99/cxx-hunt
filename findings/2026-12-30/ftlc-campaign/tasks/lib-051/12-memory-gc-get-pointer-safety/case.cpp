#include <memory>
#include <iostream>
int main() {
  std::pointer_safety ps = std::get_pointer_safety();
  std::cout << (ps == std::pointer_safety::relaxed) << "\n";
  return 0;
}
