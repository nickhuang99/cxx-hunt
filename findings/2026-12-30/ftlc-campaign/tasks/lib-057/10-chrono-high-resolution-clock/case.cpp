#include <chrono>
#include <iostream>
int main() {
  using H = std::chrono::high_resolution_clock;
  auto a = H::now();
  auto b = H::now();
  std::cout << (b >= a) << "\n";
  return b >= a ? 0 : 1;
}
