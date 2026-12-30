#include <atomic>
#include <iostream>
int main() {
  std::atomic_thread_fence(std::memory_order_acquire);
  std::atomic<int> a(1);
  a.store(2, std::memory_order_relaxed);
  std::atomic_thread_fence(std::memory_order_release);
  std::cout << a.load() << "\n";
  return a.load() == 2 ? 0 : 1;
}
