#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(1);
  int v = a.load();
  std::atomic<int*> p(nullptr);
  std::atomic_signal_fence(std::memory_order_acq_rel);
  std::atomic<int> b(2);
  int y = b.exchange(v);
  std::cout << y << " " << a.load() << "\n";
  return y == 2 ? 0 : 1;
}
