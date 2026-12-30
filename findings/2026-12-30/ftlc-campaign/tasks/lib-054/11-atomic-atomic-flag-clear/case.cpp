#include <atomic>
#include <iostream>
int main() {
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  f.clear(std::memory_order_release);
  bool s = f.test_and_set(std::memory_order_relaxed);
  std::cout << s << "\n";
  return !s ? 0 : 1;
}
