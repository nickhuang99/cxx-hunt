#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(1);
  bool lf = std::atomic_is_lock_free(&a);
  std::cout << lf << "\n";
  return 0;
}
