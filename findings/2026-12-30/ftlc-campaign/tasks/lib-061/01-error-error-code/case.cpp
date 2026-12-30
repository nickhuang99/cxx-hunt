#include <system_error>
#include <iostream>
int main() {
  std::error_code ec(5, std::generic_category());
  std::cout << ec.value() << " " << (bool)ec << " " << ec.message().size() << "\n";
  ec.clear();
  std::cout << ec.value() << " " << (bool)ec << "\n";
  return ec.value() == 0 ? 0 : 1;
}
