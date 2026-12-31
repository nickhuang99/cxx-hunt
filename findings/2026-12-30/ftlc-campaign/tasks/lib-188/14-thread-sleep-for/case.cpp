#include <thread>
#include <chrono>
#include <iostream>
int main() {
  std::chrono::steady_clock::time_point t0 = std::chrono::steady_clock::now();
  std::this_thread::sleep_for(std::chrono::milliseconds(30));
  std::chrono::steady_clock::time_point t1 = std::chrono::steady_clock::now();
  bool ok = (t1 - t0) >= std::chrono::milliseconds(20);
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
