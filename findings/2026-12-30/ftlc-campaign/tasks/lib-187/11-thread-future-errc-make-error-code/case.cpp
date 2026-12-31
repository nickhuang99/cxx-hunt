#include <future>
#include <system_error>
#include <iostream>
int main() {
  std::error_code ec = std::make_error_code(std::future_errc::broken_promise);
  std::cout << (ec.category() == std::future_category()) << " " << (ec != std::error_code()) << "\n";
  return ec.category() == std::future_category() ? 0 : 1;
}
