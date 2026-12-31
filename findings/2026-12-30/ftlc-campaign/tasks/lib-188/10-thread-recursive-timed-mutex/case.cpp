#include <mutex>
#include <chrono>
#include <iostream>
int main() {
  std::recursive_timed_mutex m;
  m.lock();
  bool a = m.try_lock_for(std::chrono::milliseconds(50));
  m.unlock();
  if (a) m.unlock();
  std::cout << a << "\n";
  return a ? 0 : 1;
}
