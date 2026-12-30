#include <future>
#include <iostream>
int main() {
  std::future_status s = std::future_status::ready;
  std::future_status d = std::future_status::deferred;
  std::cout << (s != d) << "\n";
  return (s == std::future_status::ready && d == std::future_status::deferred) ? 0 : 1;
}
