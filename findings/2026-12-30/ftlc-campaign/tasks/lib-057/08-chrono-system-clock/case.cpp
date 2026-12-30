#include <chrono>
#include <iostream>
int main() {
  auto now = std::chrono::system_clock::now();
  auto to = std::chrono::system_clock::to_time_t(now);
  auto back = std::chrono::system_clock::from_time_t(to);
  std::cout << (back <= now) << "\n";
  return 0;
}
