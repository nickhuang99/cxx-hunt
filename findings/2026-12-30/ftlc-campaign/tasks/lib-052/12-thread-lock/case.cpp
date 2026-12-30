#include <mutex>
#include <iostream>
int main() {
  std::mutex m1, m2;
  std::lock(m1, m2);
  m1.unlock(); m2.unlock();
  m1.lock();
  std::lock_guard<std::mutex> g(m1, std::adopt_lock);
  std::cout << "locked\n";
  return 0;
}
