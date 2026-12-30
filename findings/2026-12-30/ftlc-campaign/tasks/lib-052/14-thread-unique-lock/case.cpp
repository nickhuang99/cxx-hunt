#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  std::unique_lock<std::mutex> u(m);
  bool ok = u.owns_lock();
  u.unlock();
  ok = ok && !u.owns_lock();
  u.lock();
  u.release();
  m.unlock();
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
