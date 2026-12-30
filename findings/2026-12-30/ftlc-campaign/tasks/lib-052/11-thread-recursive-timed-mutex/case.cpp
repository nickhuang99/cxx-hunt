#include <thread>
#include <mutex>
#include <chrono>
#include <iostream>
int main() {
  std::recursive_timed_mutex m;
  m.lock();
  bool a = m.try_lock_for(std::chrono::milliseconds(1));
  m.unlock(); m.unlock();
  std::cout << a << "\n";
  return a ? 0 : 1;
}
