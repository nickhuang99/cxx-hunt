#include <thread>
#include <chrono>
#include <iostream>
int main() {
  std::chrono::system_clock::time_point tp = std::chrono::system_clock::now() + std::chrono::milliseconds(20);
  std::this_thread::sleep_until(tp);
  bool ok = std::chrono::system_clock::now() >= tp;
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
