#include <future>
#include <iostream>
int main() {
  std::future_error e(std::future_errc::broken_promise);
  std::cout << e.code().message() << "\n";
  return 0;
}
