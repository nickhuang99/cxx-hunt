#include <mutex>
#include <chrono>
#include <iostream>
int main() {
  std::timed_mutex m;
  m.lock();
  bool a = m.try_lock_for(std::chrono::milliseconds(20));
  m.unlock();
  bool b = m.try_lock_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(20));
  if (b) m.unlock();
  std::cout << a << b << "\n";
  return (!a && b) ? 0 : 1;
}
