#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  bool a = m.try_lock();
  if (a) m.unlock();
  m.lock();
  bool b = m.try_lock() == false;
  m.unlock();
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
