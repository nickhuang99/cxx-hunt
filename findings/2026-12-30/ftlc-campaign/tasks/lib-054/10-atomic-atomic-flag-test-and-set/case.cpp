#include <atomic>
#include <iostream>
int main() {
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool first = f.test_and_set();
  bool second = f.test_and_set(std::memory_order_acquire);
  std::cout << first << second << "\n";
  return (!first && second) ? 0 : 1;
}
