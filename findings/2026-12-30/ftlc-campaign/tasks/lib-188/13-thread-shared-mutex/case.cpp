#include <shared_mutex>
#include <iostream>
int main() {
  std::shared_mutex m;
  m.lock_shared();
  m.unlock_shared();
  m.lock();
  m.unlock();
  std::cout << "ok\n";
  return 0;
}
