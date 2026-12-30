#include <thread>
#include <chrono>
#include <iostream>
int main() {
  auto p = std::chrono::system_clock::now() + std::chrono::milliseconds(5);
  std::this_thread::sleep_until(p);
  std::cout << "done\n";
  return 0;
}
