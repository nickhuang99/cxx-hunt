#include <chrono>
#include <iostream>
int main() {
  auto t0 = std::chrono::steady_clock::now();
  auto t1 = std::chrono::steady_clock::now();
  std::cout << (t1 >= t0) << "\n";
  return t1 >= t0 ? 0 : 1;
}
