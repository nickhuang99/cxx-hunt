#include <future>
#include <chrono>
#include <iostream>
int main() {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  std::future_status s = f.wait_for(std::chrono::milliseconds(1));
  std::cout << (s == std::future_status::timeout) << "\n";
  p.set_value(1);
  return s == std::future_status::timeout ? 0 : 1;
}
