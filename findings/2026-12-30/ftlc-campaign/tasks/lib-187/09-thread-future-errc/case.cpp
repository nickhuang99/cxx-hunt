#include <future>
#include <iostream>
int main() {
  std::future_errc a = std::future_errc::broken_promise;
  std::future_errc b = std::future_errc::no_state;
  std::cout << (a != b) << "\n";
  return a != b ? 0 : 1;
}
