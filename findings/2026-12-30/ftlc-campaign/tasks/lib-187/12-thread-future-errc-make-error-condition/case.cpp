#include <future>
#include <system_error>
#include <iostream>
int main() {
  std::error_condition ec = std::make_error_condition(std::future_errc::broken_promise);
  std::cout << (ec.category() == std::future_category()) << " " << (ec != std::error_condition()) << "\n";
  return ec.category() == std::future_category() ? 0 : 1;
}
