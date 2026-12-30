#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(2);
  a.store(4, std::memory_order_release);
  int v = a.load(std::memory_order_acquire);
  std::cout << v << "\n";
  return v == 4 ? 0 : 1;
}
