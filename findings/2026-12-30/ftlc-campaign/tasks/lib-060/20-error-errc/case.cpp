#include <system_error>
#include <iostream>
int main() {
  std::errc e = std::errc::timed_out;
  std::error_condition c(e);
  std::cout << (e == std::errc::timed_out) << " " << (c == std::errc::timed_out) << "\n";
  return c == std::errc::timed_out ? 0 : 1;
}
