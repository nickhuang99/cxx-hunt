#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  std::unique_lock<std::mutex> lk(m, std::defer_lock);
  bool a = lk.owns_lock() == false;
  lk.lock();
  bool b = lk.owns_lock();
  lk.unlock();
  std::mutex m2;
  m2.lock();
  std::unique_lock<std::mutex> l2(m2, std::adopt_lock);
  (void)l2;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
