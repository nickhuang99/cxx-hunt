#include <thread>
#include <chrono>
#include <iostream>
int main() {
  auto t0 = std::chrono::steady_clock::now();
  std::this_thread::sleep_for(std::chrono::milliseconds(20));
  auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
  std::cout << (ms >= 10) << "\n";
  return ms >= 10 ? 0 : 1;
}
