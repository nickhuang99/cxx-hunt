#include <system_error>
#include <iostream>
int main() {
  std::error_code ec = std::make_error_code(std::errc::invalid_argument);
  std::error_condition c = ec.default_error_condition();
  std::cout << ec.value() << " " << (ec == c) << "\n";
  return (ec == c) ? 0 : 1;
}
