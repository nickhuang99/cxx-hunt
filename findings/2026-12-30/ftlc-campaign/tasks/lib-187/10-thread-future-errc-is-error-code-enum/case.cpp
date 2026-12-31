#include <future>
#include <system_error>
#include <type_traits>
#include <iostream>
int main() {
  bool v = std::is_error_code_enum<std::future_errc>::value;
  std::cout << v << "\n";
  return v ? 0 : 1;
}
