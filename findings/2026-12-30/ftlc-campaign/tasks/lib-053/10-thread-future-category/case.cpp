#include <future>
#include <iostream>
int main() {
  std::error_code ec = std::make_error_code(std::future_errc::future_already_retrieved);
  std::cout << ec.category().name() << " " << ec.value() << "\n";
  return 0;
}
