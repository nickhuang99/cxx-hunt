#include <thread>
#include <mutex>
#include <chrono>
#include <iostream>
int main() {
  std::timed_mutex m;
  bool a = m.try_lock_for(std::chrono::milliseconds(5));
  if (a) m.unlock();
  bool b = m.try_lock_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(5));
  if (b) m.unlock();
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
