#include <mutex>
#include <iostream>
int main() {
  std::recursive_mutex m;
  m.lock();
  m.lock();
  m.unlock();
  m.unlock();
  bool ok = m.try_lock();
  if (ok) m.unlock();
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
