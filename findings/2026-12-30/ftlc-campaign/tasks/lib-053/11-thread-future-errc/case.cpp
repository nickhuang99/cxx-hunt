#include <future>
#include <iostream>
int main() {
  std::future_errc e = std::future_errc::broken_promise;
  bool a = e == std::future_errc::broken_promise;
  bool b = e != std::future_errc::future_already_retrieved;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
