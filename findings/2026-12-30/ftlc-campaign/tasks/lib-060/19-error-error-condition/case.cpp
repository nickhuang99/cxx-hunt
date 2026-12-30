#include <system_error>
#include <iostream>
int main() {
  std::error_condition c = std::make_error_condition(std::errc::timed_out);
  bool a = (c == std::errc::timed_out);
  bool b = c.message().size() > 0;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
