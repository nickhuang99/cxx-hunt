#include <future>
#include <chrono>
#include <iostream>
int main() {
  std::future<int> f = std::async(std::launch::async, []{ return 1; });
  std::future_status st = f.wait_for(std::chrono::seconds(5));
  int v = f.get();
  std::cout << (st == std::future_status::ready) << " " << v << "\n";
  return (st == std::future_status::ready && v == 1) ? 0 : 1;
}
