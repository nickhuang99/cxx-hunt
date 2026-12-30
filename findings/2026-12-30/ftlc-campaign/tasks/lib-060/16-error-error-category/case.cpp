#include <system_error>
#include <iostream>
int main() {
  const std::error_category& c = std::generic_category();
  bool a = c.name() != nullptr;
  bool eq = (c == std::generic_category());
  bool ne = (c != std::system_category());
  std::cout << a << eq << ne << "\n";
  return (a && eq && ne) ? 0 : 1;
}
