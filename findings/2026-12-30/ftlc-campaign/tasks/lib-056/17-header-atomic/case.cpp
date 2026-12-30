#include <atomic>
#include <iostream>
int main() {
  std::atomic<long long> a(1);
  a.fetch_add(2);
  std::cout << a.load() << " " << std::atomic_is_lock_free(&a) << "\n";
  return a.load() == 3 ? 0 : 1;
}
