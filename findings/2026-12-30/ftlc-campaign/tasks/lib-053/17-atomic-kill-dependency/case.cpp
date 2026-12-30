#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(1), b(2);
  a.store(3, std::memory_order_relaxed);
  a.store(5, std::memory_order_release);
  int x = a.load(std::memory_order_acquire);
  std::memory_order mo = std::memory_order_seq_cst;
  bool ok = (mo == std::memory_order_seq_cst) && (a.compare_exchange_strong(x, 5, std::memory_order_acq_rel));
  (void)b;
  std::cout << x << " " << ok << "\n";
  return (x == 5 && ok) ? 0 : 1;
}
