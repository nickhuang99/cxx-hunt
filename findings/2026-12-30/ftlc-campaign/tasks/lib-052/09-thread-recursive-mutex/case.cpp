// FLAGS: -pthread
#include <thread>
#include <mutex>
#include <iostream>
int main() {
  std::recursive_mutex m;
  m.lock(); m.lock();
  bool ok = m.try_lock();
  m.unlock(); m.unlock(); m.unlock();
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
